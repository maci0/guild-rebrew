#include "jpeg.h"

#include <stdlib.h>
#include <string.h>

#define FAST 9

typedef struct {
	u16 fast[1 << FAST]; /* length << 8 | value for short codes, 0 for longer ones */
	int top[17];         /* first code that is too long for each length, aligned to 16 bits */
	int delta[17];
	u8 value[256];
} Huffman;

typedef struct {
	int id;
	int across;
	int down;
	int quant;
	int dc;
	int ac;
	int last;
	int step; /* samples along one side of a block: 8, or 4 at half size */
	int w;    /* of the buffer, whole blocks */
	int h;
	u8* px;
} Part;

typedef struct {
	const u8* at;
	const u8* end;
	u32 bits; /* the next bits, aligned to the top */
	int have;
	Huffman huff[2][4];
	u16 quant[4][64];
	Part part[3];
	int parts;
	int w;
	int h;
	int restart;
} Jpeg;

static const u8 zigzag[64] = {0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48,
							  41, 34, 27, 20, 13, 6,  7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23,
							  30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};

static u8 clamp8(int v)
{
	return (u8) (v < 0 ? 0 : v > 255 ? 255 : v);
}

static int build(Huffman* h, const u8* counts, const u8* values, int total)
{
	int code = 0;
	int k = 0;
	int length;
	int i;

	memset(h, 0, sizeof(*h));
	memcpy(h->value, values, (size_t) total);
	for (length = 1; length <= 16; length++) {
		h->delta[length] = k - code;
		for (i = 0; i < counts[length - 1]; i++, k++, code++) {
			if (length <= FAST) {
				int first = code << (FAST - length);
				int n;

				if (first + (1 << (FAST - length)) > 1 << FAST) {
					return 0;
				}
				for (n = 0; n < 1 << (FAST - length); n++) {
					h->fast[first + n] = (u16) (length << 8 | h->value[k]);
				}
			}
		}
		if (code > 1 << length) {
			return 0;
		}
		h->top[length] = code << (16 - length);
		code <<= 1;
	}
	return 1;
}

static void fill(Jpeg* j)
{
	while (j->have <= 24) {
		u32 b = 0;

		if (j->at < j->end) {
			b = *j->at;
			if (b == 0xff) {
				if (j->at + 1 < j->end && j->at[1] == 0) {
					j->at += 2;
				}
				else {
					b = 0; /* A marker: zeros from here on. */
				}
			}
			else {
				j->at++;
			}
		}
		j->bits |= b << (24 - j->have);
		j->have += 8;
	}
}

static int symbol(Jpeg* j, const Huffman* h)
{
	int code;
	int length;

	fill(j);
	code = h->fast[j->bits >> (32 - FAST)];
	if (code) {
		length = code >> 8;
		j->bits <<= length;
		j->have -= length;
		return code & 255;
	}
	code = (int) (j->bits >> 16);
	/* A table that the file never defined has no codes at all. */
	for (length = FAST + 1; length <= 16 && code >= h->top[length]; length++) {
	}
	if (length > 16) {
		return -1;
	}
	code = (int) (j->bits >> (32 - length)) + h->delta[length];
	if (code < 0 || code > 255) {
		return -1;
	}
	j->bits <<= length;
	j->have -= length;
	return h->value[code];
}

static int number(Jpeg* j, int n)
{
	int v;

	if (!n) {
		return 0;
	}
	fill(j);
	v = (int) (j->bits >> (32 - n));
	j->bits <<= n;
	j->have -= n;
	return v < 1 << (n - 1) ? v - (1 << n) + 1 : v;
}

/* Damaged data could exceed what the transform can hold. */
static int coefficient(int v, int q)
{
	v = v < -4096 ? -4096 : v > 4096 ? 4096 : v;
	v *= q;
	return v < -2048 ? -2048 : v > 2047 ? 2047 : v;
}

static int block(Jpeg* j, Part* p, int* c)
{
	const u16* q = j->quant[p->quant];
	int s = symbol(j, &j->huff[0][p->dc]);
	int k;

	memset(c, 0, 64 * sizeof(int));
	if (s < 0 || s > 11) {
		return 0;
	}
	p->last += number(j, s);
	c[0] = coefficient(p->last, q[0]);
	for (k = 1; k < 64; k++) {
		s = symbol(j, &j->huff[1][p->ac]);
		if (s < 0) {
			return 0;
		}
		if (!(s & 15)) {
			if (s != 0xf0) {
				break;
			}
			k += 15;
			continue;
		}
		k += s >> 4;
		if (k > 63) {
			return 0;
		}
		c[zigzag[k]] = coefficient(number(j, s & 15), q[k]);
	}
	return 1;
}

