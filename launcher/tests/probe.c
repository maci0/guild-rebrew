/* Runs the portable parts of the launcher for tests/test_portable.py.
 *
 *   probe layout             one line for each text on each page, in both languages
 *   probe blend              the fast mixing of rows against its formula
 *   probe jpeg FILE half     the size of the picture and its samples, or "damaged"
 *   probe sound              level of each sound, of silence and of all together
 *   probe town 0|1          compare idle scenery with town clicks
 *   probe sky 0|1           compare a summer night with and without sky clicks
 *   probe secrets 0|1       catch a jumping fish and wake the neighbors
 *   probe clock              advances the town clock with 10-microsecond steps
 *   probe wakes HZ RAIN      one second of water, a zero step and a click
 *   probe weather            weather checksums as individual scene inputs change
 *   probe shadows            incremental cloud shadows against full relighting
 *   probe sail               ship checksums as the coat of arms changes at a fixed time
 *   probe present            previous image stays intact during the first land pass
 *   probe candle             direct lighting against a fully composited night scene
 *   probe bands              tile coverage, gradients, ripples, ferry light and the black hole
 *   probe frames COUNT HOUR [SEASON]  CPU time for animated 1200 by 720 frames
 *
 * The linker sends the calls of the text functions through __wrap_ versions, which note where text stands. */
#include "../src/art.h"
#include "../src/charter.h"
#include "../src/effects.h"
#include "../src/jpeg.h"
#include "../src/life.h"
#include "../src/river.h"
#include "../src/scene.h"
#include "../src/seal.h"
#include "../src/sound.h"
#include "../src/text.h"
#include "../src/town.h"
#include "../src/ui.h"
#include "../src/weather.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int noting;
static int blocks;
static int force_background;
static int hidden;

int __real_image_hides_back(const Image* im, Box b);

int __wrap_image_hides_back(const Image* im, Box b)
{
	hidden = __real_image_hides_back(im, b);
	return hidden && !force_background;
}

static void note(const Gfx* g, int kind, float x, float y, float w, float h, const char* s)
{
	float z = g->zoom;

	if (noting) {
		printf(
			"%c\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%s\n",
			kind,
			(double) ((x * g->m.a + g->m.e) / z),
			(double) ((y * g->m.d + g->m.f) / z),
			(double) (((x + w) * g->m.a + g->m.e) / z),
			(double) (((y + h) * g->m.d + g->m.f) / z),
			(double) ((float) g->clip.x0 / z),
			(double) ((float) g->clip.y0 / z),
			(double) ((float) g->clip.x1 / z),
			(double) ((float) g->clip.y1 / z),
			s
		);
	}
}

void __real_text_draw(Gfx* g, int face, float size, float x, float y, int align, u32 color, const char* s);
void __real_text_draw_fit(Gfx* g, int face, float size, float x, float y, float width, u32 color, const char* s);
int __real_text_block(
	Gfx* g,
	int face,
	float size,
	float x,
	float y,
	float width,
	float leading,
	u32 color,
	const char* s,
	int draw
);

void __wrap_text_draw(Gfx* g, int face, float size, float x, float y, int align, u32 color, const char* s)
{
	float w = text_width(g, face, size, s);

	__real_text_draw(g, face, size, x, y, align, color, s);
	note(g, 't', x - w * (float) align / 2, y - size * 0.62f, w, size * 0.68f, s);
}

void __wrap_text_draw_fit(Gfx* g, int face, float size, float x, float y, float width, u32 color, const char* s)
{
	float w = text_width(g, face, size, s);

	__real_text_draw_fit(g, face, size, x, y, width, color, s);
	note(g, w > width ? 'c' : 't', x, y - size * 0.62f, w > width ? width : w, size * 0.68f, s);
}

int __wrap_text_block(
	Gfx* g,
	int face,
	float size,
	float x,
	float y,
	float width,
	float leading,
	u32 color,
	const char* s,
	int draw
)
{
	int lines = __real_text_block(g, face, size, x, y, width, leading, color, s, draw);

	if (draw) {
		blocks++;
		note(g, 'b', x, y - size * 0.62f, width, (float) (lines - 1) * leading + size * 0.68f, s);
	}
	return lines;
}

static u8* load(const char* path, u32* size)
{
	FILE* f = fopen(path, "rb");
	u8* data;

	if (!f) {
		fprintf(stderr, "probe: cannot open %s\n", path);
		exit(2);
	}
	fseek(f, 0, SEEK_END);
	*size = (u32) ftell(f);
	rewind(f);
	data = (u8*) malloc(*size + 1u);
	if (!data || fread(data, 1, *size, f) != *size) {
		exit(2);
	}
	fclose(f);
	return data;
}

static void set_games(int n)
{
	int i;

	ui.games = n;
	for (i = 0; i < n; i++) {
		Game* g = ui.game + i;

		memset(g, 0, sizeof(*g));
		strcpy(
			g->folder,
			i % 3 == 2 ? "D:\\SteamLibrary\\steamapps\\common\\Europa 1400 - Die Gilde - Gold Edition (Sicherung)"
					   : "C:\\GOG Games\\The Guild Gold Edition"
		);
		strcpy(g->exe[0], "tl.exe");
		strcpy(g->exe[1], "classic.exe");
		g->module[0] = i % 3 == 2 ? -1 : FIX_GOLDTL;
		g->module[1] = i % 3 == 2 ? -1 : FIX_GOLD;
		g->wrapped = i % 3 == 2;
		g->language = i % 2;
		g->shop = i % 3;
		g->by_hand = i % 3 == 2;
		g->broken_paths = i % 3 == 1;
	}
	/* The third was added by hand and has one link more. */
	ui.chosen[0] = n > 2 ? 2 : n > 0 ? 0 : -1;
	ui.chosen[1] = n > 1 ? 1 : -1;
}

static void settle(Image* frame)
{
	int i;

	for (i = 0; i < 80; i++) {
		ui_tick(0.05f);
	}
	ui_paint(frame);
}

static void layout(void)
{
	static const int counts[4] = {0, 1, 3, GAMES_MAX};
	Image frame = {0, 0, 0};
	u32 size;
	u8* data = load("res/fonts.bin", &size);
	int german;

	ui_init();
	if (!text_load(data, size) || !image_new(&frame, 1200, 720)) {
		exit(2);
	}
	data = load("res/town.bin", &size);
	if (!art_open(data, size)) {
		exit(2);
	}
	for (german = 0; german < 2; german++) {
		int page;

		ui.german = german;
		for (page = 0; page < PAGES; page++) {
			int k;

			for (k = 0; k < 4; k++) {
				int scroll;

				if (page == PAGE_SETTINGS && k > 1) {
					continue;
				}
				set_games(counts[k]);
				ui.edition = k & 1;
				ui_zoom(1);
				ui.motion = 0;
				while (ui.page != page) {
					ui_key(KEY_NEXT_PAGE);
				}
				for (scroll = 0; scroll < (page == PAGE_FIXES ? 8 : 1); scroll++) {
					if (scroll) {
						ui_mouse(300, 400);
						ui_wheel(-3);
						ui_mouse_leave();
					}
					settle(&frame);
					printf("page\t%d\t%d\t%d\t%d\n", german, page, counts[k], scroll);
					noting = 1;
					ui_changed();
					ui_tick(0);
					ui_paint(&frame);
					noting = 0;
				}
			}
		}
	}
	ui_free();
}

/* The formula of image_blend for one pixel. */
static u32 mixed(u32 to, u32 from, u32 share)
{
	u32 out = 0;
	u32 alpha;
	int i;

	for (i = 0; i < 32; i += 8) {
		out |= ((from >> i & 255) * share >> 8) << i;
	}
	alpha = out >> 24;
	alpha += alpha >> 7;
	for (i = 0; i < 32; i += 8) {
		out += ((to >> i & 255) * (256 - alpha) >> 8) << i;
	}
	return out;
}

