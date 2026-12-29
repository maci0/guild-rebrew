#include "sound.h"

#include <math.h>
#include <string.h>

#define TAKES 80
#define VOICES 20
#define WAITING 64 /* a power of two */
#define LOUD 0.85f

typedef struct {
	const u8* data;
	u32 samples;
} Take;

/* A sound under way. Every sample takes four bits, IMA ADPCM. */
typedef struct {
	const Take* take;
	u32 at; /* the next sample to decode */
	int value;
	int index;
	int last;
	float part; /* between `last` and `value` */
	float step; /* 1 at the recorded pitch */
	float left;
	float right;
} Voice;

typedef struct {
	int sound;
	float volume;
	float pan;
} Order;

static const short steps[89] = {7,     8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,
								23,    25,    28,    31,    34,    37,    41,    45,    50,    55,    60,    66,
								73,    80,    88,    97,    107,   118,   130,   143,   157,   173,   190,   209,
								230,   253,   279,   307,   337,   371,   408,   449,   494,   544,   598,   658,
								724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
								2272,  2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,
								7132,  7845,  8630,  9493,  10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350,
								22385, 24623, 27086, 29794, 32767};

static struct {
	Take take[TAKES];
	int first[SOUNDS + 1];
	int loaded;
	Order order[WAITING];
	volatile u32 head;
	volatile u32 tail;
	volatile float want[SOUNDS];
	volatile int on;
	volatile int rest;
	/* Only the mixer touches these. */
	Voice voice[VOICES];
	Voice bed[SOUNDS - SOUND_BEDS];
	float level[SOUNDS - SOUND_BEDS];
	float master;
	u32 seed;
} so;

static u32 word(const u8* p)
{
	return (u32) p[0] | (u32) p[1] << 8 | (u32) p[2] << 16 | (u32) p[3] << 24;
}

int sound_load(const void* data, u32 size)
{
	const u8* p = (const u8*) data;
	u32 count;
	u32 i;
	int sound = 0;

	if (size < 8 || memcmp(p, "TOWS", 4) != 0 || (count = word(p + 4)) > TAKES || size < 8 + count * 12) {
		return 0;
	}
	for (i = 0; i < count; i++) {
		const u8* e = p + 8 + i * 12;
		u32 of = word(e);
		u32 at = word(e + 4);
		u32 samples = word(e + 8);

		if (of >= SOUNDS || (int) of < sound || at > size || !samples || (samples + 1) / 2 > size - at) {
			return 0;
		}
		while (sound < (int) of) {
			so.first[++sound] = (int) i;
		}
		so.take[i].data = p + at;
		so.take[i].samples = samples;
	}
	while (sound < SOUNDS) {
		so.first[++sound] = (int) count;
	}
	so.seed = 77;
	so.loaded = 1;
	return 1;
}

void sound_play(int sound, float volume, float pan)
{
	u32 head = so.head;

	if (!so.loaded || !so.on || so.rest || head - so.tail >= WAITING) {
		return;
	}
	so.order[head & (WAITING - 1)].sound = sound;
	so.order[head & (WAITING - 1)].volume = volume;
	so.order[head & (WAITING - 1)].pan = clampf(pan, -1, 1);
	so.head = head + 1;
}

float sound_pan(float x)
{
	return clampf((x - 600) / 700, -0.8f, 0.8f);
}

void sound_bed(int bed, float volume)
{
	so.want[bed] = volume;
}

void sound_on(int on)
{
	so.on = on;
}

void sound_rest(int rest)
{
	so.rest = rest;
}

static void rewind_voice(Voice* v)
{
	v->at = 0;
	v->value = 0;
	v->index = 0;
	v->last = 0;
	v->part = 0;
}

static void decode(Voice* v)
{
	static const signed char turn[8] = {-1, -1, -1, -1, 2, 4, 6, 8};
	int code = v->take->data[v->at >> 1] >> (v->at & 1 ? 4 : 0) & 15;
	int step = steps[v->index];
	int change = step >> 3;

	if (code & 4) {
		change += step;
	}
	if (code & 2) {
		change += step >> 1;
	}
	if (code & 1) {
		change += step >> 2;
	}
	v->last = v->value;
	v->value += code & 8 ? -change : change;
	v->value = v->value > 32767 ? 32767 : v->value < -32768 ? -32768 : v->value;
	v->index += turn[code & 7];
	v->index = v->index < 0 ? 0 : v->index > 88 ? 88 : v->index;
	v->at++;
}