/* One row or column of the inverse transform, after Loeffler, Ligtenberg and Moschytz. */

static void eight(const int* s, int n, int* d, int round, int shift)
{
	int p1 = (s[2 * n] + s[6 * n]) * 2217;
	int t2 = p1 - s[6 * n] * 7567;
	int t3 = p1 + s[2 * n] * 3135;
	int t0 = (s[0] + s[4 * n]) * 4096;
	int t1 = (s[0] - s[4 * n]) * 4096;
	int x0 = t0 + t3 + round;
	int x3 = t0 - t3 + round;
	int x1 = t1 + t2 + round;
	int x2 = t1 - t2 + round;
	int a = s[7 * n];
	int b = s[5 * n];
	int c = s[3 * n];
	int e = s[n];
	int p3 = a + c;
	int p4 = b + e;
	int p5 = (p3 + p4) * 4816;
	int q1 = (a + e) * -3685;
	int q2 = (b + c) * -10497;
	int q3 = p5 + p3 * -8034;
	int q4 = p5 + p4 * -1597;

	a = a * 1223 + q1 + q3;
	b = b * 8410 + q2 + q4;
	c = c * 12586 + q2 + q3;
	e = e * 6149 + q1 + q4;
	d[0] = (x0 + e) >> shift;
	d[7] = (x0 - e) >> shift;
	d[1] = (x1 + c) >> shift;
	d[6] = (x1 - c) >> shift;
	d[2] = (x2 + b) >> shift;
	d[5] = (x2 - b) >> shift;
	d[3] = (x3 + a) >> shift;
	d[4] = (x3 - a) >> shift;
}

static void block8(const int* c, u8* out, int pitch)
{
	int mid[64];
	int line[8];
	int i;
	int k;

	for (i = 0; i < 8; i++) {
		eight(c + i, 8, line, 512, 10);
		for (k = 0; k < 8; k++) {
			mid[k * 8 + i] = line[k];
		}
	}
	for (i = 0; i < 8; i++) {
		eight(mid + i * 8, 1, line, 65536 + (128 << 17), 17);
		for (k = 0; k < 8; k++) {
			out[k] = clamp8(line[k]);
		}
		out += pitch;
	}
}

/* The same block at half its size: only the low frequencies count. */
static void block4(const int* c, u8* out, int pitch)
{
	int mid[16];
	int i;

	for (i = 0; i < 4; i++) {
		int a = (c[i] + c[16 + i]) * 2896;
		int b = (c[i] - c[16 + i]) * 2896;
		int p = c[8 + i] * 3784 + c[24 + i] * 1567;
		int q = c[8 + i] * 1567 - c[24 + i] * 3784;

		mid[i] = (a + p + 512) >> 10;
		mid[4 + i] = (b + q + 512) >> 10;
		mid[8 + i] = (b - q + 512) >> 10;
		mid[12 + i] = (a - p + 512) >> 10;
	}
	for (i = 0; i < 4; i++) {
		const int* m = mid + i * 4;
		int a = (m[0] + m[2]) * 2896 + 32768 + (128 << 16);
		int b = (m[0] - m[2]) * 2896 + 32768 + (128 << 16);
		int p = m[1] * 3784 + m[3] * 1567;
		int q = m[1] * 1567 - m[3] * 3784;

		out[0] = clamp8((a + p) >> 16);
		out[1] = clamp8((b + q) >> 16);
		out[2] = clamp8((b - q) >> 16);
		out[3] = clamp8((a - p) >> 16);
		out += pitch;
	}
}

/* Gives each part room for its pixels. */
static int make_parts(Jpeg* j, int columns, int rows)
{
	int i;

	for (i = 0; i < j->parts; i++) {
		Part* p = j->part + i;

		p->w = columns * p->across * p->step;
		p->h = rows * p->down * p->step;
		p->px = (u8*) malloc((size_t) p->w * (size_t) p->h);
		if (!p->px) {
			return 0;
		}
	}
	return 1;
}

/* Goes on behind the next restart mark, where the counting begins again. */
static void restart(Jpeg* j)
{
	int i;

	j->bits = 0;
	j->have = 0;
	while (j->at + 1 < j->end && !(j->at[0] == 0xff && j->at[1] >= 0xd0 && j->at[1] <= 0xd7)) {
		j->at++;
	}
	j->at += j->at + 1 < j->end ? 2 : 0;
	for (i = 0; i < j->parts; i++) {
		j->part[i].last = 0;
	}
}