static void blend(void)
{
	static const float shares[4] = {1, 0.5f, 0.13f, 0.996f};
	u32 ramp[256];
	u32 result[256];
	Image row = {256, 1, ramp};
	Image out = {256, 1, result};
	Image to = {0, 0, 0};
	Image from = {0, 0, 0};
	u32 state = 1400;
	int wrong = 0;
	int round;
	int i;

	/* Cross every source alpha with every global weight. Different channel
	 * values expose swaps and carries between the packed pairs. */
	for (i = 0; i < 256; i++) {
		u32 a = (u32) i;

		ramp[i] = a << 24 | (a / 2) << 16 | a << 8 | a / 3;
	}
	for (round = 0; round <= 256; round++) {
		for (i = 0; i < 256; i++) {
			result[i] = 0xeb953a76u;
		}
		image_blend(&out, &row, 0, 0, 0, (float) round / 256);
		for (i = 0; i < 256; i++) {
			wrong += result[i] != mixed(0xeb953a76u, ramp[i], (u32) round);
		}
	}
	/* Alpha 254 hides every channel of the town. At 253 a bright
	 * background still contributes one unit. Move that edge across a row. */
	for (round = 0; round <= 8; round++) {
		u32 white[256];
		Image back = {256, 1, white};

		image_clear(&back, HEX(0xffffff));
		for (i = 0; i < 256; i++) {
			u32 alpha = (i & 7) == round ? 253 : (i & 8) ? 254 : 255;

			ramp[i] = (alpha << 24) | 0x362112u;
		}
		image_compose(&out, &back, &row, 0, 0, box_make(0, 0, 256, 1));
		for (i = 0; i < 256; i++) {
			wrong += result[i] != mixed(white[i], ramp[i], 256);
		}
	}
	/* Move one translucent pixel through both eight-pixel halves,
	 * the scalar tail and the margins outside an unaligned box. */
	for (i = 0; i < 40; i++) {
		image_clear(&row, i & 1 ? 0xfe001234u : 0xff001234u);
		ramp[i] = 0xfd001234u;
		wrong += image_hides_back(&row, box_make(3, 0, 38, 1)) != (i < 3 || i >= 38);
	}
	image_new(&to, 61, 40);
	image_new(&from, 53, 37);
	for (round = 0; round < 64; round++) {
		float share = shares[round % 4];
		u32 a = (u32) (share * 256 + 0.5f);
		u32 before[61 * 40];
		Image back = {61, 40, before};
		int x = round % 11 - 3;
		int y = round % 7 - 2;
		Box clip = box_make(round % 6, round % 4, 61 - round % 9, 40 - round % 5);

		for (i = 0; i < to.w * to.h; i++) {
			to.px[i] = 0xff000000u | (rnd(&state) & 0xffffffu);
			before[i] = to.px[i];
		}
		for (i = 0; i < from.w * from.h; i++) {
			u32 kind = rnd(&state) >> 8 & 7;
			u32 alpha = kind < 2 ? 0 : kind < 5 ? 255 : rnd(&state) >> 9 & 255;
			u32 c = rnd(&state);

			from.px[i] = alpha << 24 | ((c >> 16 & 255) * alpha / 255) << 16 | ((c >> 8 & 255) * alpha / 255) << 8 |
						 (c & 255) * alpha / 255;
		}
		image_blend(&to, &from, x, y, 0, share);
		for (i = 0; i < to.w * to.h; i++) {
			int fx = i % to.w - x;
			int fy = i / to.w - y;
			int inside = fx >= 0 && fy >= 0 && fx < from.w && fy < from.h;

			wrong += to.px[i] != (inside ? mixed(before[i], from.px[fy * from.w + fx], a) : before[i]);
		}
		/* The unrolled part can end before, within or after this band. */
		from.h = round % 38;
		image_clear(&to, 0);
		image_compose(&to, &back, &from, x, y, clip);
		for (i = 0; i < to.w * to.h; i++) {
			int col = i % to.w;
			int row = i / to.w;
			int fx = col - x;
			int fy = row - y;
			int inside = fx >= 0 && fx < from.w && fy >= 0 && fy < from.h;
			u32 expected = inside ? mixed(before[i], from.px[fy * from.w + fx], 256) : before[i];

			if (col < clip.x0 || col >= clip.x1 || row < clip.y0 || row >= clip.y1) {
				expected = 0;
			}
			wrong += to.px[i] != expected;
		}
		from.h = 37;
	}
	printf("%d\n", wrong);
}

static void jpeg(const char* path, int half)
{
	Picture p;
	u32 size;
	u8* data = load(path, &size);
	int i;

	memset(&p, 0, sizeof(p));
	if (!jpeg_read(&p, data, size, half)) {
		printf("damaged\n");
	}
	else {
		printf("%d %d %d\n", p.w, p.h, p.parts);
		for (i = 0; i < p.parts; i++) {
			fwrite(p.part[i], 1, (size_t) (p.w * p.h), stdout);
		}
	}
	picture_free(&p);
	free(data);
}

/* The loudest sample of the next seconds, 0 to 1. */
static double level(int seconds)
{
	static short out[441 * 2];
	double most = 0;
	int k;

	for (k = 0; k < seconds * SOUND_RATE / 441; k++) {
		int i;

		sound_mix(out, 441);
		for (i = 0; i < 441 * 2; i++) {
			double v = out[i] < 0 ? -out[i] : out[i];

			most = v > most ? v : most;
		}
	}
	return most / 32768;
}

static void sound(void)
{
	u32 size;
	u8* data = load("res/sounds.bin", &size);
	int i;

	if (!sound_load(data, size)) {
		printf("damaged\n");
		return;
	}
	sound_on(1);
	printf("silence\t%.5f\n", level(1));
	for (i = 0; i < SOUND_BEDS; i++) {
		sound_play(i, 1, 0);
		printf("%d\t%.5f\n", i, level(1));
		level(9);
	}
	for (i = 0; i < SOUND_BEDS; i++) {
		sound_play(i, 1, 0);
	}
	printf("all\t%.5f\n", level(2));
	level(12);
	printf("after\t%.5f\n", level(1));
	sound_load(data, size / 2);
	free(data);
}

static u32 checksum(const Image* frame)
{
	u32 pixels = 2166136261u;
	int i;

	for (i = 0; i < frame->w * frame->h; i++) {
		pixels = (pixels ^ frame->px[i]) * 16777619u;
	}
	return pixels;
}

static int open_frame(Image* frame, float hour, int season)
{
	u32 size;
	u8* fonts = load("res/fonts.bin", &size);
	u8* data;

	ui_init();
	if (!text_load(fonts, size) || !image_new(frame, 1200, 720)) {
		return 0;
	}
	data = load("res/town.bin", &size);
	if (!art_open(data, size) || !ui_zoom(1)) {
		return 0;
	}
	ui.motion = 1;
	ui.hour = hour;
	ui.season = season;
	set_games(1);
	return 1;
}

static int try_click(float x, float y, int what, int press)
{
	ui_mouse(x, y);
	if (scene_at(x, y) != what || !ui_hot()) {
		fprintf(stderr, "expected %d at %.1f %.1f, got %d\n", what, x, y, scene_at(x, y));
		return 0;
	}
	ui.motion = 0;
	if (ui_hot() || ui_press() != CMD_DRAG || ui_release() != CMD_NONE) {
		return 0;
	}
	ui.motion = 1;
	return !press || (ui_press() == CMD_NONE && ui_release() == CMD_NONE);
}

/* Same clock and pointer path in both runs. Only the button presses differ. */
static int town_clicks(int press)
{
	static const struct {
		int x, y, what;
	} target[] = {
		{849, 689, ON_DUCK},
		{702, 660, ON_SWAN},
		{790, 618, ON_WATER},
		{994, 637, ON_HERON},
		{1096, 625, ON_BOAT},
		{666, 336, ON_MILL},
		{1105, 485, ON_CRANE},
		{812, 520, ON_SHIP},
		{769, 336, ON_CAT},
		{902, 336, ON_CLOCK},
		{1003, 415, ON_CHIMNEY},
		{1062, 542, ON_GATE},
		{1102, 689, ON_REEDS},
		{1144, 288, ON_CASTLE}
	};
	Image frame = {0, 0, 0};
	int i;

	if (!open_frame(&frame, 14, SUMMER)) {
		return 2;
	}
	ui_tick(0.001f);
	ui_key(KEY_ESCAPE);
	settle(&frame);
	/* The first paint loads the bank. Light its alpha mask before hit testing. */
	ui_tick(0.001f);
	ui_paint(&frame);
	for (i = 0; i < (int) (sizeof(target) / sizeof(target[0])); i++) {
		float x = (float) target[i].x;
		float y = (float) target[i].y;

		if (!try_click(x, y, target[i].what, press)) {
			return 1;
		}
	}
	for (i = 0; i < 6; i++) {
		ui_tick(0.1f);
	}
	ui_paint(&frame);
	for (i = 0; i < (int) (sizeof(target) / sizeof(target[0])); i++) {
		int x = target[i].x;
		int y = target[i].y;
		int j;
		u32 pixels = 0;

		for (j = -25; j <= 25; j++) {
			Image row = {51, 1, frame.px + (y + j) * frame.w + x - 25};
			pixels ^= checksum(&row);
		}
		printf("%u\n", pixels);
	}
	if (scene_at(812, 575) != ON_SHIP || scene_at(1060, 484) != ON_BANNER || scene_at(1070, 350) != ON_BANNER) {
		return 1;
	}
	ui_mouse(1060, 484);
	if (ui_press() != CMD_NONE || ui_release() != CMD_NONE) {
		return 1;
	}
	ui_tick(0.1f);
	ui_paint(&frame);
	if (town.dim <= 0 || ui.state != STATE_IDLE) {
		return 1;
	}
	ui_mouse(810, 405);
	if (ui_hot() || ui_press() != CMD_DRAG) {
		return 1;
	}
	ui_release();
	ui_mouse(604, 602);
	return !ui_hot() || ui_press() != CMD_NONE || ui_release() != CMD_PLAY;
}