/* Adds a voice to the sum. The volume runs from `from` to `to`. Returns 0 at the end of the sound. */
static int add(Voice* v, float* sum, int frames, float from, float to, int loop)
{
	int i;

	for (i = 0; i < frames; i++) {
		float volume = from + (to - from) * (float) i / (float) frames;
		float s;

		v->part += v->step;
		while (v->part >= 1) {
			if (v->at >= v->take->samples) {
				if (!loop) {
					return 0;
				}
				v->at = 0;
				v->index = 0;
				v->value = 0;
			}
			decode(v);
			v->part -= 1;
		}
		s = ((float) v->last + (float) (v->value - v->last) * v->part) * volume;
		sum[i * 2] += s * v->left;
		sum[i * 2 + 1] += s * v->right;
	}
	return 1;
}

static void start(const Order* order)
{
	int first = so.first[order->sound];
	int takes = so.first[order->sound + 1] - first;
	Voice* v = so.voice;
	int i;

	if (takes <= 0) {
		return;
	}
	for (i = 0; i < VOICES; i++) {
		if (!so.voice[i].take) {
			v = so.voice + i;
			break;
		}
		/* If all are busy, the one that started first gives way. */
		if (so.voice[i].at > v->at) {
			v = so.voice + i;
		}
	}
	rewind_voice(v);
	v->take = so.take + first + (int) (rnd(&so.seed) % (u32) takes);
	v->step = takes > 1 ? rnd_float(&so.seed, 0.96f, 1.05f) : 1;
	v->left = order->volume * (float) sqrt((1 - order->pan) * 0.5f) * 1.2f;
	v->right = order->volume * (float) sqrt((1 + order->pan) * 0.5f) * 1.2f;
}

void sound_mix(short* out, int frames)
{
	float sum[1024];
	float to = so.on && !so.rest ? LOUD : 0;
	int i;

	if (!so.loaded || frames > 512) {
		memset(out, 0, (size_t) frames * 4);
		return;
	}
	for (i = 0; i < frames * 2; i++) {
		sum[i] = 0;
	}
	while (so.tail != so.head) {
		start(so.order + (so.tail & (WAITING - 1)));
		so.tail++;
	}
	for (i = 0; i < VOICES; i++) {
		if (so.voice[i].take && !add(so.voice + i, sum, frames, 1, 1, 0)) {
			so.voice[i].take = 0;
		}
	}
	for (i = 0; i < SOUNDS - SOUND_BEDS; i++) {
		int bed = SOUND_BEDS + i;
		float from = so.level[i];
		float most = (float) frames / SOUND_RATE * 0.6f;
		float level = from + clampf(so.want[bed] - from, -most, most);

		if (level <= 0 || so.first[bed] == so.first[bed + 1]) {
			so.level[i] = 0;
			so.bed[i].take = 0;
			continue;
		}
		if (!so.bed[i].take) {
			rewind_voice(so.bed + i);
			so.bed[i].take = so.take + so.first[bed];
			so.bed[i].step = 1;
			so.bed[i].left = 1;
			so.bed[i].right = 1;
		}
		add(so.bed + i, sum, frames, from, level, 1);
		so.level[i] = level;
	}
	for (i = 0; i < frames; i++) {
		int side;

		so.master += clampf(to - so.master, -1.0f / 4000, 1.0f / 4000);
		for (side = 0; side < 2; side++) {
			/* Bends what would clip. */
			float s = sum[i * 2 + side] * so.master / 32768;

			if (s > 0.6f || s < -0.6f) {
				float over = (float) fabs(s) - 0.6f;

				s = (s > 0 ? 1 : -1) * (0.6f + 0.4f * over / (0.4f + over));
			}
			out[i * 2 + side] = (short) (s * 32700);
		}
	}
}