static int scan(Jpeg* j)
{
	int most_across = 1;
	int most_down = 1;
	int columns;
	int rows;
	int left = j->restart;
	int x;
	int y;
	int i;

	for (i = 0; i < j->parts; i++) {
		if (j->part[i].across > most_across) {
			most_across = j->part[i].across;
		}
		if (j->part[i].down > most_down) {
			most_down = j->part[i].down;
		}
	}
	columns = (j->w + 8 * most_across - 1) / (8 * most_across);
	rows = (j->h + 8 * most_down - 1) / (8 * most_down);
	if (!make_parts(j, columns, rows)) {
		return 0;
	}
	for (y = 0; y < rows; y++) {
		for (x = 0; x < columns; x++) {
			for (i = 0; i < j->parts; i++) {
				Part* p = j->part + i;
				int bx;
				int by;

				for (by = 0; by < p->down; by++) {
					for (bx = 0; bx < p->across; bx++) {
						int c[64];
						u8* out = p->px + (y * p->down + by) * p->step * p->w + (x * p->across + bx) * p->step;

						if (!block(j, p, c)) {
							return 0;
						}
						if (p->step == 8) {
							block8(c, out, p->w);
						}
						else {
							block4(c, out, p->w);
						}
					}
				}
			}
			if (j->restart && !--left) {
				left = j->restart;
				restart(j);
			}
		}
	}
	return 1;
}

/* The marks after 0xff that begin a segment. */
enum {
	FRAME = 0xc0,
	HUFFMAN = 0xc4,
	START = 0xd8,
	SCAN = 0xda,
	QUANT = 0xdb,
	RESTART = 0xdd
};

/* These read one segment of the header from `p` to `stop`. They return 0 if it is damaged. */

static int read_quant(Jpeg* j, const u8* p, const u8* stop)
{
	int i;

	while (stop - p >= 65) {
		if (p[0] > 3) {
			return 0;
		}
		for (i = 0; i < 64; i++) {
			j->quant[p[0]][i] = p[1 + i];
		}
		p += 65;
	}
	return 1;
}

static int read_huffman(Jpeg* j, const u8* p, const u8* stop)
{
	int i;

	while (stop - p >= 17) {
		int total = 0;

		for (i = 0; i < 16; i++) {
			total += p[1 + i];
		}
		if ((p[0] & 0xef) > 3 || total > 256 || stop - p < 17 + total ||
			!build(&j->huff[p[0] >> 4][p[0] & 3], p + 1, p + 17, total)) {
			return 0;
		}
		p += 17 + total;
	}
	return 1;
}

static int read_restart(Jpeg* j, const u8* p, const u8* stop)
{
	if (stop - p < 2) {
		return 0;
	}
	j->restart = p[0] << 8 | p[1];
	return 1;
}

static int read_frame(Jpeg* j, const u8* p, const u8* stop)
{
	int i;

	if (stop - p < 6 || p[0] != 8) {
		return 0;
	}
	j->h = p[1] << 8 | p[2];
	j->w = p[3] << 8 | p[4];
	j->parts = p[5];
	if ((j->parts != 1 && j->parts != 3) || !j->w || !j->h || j->w > 8192 || j->h > 8192 ||
		stop - p < 6 + 3 * j->parts) {
		return 0;
	}
	for (i = 0; i < j->parts; i++) {
		int most = i ? 1 : 2;

		j->part[i].id = p[6 + 3 * i];
		j->part[i].across = p[7 + 3 * i] >> 4;
		j->part[i].down = p[7 + 3 * i] & 15;
		j->part[i].quant = p[8 + 3 * i] & 3;
		if (j->part[i].across < 1 || j->part[i].across > most || j->part[i].down != j->part[i].across) {
			return 0;
		}
	}
	if (j->parts == 1) {
		j->part[0].across = j->part[0].down = 1;
	}
	return 1;
}

static int read_scan(Jpeg* j, const u8* p, const u8* stop)
{
	int i;

	if (!j->parts || stop - p < 1 + 2 * j->parts || p[0] != j->parts) {
		return 0;
	}
	for (i = 0; i < j->parts; i++) {
		if (p[1 + 2 * i] != j->part[i].id) {
			return 0;
		}
		j->part[i].dc = p[2 + 2 * i] >> 4 & 3;
		j->part[i].ac = p[2 + 2 * i] & 3;
	}
	return 1;
}