static int sky_clicks(int press)
{
	Image frame = {0, 0, 0};
	int i;
	int j;

	if (!open_frame(&frame, 1, SUMMER)) {
		return 2;
	}
	ui_tick(0.001f);
	ui_key(KEY_ESCAPE);
	ui_paint(&frame);
	settle(&frame);
	town.season = WINTER;
	if (scene_at(737, 236) == ON_COMET) {
		return 1;
	}
	town.season = SUMMER;
	ui_mouse(737, 236);
	if (scene_at(737, 236) != ON_COMET || !ui_hot()) {
		return 1;
	}
	ui.motion = 0;
	if (ui_hot() || ui_press() != CMD_DRAG || ui_release() != CMD_NONE) {
		return 1;
	}
	ui.motion = 1;
	if (press && (ui_press() != CMD_NONE || ui_release() != CMD_NONE)) {
		return 1;
	}
	ui_mouse(1144, 288);
	if (ui_press() != CMD_NONE || ui_release() != CMD_NONE) {
		return 1;
	}
	for (i = 0; i < 13; i++) {
		ui_tick(0.1f);
	}
	ui_paint(&frame);
	/* The dragon passes in front of the moon. Its body takes the click. */
	ui_mouse(1070, 224);
	if (scene_at(1070, 224) != ON_DRAGON || !ui_hot() || scene_at(town.lamp_x, town.lamp_y + 37) != ON_LIGHT) {
		return 1;
	}
	if (press && (ui_press() != CMD_NONE || ui_release() != CMD_NONE)) {
		return 1;
	}
	for (i = 0; i < 8; i++) {
		ui_tick(0.1f);
	}
	ui_paint(&frame);
	for (i = 0; i < 2; i++) {
		u32 pixels = 0;

		for (j = 158; j < 240; j++) {
			Image row = {112, 1, frame.px + j * frame.w + (i ? 920 : 764)};
			pixels ^= checksum(&row);
		}
		printf("%u\n", pixels);
	}
	return ui.state != STATE_IDLE || scene_at(1070, 224) == ON_DRAGON;
}

static int secrets(int press)
{
	Image frame = {0, 0, 0};
	int i;

	if (!open_frame(&frame, 1, SUMMER)) {
		return 2;
	}
	ui_tick(0.001f);
	ui_key(KEY_ESCAPE);
	ui_paint(&frame);
	settle(&frame);
	if (!try_click(823 + town.off[LAYER_FRONT], 421, ON_WINDOW, press) || !try_click(994, 637, ON_HERON, 1)) {
		return 1;
	}
	for (i = 0; i < 4; i++) {
		ui_tick(0.1f);
	}
	if (!try_click(951, 626, ON_FISH, press) || (press && scene_at(951, 626) == ON_FISH)) {
		return 1;
	}
	for (i = 0; i < 3; i++) {
		ui_tick(0.1f);
	}
	ui_paint(&frame);
	/* Sample the neighboring house and the extra height of the golden jump. */
	for (i = 0; i < 2; i++) {
		int x = i ? 928 : 840 + (int) town.off[LAYER_FRONT];
		int y = i ? 587 : 413;
		int j;
		u32 pixels = 0;

		for (j = 0; j < 16; j++) {
			Image row = {24, 1, frame.px + (y + j) * frame.w + x};
			pixels ^= checksum(&row);
		}
		printf("%u\n", pixels);
	}
	for (i = 0; i < 7; i++) {
		ui_tick(0.1f);
	}
	return ui.state != STATE_IDLE || scene_at(927, 640) != ON_WATER;
}

static Image previous;
static u32 expected;
static int copies;

/* The Windows pool owns one pass at a time. A seal drawn by a worker
 * must never try to dispatch its lighting jobs from inside that pass. */
static void reverse_pass(Job job, void* data, int count)
{
	static int busy;

	if (busy) {
		exit(1);
	}
	busy = 1;
	while (count > 0) {
		job(data, --count);
	}
	busy = 0;
}

static void check_first_pass(Job job, void* data, int count)
{
	if (checksum(&previous) != expected) {
		exit(1);
	}
	gfx_each(job, data, count);
	if (checksum(&previous) != expected) {
		exit(1);
	}
	copies++;
}

static int unchanged(const Image* old, const Image* now, Box box)
{
	int y;

	if (box_empty(&box) || box.x0 < 0 || box.y0 < 0 || box.x1 > now->w || box.y1 > now->h) {
		return 0;
	}
	for (y = box.y0; y < box.y1; y++) {
		int at = y * now->w + box.x0;

		if (memcmp(old->px + at, now->px + at, (box.x1 - box.x0) * sizeof(u32)) != 0) {
			return 0;
		}
	}
	return 1;
}

/* Sweep the shine across both initials, including a translucent page turn.
 * A fresh draw must match the reused vines down to the rounded corners. */
static int initials(void)
{
	Image cache = {0, 0, 0};
	Image a = {0, 0, 0};
	Image b = {0, 0, 0};
	Gfx g;
	int ok = 1;
	int i, j;

	image_new(&a, 200, 200);
	image_new(&b, 200, 200);
	gfx_begin(&g, &a, 1);
	for (i = 4; i <= 16 && ok; i++) {
		float z = (float) i / 8;

		for (j = 0; j <= 16 && ok; j++) {
			const char* letter = j & 1 ? "B" : "K";
			float sheen = (float) j / 16;

			image_clear(&a, HEX(0xe8c382));
			image_clear(&b, HEX(0xe8c382));
			gfx_reuse(&g, &a, z);
			g.alpha = j == 8 ? 0.65f : 1;
			charter_initial(&g, 8, 8, 76, letter, sheen, &cache);
			g.im = &b;
			charter_initial(&g, 8, 8, 76, letter, sheen, 0);
			ok = cache.px && !memcmp(a.px, b.px, a.w * a.h * sizeof(u32));
		}
		image_free(&cache);
	}
	gfx_end(&g);
	image_free(&b);
	image_free(&a);
	return ok;
}

/* Moving vertically or beyond the right end of the gold keeps the
 * lettering. Compare each frame with a forced redraw in normal order. */
static int play_sheet(Image* frame, Image* copy)
{
	static const Point mouse[] = {{830, 210}, {830, 406}, {1080, 320}, {1010, 580}, {710, 330}, {710, 210}};
	int i;

	ui.state = STATE_IDLE;
	ui_changed();
	scene_first_pass = gfx_each;
	for (i = 0; i < (int) (sizeof(mouse) / sizeof(mouse[0])); i++) {
		if (i == 5) {
			/* Same shine, new miniature. */
			ui.season = SUMMER;
		}
		ui_mouse(mouse[i].x, mouse[i].y);
		ui_tick(0.05f);
		gfx_pool = reverse_pass;
		blocks = 0;
		ui_paint(frame);
		if ((blocks == 0) != (i == 1 || i == 3)) {
			return 0;
		}
		image_copy(copy, frame, 0);
		gfx_pool = 0;
		ui_changed();
		ui_paint(frame);
		if (!unchanged(copy, frame, box_make(48, 42, 616, 682))) {
			return 0;
		}
	}
	return 1;
}

