/* Draws the icon of the launcher, its wax seal, into an ICO file.
 *
 *   icon OUT.ico */
#include "../src/seal.h"

#include <stdio.h>

#define SIZES 7

static void put16(FILE* f, unsigned int v)
{
	fputc((int) (v & 255), f);
	fputc((int) (v >> 8 & 255), f);
}

static void put32(FILE* f, unsigned int v)
{
	put16(f, v & 0xffff);
	put16(f, v >> 16);
}

static u32 average(const Image* im, int left, int top, int k)
{
	u32 sum[4] = {0, 0, 0, 0};
	int x;
	int y;
	int i;

	for (y = top; y < top + k; y++) {
		for (x = left; x < left + k; x++) {
			for (i = 0; i < 4; i++) {
				sum[i] += im->px[y * im->w + x] >> (i * 8) & 255;
			}
		}
	}
	return sum[3] / (u32) (k * k) << 24 | sum[2] / (u32) (k * k) << 16 | sum[1] / (u32) (k * k) << 8 |
		   sum[0] / (u32) (k * k);
}

int main(int argc, char** argv)
{
	static const int sizes[SIZES] = {16, 20, 24, 32, 48, 64, 256};
	unsigned int at = 6 + 16 * SIZES;
	Arms arms;
	FILE* f;
	int i;

	if (argc != 2 || (f = fopen(argv[1], "wb")) == 0) {
		fprintf(stderr, "usage: icon OUT.ico\n");
		return 2;
	}
	arms_make(&arms, 0);
	put16(f, 0);
	put16(f, 1);
	put16(f, SIZES);
	for (i = 0; i < SIZES; i++) {
		unsigned int n = (unsigned int) sizes[i];
		unsigned int bytes = 40 + n * n * 4 + (n + 31) / 32 * 4 * n;

		fputc((int) (n & 255), f);
		fputc((int) (n & 255), f);
		fputc(0, f);
		fputc(0, f);
		put16(f, 1);
		put16(f, 32);
		put32(f, bytes);
		put32(f, at);
		at += bytes;
	}
	for (i = 0; i < SIZES; i++) {
		int n = sizes[i];
		int k = n < 64 ? 6 : 2; /* drawn larger, then averaged */
		float zoom = (float) n / (2.24f * SEAL_R);
		Image im = {0, 0, 0};
		Point light = {-60, -80};
		Gfx g;
		int x;
		int y;

		if (!image_new(&im, n * k, n * k)) {
			return 1;
		}
		gfx_begin(&g, &im, zoom * (float) k);
		if (!seal_shape(zoom * (float) k, &arms, "")) {
			return 1;
		}
		seal_light(light, 1, 0);
		seal_draw(&g, 1.10f * SEAL_R, 1.08f * SEAL_R, 0);
		gfx_end(&g);
		put32(f, 40);
		put32(f, (unsigned int) n);
		put32(f, (unsigned int) n * 2);
		put16(f, 1);
		put16(f, 32);
		for (x = 0; x < 6; x++) {
			put32(f, 0);
		}
		for (y = n - 1; y >= 0; y--) {
			for (x = 0; x < n; x++) {
				u32 c = average(&im, x * k, y * k, k);
				u32 a = c >> 24;

				/* An icon keeps its colors without the alpha in them. */
				if (a) {
					u32 r = (c >> 16 & 255) * 255 / a;
					u32 gr = (c >> 8 & 255) * 255 / a;
					u32 b = (c & 255) * 255 / a;

					c = a << 24 | (r > 255 ? 255 : r) << 16 | (gr > 255 ? 255 : gr) << 8 | (b > 255 ? 255 : b);
				}
				put32(f, c);
			}
		}
		for (x = 0; x < (n + 31) / 32 * 4 * n; x++) {
			fputc(0, f);
		}
		image_free(&im);
	}
	return fclose(f) != 0;
}