/* Reads everything before the first block of pixels. */
static int header(Jpeg* j)
{
	if (j->end - j->at < 4 || j->at[0] != 0xff || j->at[1] != START) {
		return 0;
	}
	j->at += 2;
	for (;;) {
		const u8* p = j->at + 4;
		const u8* stop;
		int mark;
		int size;
		int ok = 1;

		if (j->end - j->at < 4 || j->at[0] != 0xff) {
			return 0;
		}
		mark = j->at[1];
		size = j->at[2] << 8 | j->at[3];
		if (size < 2 || size + 2 > j->end - j->at) {
			return 0;
		}
		stop = j->at + 2 + size;
		j->at = stop;
		switch (mark) {
		case QUANT:
			ok = read_quant(j, p, stop);
			break;
		case HUFFMAN:
			ok = read_huffman(j, p, stop);
			break;
		case RESTART:
			ok = read_restart(j, p, stop);
			break;
		case FRAME:
			ok = read_frame(j, p, stop);
			break;
		case SCAN:
			return read_scan(j, p, stop);
		default:
			/* Other frames are progressive or stranger. */
			ok = mark <= 0xc0 || mark >= 0xd0 || mark == 0xc8 || mark == 0xcc;
			break;
		}
		if (!ok) {
			return 0;
		}
	}
}

/* A sample of a part that may have fewer of them than the picture, smooth between its samples. */
static int between(const Part* p, int x, int y, int share)
{
	int fx;
	int fy;
	int x1;
	int y1;
	const u8* a;
	const u8* b;

	if (share == 1) {
		return p->px[y * p->w + x];
	}
	fx = 2 * x - 1 + 4;
	fy = 2 * y - 1 + 4;
	x = (fx >> 2) - 1;
	y = (fy >> 2) - 1;
	fx &= 3;
	fy &= 3;
	x1 = x + 1 < p->w ? x + 1 : x;
	y1 = y + 1 < p->h ? y + 1 : y;
	x = x < 0 ? 0 : x;
	y = y < 0 ? 0 : y;
	a = p->px + y * p->w;
	b = p->px + y1 * p->w;
	return ((a[x] * (4 - fx) + a[x1] * fx) * (4 - fy) + (b[x] * (4 - fx) + b[x1] * fx) * fy + 8) >> 4;
}

static int finish(Jpeg* j, Picture* to, int half)
{
	int w = half ? (j->w + 1) / 2 : j->w;
	int h = half ? (j->h + 1) / 2 : j->h;
	int share;
	int x;
	int y;
	int i;

	to->w = w;
	to->h = h;
	to->parts = j->parts;
	for (i = 0; i < j->parts; i++) {
		to->part[i] = (u8*) malloc((size_t) w * (size_t) h);
		if (!to->part[i]) {
			return 0;
		}
	}
	if (j->parts == 1) {
		for (y = 0; y < h; y++) {
			memcpy(to->part[0] + y * w, j->part[0].px + y * j->part[0].w, (size_t) w);
		}
		return 1;
	}
	share = j->part[0].w / j->part[1].w;
	for (y = 0; y < h; y++) {
		const u8* luma = j->part[0].px + y * j->part[0].w;
		u8* r = to->part[0] + y * w;
		u8* g = to->part[1] + y * w;
		u8* b = to->part[2] + y * w;

		for (x = 0; x < w; x++) {
			int l = (luma[x] << 16) + 32768;
			int u = between(j->part + 1, x, y, share) - 128;
			int v = between(j->part + 2, x, y, share) - 128;

			r[x] = clamp8((l + v * 91881) >> 16);
			g[x] = clamp8((l - u * 22554 - v * 46802) >> 16);
			b[x] = clamp8((l + u * 116130) >> 16);
		}
	}
	return 1;
}

void picture_free(Picture* p)
{
	int i;

	for (i = 0; i < 3; i++) {
		free(p->part[i]);
	}
	memset(p, 0, sizeof(*p));
}

int jpeg_read(Picture* to, const u8* data, u32 size, int half)
{
	Jpeg* j = (Jpeg*) calloc(1, sizeof(Jpeg));
	int ok = 0;
	int i;

	picture_free(to);
	if (!j) {
		return 0;
	}
	j->at = data;
	j->end = data + size;
	if (header(j)) {
		for (i = 0; i < j->parts; i++) {
			/* At half size, a part with half the samples is already small enough. */
			j->part[i].step = half && (j->part[i].across == j->part[0].across) ? 4 : 8;
		}
		ok = scan(j) && finish(j, to, half);
	}
	for (i = 0; i < 3; i++) {
		free(j->part[i].px);
	}
	free(j);
	if (!ok) {
		picture_free(to);
	}
	return ok;
}