/* A nonzero press bypasses the cache. Keep it below float precision at
 * these coordinates so both paths draw exactly the same shadows. */
static int wax_shadows(Image* frame, Image* copy)
{
	/* Evict the three usual clips with a clear corner, a single column
	 * crossing both circles and a short strip through the lower rim. */
	static const Box clips[] = {
		{480, 480, 720, 720},
		{616, 480, 720, 720},
		{480, 480, 618, 720},
		{510, 510, 528, 528},
		{604, 505, 605, 710},
		{548, 680, 671, 698}
	};
	Arms arms;
	Gfx g;
	int i;
	int ok = 1;

	arms_make(&arms, 0);
	gfx_begin(&g, frame, 1);
	for (i = 0; i < 10 && ok; i++) {
		Point light = {-120, 80};

		if (i == 0 || i == 3) {
			seal_shape(1, &arms, "Europa");
		}
		if (i < 3) {
			seal_pour((float) i / 2);
		}
		light.x += (float) i * 40;
		seal_light(light, i == 3 ? 0.5f : 1, 0);
		g.clip = clips[i < 3 ? i : (i - 3) % 6];
		image_clear(frame, HEX(0xe8c382));
		image_clear(copy, HEX(0xe8c382));
		g.im = frame;
		seal_draw(&g, 604, 602, 0);
		g.im = copy;
		seal_draw(&g, 604, 602, 1e-20f);
		ok = !memcmp(frame->px, copy->px, frame->w * frame->h * sizeof(u32));
	}
	gfx_end(&g);
	return ok;
}

static int candle(void)
{
	Image frame = {0, 0, 0};
	Image copy = {0, 0, 0};
	int i;
	int ok = 1;

	if (!open_frame(&frame, 23, WINTER) || !image_new(&copy, frame.w, frame.h)) {
		return 2;
	}
	/* Load the winter sky before advancing its clock. */
	ui_paint(&frame);
	for (i = 0; i < 120; i++) {
		ui_tick(0.1f);
	}
	for (i = 0; i < 5 && ok; i++) {
		ui_mouse(80 + (float) i * 145, 610 - (float) i * 140);
		ui_tick(0.05f);
		ui_changed();
		hidden = 0;
		ui_paint(&frame);
		image_copy(&copy, &frame, 0);
		ok = hidden;
		/* Same clock and candle position. Force the town to be drawn
		 * behind the whole sheet, then light the composited result. */
		force_background = 1;
		ui_changed();
		ui_paint(&frame);
		force_background = 0;
		ok = ok && !memcmp(frame.px, copy.px, frame.w * frame.h * sizeof(u32));
	}
	image_free(&copy);
	image_free(&frame);
	ui_free();
	return !ok;
}

static int present(void)
{
	static const int steps[] = {1, 54, 120, 1, 1, 1, 1};
	Image old = {0, 0, 0};
	int ok;
	int i;

	if (!open_frame(&previous, 14, WINTER) || !image_new(&old, previous.w, previous.h)) {
		return 2;
	}
	ui_paint(&previous);
	scene_first_pass = check_first_pass;
	gfx_pool = reverse_pass;
	/* Falling sky, opening charter, partial frames, then a language change and another partial frame. */
	for (i = 0; i < (int) (sizeof(steps) / sizeof(steps[0])); i++) {
		int ticks = steps[i];
		Retained areas;

		expected = checksum(&previous);
		image_copy(&old, &previous, 0);
		if (i == 5) {
			ui.german = !ui.german;
			ui_changed();
		}
		while (ticks--) {
			ui_tick(0.1f);
		}
		if (i == 6) {
			/* Change the glow on a partial frame, before any sparks appear. */
			ui.state = STATE_STARTING;
		}
		areas = ui_paint(&previous);
		if (copies != i + 1 || checksum(&previous) == expected) {
			return 1;
		}
		if (i < 3 || i == 5) {
			if (!box_empty(&areas.paper) || !box_empty(&areas.above_seal)) {
				return 1;
			}
		}
		else if (!unchanged(&old, &previous, areas.paper) || !unchanged(&old, &previous, areas.above_seal)) {
			return 1;
		}
	}
	ok = play_sheet(&previous, &old) && initials() && wax_shadows(&previous, &old);
	image_free(&old);
	return !ok;
}

typedef struct {
	Image stage;
	Image copy;
	Box clip[2];
	u8 copied[SCENE_H][SCENE_W];
	int ready;
} Bands;

static void finish_previous(void* data)
{
	Bands* b = (Bands*) data;

	if (b->ready++) {
		exit(1);
	}
}

/* Complete the bottom strip before the previous seal. The strip must wait
 * for the seal before copying into the overlapping frame. */
static void strip_first(Job job, void* data, int count)
{
	if (count != 2) {
		exit(1);
	}
	job(data, 1);
	job(data, 0);
}

/* Each pixel inside either clip must finish exactly once, in any job order. */
static void copy_band(void* data, Box rows)
{
	Bands* b = (Bands*) data;
	int k;
	int x, y;

	for (k = 0; k < 2; k++) {
		Box overlap = box_cut(b->clip[k], rows);

		if (!memcmp(&overlap, &rows, sizeof(rows))) {
			break;
		}
	}
	if (!b->ready || k == 2 || box_empty(&rows)) {
		exit(1);
	}
	for (y = rows.y0; y < rows.y1; y++) {
		for (x = rows.x0; x < rows.x1; x++) {
			if (b->copied[y][x]++) {
				exit(1);
			}
		}
	}
	image_copy(&b->copy, &b->stage, &rows);
}

/* Overwrite finished land before later jobs sample its reflection. */
static void cover_land(void* data, Box rows)
{
	Bands* b = (Bands*) data;
	int x, y;

	copy_band(data, rows);
	for (y = rows.y0; y < rows.y1 && y < WATER_Y; y++) {
		for (x = rows.x0; x < rows.x1; x++) {
			b->stage.px[y * b->stage.w + x] = HEX(0xff00ff);
		}
	}
}

/* Compare the combined pass with the separate water and foreground passes. */
static int reflected_clips(Bands* b, const Arms* arms, Box main_clip, Box side_clip, int first)
{
	Image expected = {0, 0, 0};
	const Box* side = box_empty(&side_clip) ? 0 : &side_clip;
	Gfx g;
	int ok;

	image_new(&expected, b->stage.w, b->stage.h);
	image_copy(&expected, &b->stage, 0);
	gfx_begin(&g, &expected, 1);
	b->clip[0] = g.clip = main_clip;
	b->clip[1] = side_clip;
	scene_live(&g, side, arms, 0, 0, 0, 0);
	g.im = &b->stage;
	b->ready = first;
	memset(b->copied, 0, sizeof(b->copied));
	gfx_pool = reverse_pass;
	scene_live(&g, side, arms, first, first ? 0 : finish_previous, cover_land, b);
	gfx_pool = 0;
	ok = !memcmp(expected.px, b->copy.px, expected.w * expected.h * sizeof(u32));
	image_copy(&b->stage, &b->copy, 0);
	gfx_end(&g);
	image_free(&expected);
	return ok;
}

/* Exact areas of one-row trapezoids, including edges at both clip limits. */
static int edge_coverage(Gfx* g)
{
	static const struct {
		float start, end;
		u8 area[3];
	} cases[] = {
		{0.5f, 0.75f, {159, 0, 0}},
		{0.5f, 1, {191, 0, 0}},
		{0.5f, 1.5f, {223, 32, 0}},
		{0.5f, 2.5f, {239, 128, 16}},
		{-0.5f, 0.5f, {32, 0, 0}},
		{2.5f, 3, {255, 255, 191}}
	};
	int i;

	for (i = 0; i < (int) (sizeof(cases) / sizeof(cases[0])); i++) {
		u8 mask[3] = {0};

		gfx_move(g, -1, 0);
		gfx_line(g, cases[i].start, 0);
		gfx_line(g, cases[i].end, 1);
		gfx_line(g, -1, 1);
		gfx_mask(g, mask, 3, 1);
		if (memcmp(mask, cases[i].area, sizeof(mask)) != 0) {
			return 0;
		}
	}
	return 1;
}

/* One-column clips force scalar sampling. Use exact binary fractions and
 * unit determinants so clipping cannot round the starting coordinates. */
static int tiled_pictures(void)
{
	u32 pixels[29 * 17];
	u32 whole[37 * 25];
	u32 strips[37 * 25];
	Image from = {29, 17, pixels};
	Image to = {37, 25, whole};
	u32 state = 1400;
	Gfx g;
	int round;
	int i;

	gfx_begin(&g, &to, 1);
	for (round = 0; round < 32; round++) {
		for (i = 0; i < from.w * from.h; i++) {
			u32 a = i < 58 ? 0 : i < 145 ? 254 : i < 232 ? 255 : rnd(&state) & 255;

			pixels[i] = mixed(0, rnd(&state) | 0xff000000u, a + (a != 0));
		}
		for (i = 0; i < to.w * to.h; i++) {
			strips[i] = whole[i] = rnd(&state) | 0xff000000u;
		}
		to.px = whole;
		gfx_reuse(&g, &to, 1);
		g.m.e = 2.25f;
		g.m.f = 3.125f;
		g.m.b = (float) (round % 8 - 4) / 16;
		g.m.c = (float) (round / 8 - 2) / 4;
		g.m.d = 1 + g.m.b * g.m.c;
		gfx_picture(&g, &from, 0, 0);
		to.px = strips;
		for (i = 0; i < to.w; i++) {
			g.clip = box_make(i, 0, i + 1, to.h);
			gfx_picture(&g, &from, 0, 0);
		}
		if (memcmp(whole, strips, sizeof(whole)) != 0) {
			gfx_end(&g);
			return 0;
		}
	}
	gfx_end(&g);
	return 1;
}

/* A stroke or gradient spanning two or four jobs must match a single drawing. */
static int tiled_paths(void)
{
	Image whole = {0, 0, 0};
	Image tiles = {0, 0, 0};
	Gfx g;
	int i, j;
	int ok;

	image_new(&whole, 256, 72);
	image_new(&tiles, 256, 72);
	gfx_begin(&g, &whole, 1);
	ok = edge_coverage(&g);
	for (i = 0; i < 512 && ok; i++) {
		int tiles_per_band = i < 256 ? 2 : 4;
		float r = 36 + (float) (i % 256 / 2) * 0.079f;

		image_clear(&whole, HEX(0x456789));
		image_clear(&tiles, HEX(0x456789));
		for (j = 0; j <= tiles_per_band; j++) {
			gfx_reuse(&g, j ? &tiles : &whole, 1);
			if (j & 1) {
				g.clip.x1 = 130;
			}
			else if (j) {
				g.clip.x0 = 130;
				g.prefix = 130;
			}
			if (j && tiles_per_band == 4) {
				if (j <= 2) {
					g.clip.y1 = 36;
				}
				else {
					g.clip.y0 = 36;
					g.rows_above = 36;
				}
			}
			if (i & 1) {
				/* Only the left tile is narrow enough to reuse the dither pattern. */
				gfx_ellipse(&g, 127.7f, 36.5f, r * 2, r * 0.7f);
				gfx_fill_linear(&g, 42 + r, 0, HEX(0x841e09), 175, 0, HEX(0xffda67));
			}
			else {
				gfx_ellipse(&g, 127.7f, 36.5f, r, r * 0.26f);
				gfx_stroke(&g, 1.1f, HEX(0xfff5d4));
			}
			/* A single sloping edge crosses both cuts without a vertex. */
			gfx_move(&g, 115.4f, 2.3f);
			gfx_line(&g, 100 + r, 66.7f);
			gfx_pen(&g, 0.2f, 0.7f, 1.3f, HEX(0xaaccff));
		}
		ok = !memcmp(whole.px, tiles.px, whole.w * whole.h * sizeof(u32));
	}
	/* Both centers lie outside the middle band. The wide ends still reach
	 * it, and the vertical stroke crosses it with both endpoints outside. */
	for (j = 0; j < 4; j++) {
		gfx_reuse(&g, j ? &tiles : &whole, 1);
		if (j) {
			g.clip.y0 = (j - 1) * 24;
			g.clip.y1 = j * 24;
		}
		gfx_move(&g, 10, 21);
		gfx_line(&g, 112, 21);
		gfx_line(&g, 231, 21);
		gfx_pen(&g, 1, 14, 2, HEX(0x88ddff));
		gfx_move(&g, 19, 51);
		gfx_line(&g, 181, 51);
		gfx_pen(&g, 2, 3, 14, HEX(0xff8844));
		gfx_move(&g, 80, 8);
		gfx_line(&g, 80, 65);
		gfx_stroke(&g, 4, HEX(0xfff5d4));
	}
	ok = ok && !memcmp(whole.px, tiles.px, whole.w * whole.h * sizeof(u32));
	gfx_end(&g);
	image_free(&whole);
	image_free(&tiles);
	return ok;
}

/* Move a translucent mask over the same gradient, then change one cache
 * input at a time. A full-height draw supplies the uncached reference. */
static int radial_bands(void)
{
	Image whole = {0, 0, 0};
	Image band = {0, 0, 0};
	Gfx g;
	int i, j;
	int ok = 1;

	image_new(&whole, 288, 96);
	image_new(&band, 288, 96);
	gfx_begin(&g, &whole, 1);
	for (i = 0; i < 56 && ok; i++) {
		int x = i >= 24 ? 13 : 7;
		int y = i >= 28 ? 29 : 24;
		int w = i >= 32 ? 231 : 256;
		u32 inner = i >= 16 ? 0xffffaa64u : 0x58ffcc80u;
		u32 outer = i >= 20 ? 0x36110408u : 0x00ffcc80u;

		for (j = 0; j < 2; j++) {
			gfx_reuse(&g, j ? &band : &whole, 1);
			image_clear(g.im, HEX(0x456789) + i);
			if (j) {
				g.clip = box_make(x, y, x + w, y + 24);
			}
			g.alpha = i == 36 ? 0.6f : 1;
			if (i < 40) {
				gfx_rect(&g, 0.25f + (i % 4) * 15, 0, 224.5f, 96);
			}
			else {
				/* A thin beam in a wide gap visits every position in a 16-pixel run.
				 * The lower beam starts with a row of half-covered pixels. */
				gfx_rect(&g, 17.25f, 0, 48, 96);
				gfx_rect(&g, 109.5f + (i - 40), 0, 0.75f, 96);
				gfx_rect(&g, 161, 33.5f, 91, 40);
			}
			gfx_fill_radial(&g, i >= 4 ? 111 : 106, i >= 8 ? 52 : 44, i >= 12 ? 148 : 132, inner, outer);
		}
		for (j = y; j < y + 24 && ok; j++) {
			int at = j * whole.w + x;

			ok = !memcmp(whole.px + at, band.px + at, w * sizeof(u32));
		}
	}
	gfx_end(&g);
	image_free(&whole);
	image_free(&band);
	return ok;
}

/* A row can cut through a bird, the oar or their reflections. Keep
 * the same starting row for the path rasterizer on both draws. */
static int river_rows(Image* whole, Image* strips)
{
	Gfx g;
	int i;
	int ok = 1;

	gfx_begin(&g, whole, 1);
	for (i = 0; i < 3 && ok; i++) {
		int top = 586;
		int y;

		town.seconds = (float) i * 16;
		if (i == 1) {
			life_click(ON_DUCK, 810, 698);
			life_click(ON_HERON, 1003, 686);
			life_click(ON_SWAN, 678, 661);
			life_stir(0.25f);
		}
		image_clear(whole, HEX(0x163746));
		image_clear(strips, HEX(0x163746));
		g.im = whole;
		g.clip = box_make(570, top, SCENE_W, SCENE_H);
		g.rows_above = 0;
		life_river(&g);
		life_bank(&g, town.seconds);
		g.im = strips;
		for (y = top; y < SCENE_H; y++) {
			g.clip.y0 = y;
			g.clip.y1 = y + 1;
			g.rows_above = y - top;
			life_river(&g);
			life_bank(&g, town.seconds);
		}
		ok = !memcmp(whole->px, strips->px, whole->w * whole->h * sizeof(u32));
	}
	gfx_end(&g);
	return ok;
}

/* One to three pixels force scalar reflection samples. Compare with the
 * vector path below the last glint, including both clamped edges. */
static int reflected_rows(Image* whole, Image* strips)
{
	Gfx g;
	u32 seed = 341;
	int i;
	int x;
	int ok = 1;

	for (i = 0; i < whole->w * whole->h; i++) {
		whole->px[i] = strips->px[i] = rnd(&seed) | 0xff000000u;
	}
	gfx_begin(&g, whole, 1);
	g.clip.y0 = WATER_Y + 152;
	for (i = 0; i < 6 && ok; i++) {
		int width = i % 3 + 1;

		town.seconds = (float) i * 0.71f;
		river_touch(9, 718, 3.4f);
		river_touch(638, 718, 0.05f);
		river_touch(1190, 718, -2);
		effects_step(0.02f);
		/* A resize between wake ticks must rescale the displacement. */
		town.zoom = 0.625f;
		effects_ready(750);
		town.zoom = 1;
		effects_ready(whole->w);
		g.im = whole;
		g.clip.x0 = 0;
		g.clip.x1 = whole->w;
		river_draw(&g);
		/* Force a fresh calculation at the final size without moving the water. */
		river_touch(638, 718, 0);
		effects_ready(strips->w);
		g.im = strips;
		for (x = 0; x < strips->w; x += width) {
			g.clip.x0 = x;
			g.clip.x1 = x + width < strips->w ? x + width : strips->w;
			river_draw(&g);
		}
		ok = !memcmp(whole->px, strips->px, whole->w * whole->h * sizeof(u32));
	}
	/* Change only the horizon between wake ticks. The same crest must
	 * reflect the new sky even though its displacement stays cached. */
	if (ok) {
		u32 sky = town.now.sky[3];
		int at = 719 * whole->w + 300;

		g.clip = box_make(300, 719, 303, 720);
		river_touch(300, 718, 5);
		town.now.sky[3] = HEX(0x000000);
		effects_ready(whole->w);
		g.im = whole;
		river_draw(&g);
		town.now.sky[3] = HEX(0xffffff);
		effects_ready(strips->w);
		g.im = strips;
		river_draw(&g);
		ok = (whole->px[at] & 255) < (strips->px[at] & 255);
		town.now.sky[3] = sky;
	}
	gfx_end(&g);
	return ok;
}

/* Three-pixel clips force the scalar color mix. Compare fog over bright
 * and dark channels at dawn, including saturated opacity in heavy rain. */
static int mist_rows(Image* whole, Image* strips)
{
	u32 seed = 718;
	Gfx g;
	int i;

	town.now.hour = 6.8f;
	town.now.haze = HEX(0xd59147);
	town.season = AUTUMN;
	for (i = 0; i < whole->w * whole->h; i++) {
		whole->px[i] = strips->px[i] = rnd(&seed);
	}
	for (i = 0; i < 4; i++) {
		int x;
		u32 before = checksum(whole);

		town.zoom = 0.75f + (float) i * 0.125f;
		town.rain = i & 1 ? 1 : 0;
		town.seconds = 7.21f * (float) i;
		gfx_begin(&g, whole, town.zoom);
		g.clip.x0 = 5;
		effects_mist(&g);
		g.im = strips;
		for (x = 5; x < strips->w; x += 3) {
			g.clip.x0 = x;
			g.clip.x1 = x + 3 < strips->w ? x + 3 : strips->w;
			effects_mist(&g);
		}
		gfx_end(&g);
		if (checksum(whole) == before || memcmp(whole->px, strips->px, whole->w * whole->h * sizeof(u32)) != 0) {
			return 0;
		}
	}
	return 1;
}

/* Compare an unbroken night sky with odd-height strips. The aurora must
 * also turn off and come back at the same zoom and window size. */
static int northern_lights(Image* whole, Image* strips)
{
	Box sky = box_make(17, 3, 401, 317);
	Box cover = box_make(49, 41, 349, 295);
	Image paper = {0, 0, 0};
	Gfx g;
	int y;
	int ok;

	town.season = WINTER;
	town.now.night = 1;
	town.rain = 0;
	town.seconds = 0;
	image_clear(whole, HEX(0x182038));
	image_clear(strips, HEX(0x182038));
	effects_ready(whole->w);
	gfx_begin(&g, whole, 1);
	g.clip = sky;
	effects_sky(&g);
	/* At second zero the untrimmed fold first adds one blue unit here. */
	ok = whole->px[108 * whole->w + 191] == HEX(0x182038) && whole->px[109 * whole->w + 191] == HEX(0x182039);
	g.im = strips;
	town.season = SUMMER;
	effects_ready(strips->w);
	effects_sky(&g);
	ok = ok && checksum(whole) != checksum(strips);
	town.season = WINTER;
	effects_ready(strips->w);
	image_clear(strips, HEX(0x182038));
	for (y = sky.y0; y < sky.y1; y += 17) {
		g.clip = box_cut(sky, box_make(sky.x0, y, sky.x1, y + 17));
		effects_sky(&g);
	}
	ok = ok && !memcmp(whole->px, strips->px, whole->w * whole->h * sizeof(u32));
	/* The hidden sky differs until the sheet is laid over it. Check the
	 * lowest alpha that completely suppresses the background. */
	image_clear(strips, HEX(0x182038));
	g.covered = &cover;
	for (y = sky.y0; y < sky.y1; y += 17) {
		g.clip = box_cut(sky, box_make(sky.x0, y, sky.x1, y + 17));
		effects_sky(&g);
	}
	ok = ok && checksum(whole) != checksum(strips);
	image_new(&paper, cover.x1 - cover.x0, cover.y1 - cover.y0);
	image_clear(&paper, 0xfedecaa3u);
	image_blend(whole, &paper, cover.x0, cover.y0, 0, 1);
	image_blend(strips, &paper, cover.x0, cover.y0, 0, 1);
	image_free(&paper);
	gfx_reuse(&g, whole, 1);
	ok = ok && !g.covered;
	gfx_end(&g);
	return ok && !memcmp(whole->px, strips->px, whole->w * whole->h * sizeof(u32));
}

/* Rebuild the same sky in strips after a different sky at the same size. */
static int changing_sky(Image* whole, Image* strips)
{
	Box sky = box_make(540, 0, 1200, 411);
	Gfx g;
	int i;
	int y;
	int ok = 1;

	gfx_begin(&g, whole, town.zoom);
	for (i = 0; i < 3 && ok; i++) {
		float night = i == 1 ? 1 : 0;
		float rain = i == 2 ? 0.8f : 0;

		town.now.night = night;
		town.rain = rain;
		effects_ready(whole->w);
		g.im = whole;
		g.clip = sky;
		image_clear(whole, HEX(0x182038));
		effects_sky(&g);

		town.now.night = 1 - night;
		town.rain = 0;
		effects_ready(strips->w);
		town.now.night = night;
		town.rain = rain;
		effects_ready(strips->w);
		g.im = strips;
		image_clear(strips, HEX(0x182038));
		for (y = sky.y0; y < sky.y1; y += 13) {
			g.clip = box_cut(sky, box_make(sky.x0, y, sky.x1, y + 13));
			effects_sky(&g);
		}
		ok = !memcmp(whole->px, strips->px, whole->w * whole->h * sizeof(u32));
	}
	gfx_end(&g);
	return ok;
}

/* Compare the visible town with an unclipped draw, including both sides of the waterline. */
static int descent(Gfx* g, Image* cropped, const Arms* arms)
{
	static const int down[] = {520, 329, 195, 155, 154, 153, 31, 0};
	Image frame = {0, 0, 0};
	float night = town.now.night;
	int ok = 1;
	int i;

	if (!image_new(&frame, g->im->w, g->im->h) || !scene_fall_open()) {
		return 0;
	}
	image_clear(&frame, 0);
	image_clear(g->im, 0);
	/* At 195 rows down the watchman's lantern reaches the last three visible rows. */
	town.now.night = 1;
	scene_live(g, 0, arms, 1, 0, 0, 0);
	for (i = 0; i < (int) (sizeof(down) / sizeof(down[0])); i++) {
		int end = (frame.h - down[i]) * frame.w;

		image_clear(cropped, 0);
		scene_fall(&frame, cropped, arms, (float) down[i]);
		if (memcmp(cropped->px, g->im->px, end * sizeof(u32)) != 0 ||
			(down[i] >= 48 && cropped->px[(frame.h - 1) * frame.w])) {
			ok = 0;
			break;
		}
	}
	town.now.night = night;
	scene_fall_close();
	image_free(&frame);
	return ok;
}

/* A mixed run may hide a clip, but a claimed solid clip must have no gaps. */
static int solid_bands(void)
{
	int picture;
	int covered = 0;
	int exposed = 0;

	for (picture = ART_HILLS; picture <= ART_FRONT; picture++) {
		const Image* im = town.picture + picture;
		int shift;

		for (shift = -24; shift <= -4; shift += 5) {
			int y;

			for (y = 180; y < WATER_Y; y += 17) {
				int x;

				for (x = 0; x < SCENE_W; x += 113) {
					Box b = box_make(x, y, x + 113 < SCENE_W ? x + 113 : SCENE_W, y + 17);
					int row;

					if (!art_covers(im, picture, shift, &b)) {
						exposed++;
						continue;
					}
					covered++;
					if (b.x0 < shift || b.x1 > shift + im->w || b.y1 > im->h) {
						return 0;
					}
					for (row = b.y0; row < b.y1; row++) {
						int col;

						for (col = b.x0; col < b.x1; col++) {
							if ((im->px[row * im->w + col - shift] >> 24) != 255) {
								return 0;
							}
						}
					}
				}
			}
		}
	}
	return covered && exposed;
}

static int bands(void)
{
	static Bands b;
	Gfx g;
	Arms arms;
	int i;

	memset(&b, 0, sizeof(b));
	if (!open_frame(&b.stage, 14, WINTER) || !image_new(&b.copy, b.stage.w, b.stage.h)) {
		return 2;
	}
	arms_make(&arms, 0);
	scene_paint(1, 14, WINTER);
	scene_step(0, 0);
	gfx_begin(&g, &b.stage, 1);
	if (!solid_bands() || !descent(&g, &b.copy, &arms)) {
		return 1;
	}
	image_copy(&b.copy, &b.stage, 0);
	for (i = 0; i < 5; i++) {
		int k;
		int first = i < 2 || i == 4;

		/* Finish the previous clip alongside the sky, then alongside water alone. */
		if (i == 1) {
			g.clip = box_make(616, 0, 1200, 720);
			b.clip[1] = box_make(0, 0, 48, 720);
		}
		if (i == 2) {
			/* Pull land from the gap on both sides, then overlap the two margins. */
			river_touch(42, 600, 8);
			river_touch(618, 600, 8);
			effects_ready(b.stage.w);
			if (!reflected_clips(&b, &arms, g.clip, b.clip[1], 1) ||
				!reflected_clips(&b, &arms, g.clip, box_make(0, 0, 612, 720), 1) ||
				!reflected_clips(&b, &arms, box_make(0, 0, 1200, 720), box_make(0, 0, 0, 0), 1) ||
				!reflected_clips(&b, &arms, box_make(510, 506, 618, 720), box_make(48, 0, 618, 42), 0)) {
				return 1;
			}
			g.clip = box_make(510, 580, 618, 720);
			b.clip[1] = box_make(48, 0, 618, 42);
		}
		if (i == 3) {
			g.clip = box_make(46, 682, 512, 720);
			b.clip[1] = box_make(0, 0, 0, 0);
			gfx_pool = strip_first;
		}
		if (i == 4) {
			scene_hole();
			g.clip = box_make(603, 19, 1188, 697);
			b.clip[1] = box_make(0, 0, 48, 720);
		}
		if (first) {
			scene_step(i == 4 ? 1.0f : 0.02f, 0);
		}
		b.ready = first;
		b.clip[0] = g.clip;
		memset(b.copied, 0, sizeof(b.copied));
		scene_live(
			&g,
			box_empty(b.clip + 1) ? 0 : b.clip + 1,
			&arms,
			first,
			first ? 0 : finish_previous,
			copy_band,
			&b
		);
		gfx_pool = 0;
		for (k = 0; k < 2; k++) {
			int y;

			for (y = b.clip[k].y0; y < b.clip[k].y1; y++) {
				if (memchr(b.copied[y] + b.clip[k].x0, 0, b.clip[k].x1 - b.clip[k].x0)) {
					return 1;
				}
			}
		}
		if (memcmp(&g.clip, &b.clip[0], sizeof(Box)) != 0 ||
			memcmp(b.stage.px, b.copy.px, b.stage.w * b.stage.h * sizeof(u32)) != 0) {
			return 1;
		}
	}
	/* Only the outer glow of the ferry lantern crosses the tile boundary. */
	town.seconds = 18.7f;
	town.now.night = 1;
	image_clear(&b.stage, HEX(0x101010));
	image_clear(&b.copy, HEX(0x101010));
	g.clip = box_make(820, 576, 1040, 720);
	life_river(&g);
	g.im = &b.copy;
	g.clip.x1 = 930;
	life_river(&g);
	g.clip = box_make(930, 576, 1040, 720);
	g.prefix = 930 - 820;
	life_river(&g);
	if (memcmp(b.stage.px, b.copy.px, b.stage.w * b.stage.h * sizeof(u32)) != 0) {
		return 1;
	}
	gfx_end(&g);
	if (!river_rows(&b.stage, &b.copy) || !reflected_rows(&b.stage, &b.copy) || !northern_lights(&b.stage, &b.copy) ||
		!changing_sky(&b.stage, &b.copy) || !mist_rows(&b.stage, &b.copy)) {
		return 1;
	}
	image_free(&b.stage);
	image_free(&b.copy);
	return !tiled_paths() || !tiled_pictures() || !radial_bands();
}

static int frames(int count, float hour, int season)
{
	Image frame = {0, 0, 0};
	clock_t start;
	double seconds;
	int i;

	if (count < 1 || season < SPRING || season > WINTER || !open_frame(&frame, hour, season)) {
		return 2;
	}
	settle(&frame);
	start = clock();
	for (i = 0; i < count; i++) {
		ui_tick(1.0f / 60);
		ui_paint(&frame);
	}
	seconds = (double) (clock() - start) / CLOCKS_PER_SEC;
	printf(
		"%d frames, %.6f CPU seconds, %.2f us/frame, pixels %08lx\n",
		count,
		seconds,
		1e6 * seconds / count,
		(unsigned long) checksum(&frame)
	);
	return 0;
}

static int animation_clock(void)
{
	int i;
	float start;
	float advanced;

	for (i = 0; i < 8192; i++) {
		scene_step(0.0625f, 0);
	}
	start = town.seconds;
	for (i = 0; i < 200; i++) {
		scene_step(0.00001f, 0);
	}
	advanced = town.seconds - start;
	return start == 512 && advanced > 0.0019f && advanced < 0.0021f ? 0 : 2;
}

static int wakes(int hz, int rain)
{
	Image frame = {0, 0, 0};
	Gfx g;
	u32 seed = 17;
	int i;

	if (hz < 1 || hz > 100000) {
		return 2;
	}
	gfx_prepare();
	town.zoom = 1;
	town.now.hour = 14;
	town.now.light = HEX(0xffffff);
	if (rain) {
		weather_shower();
		town.rain = 1;
	}
	image_new(&frame, SCENE_W, SCENE_H);
	gfx_begin(&g, &frame, 1);
	g.clip.y0 = WATER_Y;
	for (i = 0; i < frame.w * WATER_Y; i++) {
		frame.px[i] = rnd(&seed) | 0xff000000u;
	}
	for (i = 1; i <= hz; i++) {
		float step = 1.0f / (float) hz;

		town.seconds = (float) i / (float) hz;
		life_stir(step);
		effects_step(step);
	}
	for (i = 0; i < 3; i++) {
		if (i == 1) {
			life_stir(0);
			effects_step(0);
		}
		if (i == 2) {
			river_splash(904, 676);
		}
		effects_ready(frame.w);
		river_draw(&g);
		printf("%08lx\n", (unsigned long) checksum(&frame));
	}
	gfx_end(&g);
	image_free(&frame);
	return 0;
}

static void weather(void)
{
	static const struct {
		int season;
		float seconds, offset, rain;
	} steps[] = {
		{SUMMER, 0, 0, 0},
		{WINTER, 0, 0, 0},
		{WINTER, 0, 6, 0},
		{WINTER, 1, 6, 0},
		{WINTER, 1, 6, 1},
		{WINTER, 1, 6, 0},
		{SUMMER, 1, 6, 0},
		{SPRING, 1, 6, 0},
		{AUTUMN, 1, 6, 0},
		{WINTER, 1, 6, 0.25f},
		{WINTER, 1, 6, 1},
		{WINTER, 0, 0, 0},
		{SUMMER, 1, 0, 66.5f / 520},
		{SUMMER, 1, 0, 67.0f / 520},
		{SUMMER, 1, 0, 67.5f / 520}
	};
	Image frame = {0, 0, 0};
	Gfx g;
	int i;

	gfx_prepare();
	town.zoom = 1;
	town.now.light = HEX(0xffffff);
	image_new(&frame, SCENE_W, SCENE_H);
	gfx_begin(&g, &frame, town.zoom);
	for (i = 0; i < (int) (sizeof(steps) / sizeof(steps[0])); i++) {
		town.season = steps[i].season;
		town.seconds = steps[i].seconds;
		town.off[LAYER_FRONT] = steps[i].offset;
		town.rain = steps[i].rain;
		image_clear(&frame, HEX(0x000000));
		effects_ready(frame.w);
		weather_draw(&g);
		printf("%08lx\n", (unsigned long) checksum(&frame));
	}
	gfx_end(&g);
	image_free(&frame);
}

/* A steady sun still casts moving shadows. Changing the flash between
 * shadow updates must relight the town and leave no tint when it ends. */
static int moving_shade(void)
{
	const Image* front = town.picture + ART_FRONT;
	u32 start, later, flash;

	scene_paint(1, 14, WINTER);
	town.seconds = 1;
	town_light(10000);
	start = checksum(front);
	town.seconds += 0.1f;
	town_light(10000);
	if (checksum(front) != start) {
		return 0;
	}
	town.seconds += 1;
	gfx_pool = reverse_pass;
	town_light(10000);
	gfx_pool = 0;
	later = checksum(front);
	town.flash[2] = 0.25f;
	town_light(10000);
	flash = checksum(front);
	town.flash[2] = 0;
	town_light(10000);
	return start != later && later != flash && later == checksum(front);
}

static int shadows(void)
{
	u8 shade[ART_CELLS_X * ART_CELLS_Y];
	u32 size;
	u8* data = load("res/town.bin", &size);
	ArtLight light;
	const ArtFrame* f;
	Image kept = {0, 0, 0};
	Image full = {0, 0, 0};
	int i;
	int changed = 0;

	if (!art_open(data, size) || !art_fit(ART_FRONT, 0.875f, WINTER)) {
		return 2;
	}
	f = art_frame(ART_FRONT);
	image_new(&kept, f->w, f->h);
	image_new(&full, f->w, f->h);
	memset(&light, 0, sizeof(light));
	for (i = 0; i < ART_LIGHTS; i++) {
		light.light[i][0] = light.light[i][1] = light.light[i][2] = 0.5f;
	}
	art_light(0, &light);
	art_shade(shade);
	for (i = 0; i < 8; i++) {
		int y;
		size_t bytes = (size_t) f->w * f->h * sizeof(u32);

		/* Move a shadow across the roofs, then restore the original light. */
		memset(shade, 255, sizeof(shade));
		if (i > 0 && i < 7) {
			for (y = 0; y < ART_CELLS_Y; y++) {
				memset(shade + y * ART_CELLS_X + i * 10, 45, 9);
			}
		}
		art_rows(&kept, ART_FRONT, 0, 0, f->h, i != 0);
		if (i && memcmp(kept.px, full.px, bytes) != 0) {
			changed++;
		}
		art_rows(&full, ART_FRONT, 0, 0, f->h, 0);
		if (memcmp(kept.px, full.px, bytes) != 0) {
			return 1;
		}
	}
	art_shade(0);
	image_free(&kept);
	image_free(&full);
	if (!moving_shade()) {
		return 1;
	}
	scene_free();
	art_free();
	free(data);
	return !changed;
}

/* Reuse one band across changes of light, design, clip, wind and zoom. */
static int cloth(void)
{
	ArmsPaint kept = {0};
	Image images[2] = {{0}};
	Arms arms;
	int i, j;
	int ok = 1;

	image_new(images, 160, 96);
	image_new(images + 1, 160, 96);
	for (i = 0; i < 48 && ok; i++) {
		float zoom = 0.5f + (float) (i / 12) * 0.5f;
		float wave = (float) i * 0.47f;
		u32 light = i % 4 < 2 ? HEX(0xffefdf) : HEX(0x645682);

		arms_make(&arms, (u32) (i / 5));
		for (j = 0; j < 2; j++) {
			ArmsPaint fresh = {0};
			ArmsPaint* paint = j ? &fresh : &kept;
			Gfx g;

			image_clear(images + j, HEX(0x739197));
			gfx_begin(&g, images + j, zoom);
			g.clip.y0 = i % 3 == 0 ? 14 : 0;
			g.clip.y1 = i % 3 == 1 ? 28 : 96;
			paint->design = &arms;
			arms_banner(&g, paint, 2, 8, 33, 21, wave, light);
			arms_draw(&g, paint, 44 + 0.3f * (float) sin(wave), 5, 24, light, i % 6 ? 3.5f : 0);
			gfx_end(&g);
			arms_end(&fresh);
		}
		ok = !memcmp(images[0].px, images[1].px, 160 * 96 * sizeof(u32));
	}
	image_free(images);
	image_free(images + 1);
	arms_end(&kept);
	return ok;
}

static int sail(void)
{
	Image frame = {0, 0, 0};
	Gfx g;
	u32 size;
	u8* data = load("res/town.bin", &size);
	int i;

	gfx_prepare();
	if (!cloth() || !art_open(data, size)) {
		return 2;
	}
	scene_paint(1, 14, WINTER);
	scene_step(0, 0);
	image_new(&frame, SCENE_W, SCENE_H);
	gfx_begin(&g, &frame, 1);
	gfx_clip(&g, SHIP_X - 30, WATER_Y - 80, 60, 60);
	for (i = 0; i < 7; i++) {
		Arms arms;
		if (i == 3 || i == 5) {
			life_click(ON_SHIP, 812, 575);
		}
		if (i >= 3) {
			life_stir(0.5f);
		}

		arms_make(&arms, i == 1 ? 1u : 0u);
		image_clear(&frame, 0);
		scene_live(&g, 0, &arms, 1, 0, 0, 0);
		printf("%08lx\n", (unsigned long) checksum(&frame));
	}
	gfx_end(&g);
	image_free(&frame);
	scene_free();
	art_free();
	free(data);
	return 0;
}

int main(int argc, char** argv)
{
	const char* what = argc > 1 ? argv[1] : "";

	if (!strcmp(what, "layout")) {
		layout();
	}
	else if (!strcmp(what, "blend")) {
		blend();
	}
	else if (!strcmp(what, "jpeg") && argc == 4) {
		jpeg(argv[2], atoi(argv[3]));
	}
	else if (!strcmp(what, "sound")) {
		sound();
	}
	else if (!strcmp(what, "town") && argc == 3) {
		return town_clicks(atoi(argv[2]));
	}
	else if (!strcmp(what, "sky") && argc == 3) {
		return sky_clicks(atoi(argv[2]));
	}
	else if (!strcmp(what, "secrets") && argc == 3) {
		return secrets(atoi(argv[2]));
	}
	else if (!strcmp(what, "clock")) {
		return animation_clock();
	}
	else if (!strcmp(what, "wakes") && argc == 4) {
		return wakes(atoi(argv[2]), atoi(argv[3]));
	}
	else if (!strcmp(what, "weather")) {
		weather();
	}
	else if (!strcmp(what, "shadows")) {
		return shadows();
	}
	else if (!strcmp(what, "sail")) {
		return sail();
	}
	else if (!strcmp(what, "present")) {
		return present();
	}
	else if (!strcmp(what, "candle")) {
		return candle();
	}
	else if (!strcmp(what, "bands")) {
		return bands();
	}
	else if (!strcmp(what, "frames") && (argc == 4 || argc == 5)) {
		return frames(atoi(argv[2]), (float) atof(argv[3]), argc == 5 ? atoi(argv[4]) : SUMMER);
	}
	else {
		fprintf(
			stderr,
			"usage: probe layout | blend | jpeg FILE 0|1 | sound | town 0|1 | sky 0|1 | secrets 0|1 "
			"| clock | wakes HZ RAIN | weather | shadows | sail | present | candle | bands | frames COUNT HOUR "
			"[SEASON]\n"
		);
		return 2;
	}
	return 0;
}
