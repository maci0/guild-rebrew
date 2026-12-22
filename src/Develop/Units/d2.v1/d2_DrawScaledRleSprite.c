/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern int d2_ClipBottom;
#endif

/* clang-format on */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047b340 */
/* ADDRESS: GOLDDE 0x0047b350 */
int d2_DrawScaledRleSprite(int x, int y, int* surface, char* sprite, int factor)
{
	unsigned int* line_count;
	unsigned int* run;
	unsigned short* row_output;
	unsigned short* output;
	unsigned short* pixels;
	unsigned int carry;
	unsigned int n;
	unsigned int i;
	int height, clipped_height;
	int width;
	int divisor;
	int row;
	int emit;
	int screen_y;
	line_count = (unsigned int*) (sprite + 0x32);
	run = (unsigned int*) (sprite + 0x36);
	row_output = (unsigned short*) surface[7] + surface[4] * y + x;
	height = *(unsigned short*) (sprite + 0xa);
	if (height + y < d2_ClipTop) {
		return 0;
	}
	divisor = factor & 0xff;
	width = *(unsigned short*) (sprite + 6);
	if (width / divisor + x > d2_ClipRight) {
		return 0;
	}
	if (width + x < d2_ClipLeft) {
		return 0;
	}
	if (height / divisor + y > d2_ClipBottom) {
		clipped_height = (d2_ClipBottom - y) * divisor;
	}
	else {
		clipped_height = height;
	}
	carry = 0;
	if (y >= d2_ClipTop) {
		for (row = 0; row < clipped_height; row++) {
			emit = row % divisor == 0;
			output = row_output;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor; /* x86 shr masks shift count by 0x1f */
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						*output = *pixels;
						pixels += divisor;
						output++;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				row_output += surface[4];
			}
			line_count = run;
			run++;
		}
	}
	else {
		for (row = 0; row < clipped_height; row++) {
			output = row_output;
			emit = row % divisor == 0;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor; /* x86 shr masks shift count by 0x1f */
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						screen_y = row / divisor + y;
						if (screen_y >= d2_ClipTop) {
							*output = *pixels;
						}
						pixels += divisor;
						output++;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				row_output += surface[4];
			}
			line_count = run;
			run++;
		}
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x004789e0 */
unsigned int d2_DrawScaledRleSprite(int x, unsigned int y, char* s, unsigned short* spr, unsigned int zoom)
{
	unsigned short* dst;
	unsigned int* line;
	unsigned int* q;
	unsigned int off;
	int row;
	unsigned int k;
	unsigned int n;
	unsigned int r;
	unsigned short* d;
	unsigned short* src;
	int first;
	unsigned int h;
	unsigned int height;
	unsigned int width;

	q = (unsigned int*) ((char*) spr + 0x36);
	line = (unsigned int*) ((char*) spr + 0x32);
	dst = (unsigned short*) (*(int*) (s + 0x1c) + (*(int*) (s + 0x10) * (int) y + x) * 2);
	height = *(unsigned short*) ((char*) spr + 0xa);
	if ((int) (height + y) < d2_ClipTop) {
		return 0;
	}
	width = *(unsigned short*) ((char*) spr + 6);
	if (x + (int) width / (int) zoom > d2_ClipRight) {
		return 0;
	}
	if (x + (int) width < d2_ClipLeft) {
		return 0;
	}
	if ((int) height / (int) zoom + (int) y > *(int*) 0x67d968) {
		h = (*(int*) 0x67d968 - (int) y) * zoom;
	}
	else {
		h = height;
	}
	off = 0;
	row = 0;
	if ((int) y >= d2_ClipTop) {
		off = 0;
		while (row < (int) h) {
			first = (row % (int) zoom) == 0;
			d = dst;
			k = 0;
			if (*line > 0) {
				do {
					r = (*q >> 1) + off;
					d += r / zoom;
					off = r % zoom;
					if (first) {
						src = q + 2;
						r = 0;
						n = (q[1] + off) / zoom;
						if (n > 0) {
							do {
								*d = *(unsigned short*) src;
								src = (unsigned int*) ((char*) src + zoom * 2);
								d++;
								r++;
							} while (r < (q[1] + off) / zoom);
						}
						off = (q[1] + off) % zoom;
					}
					k++;
					q = (unsigned int*) ((char*) q + q[1] * 2 + 8);
				} while (k < *line);
			}
			if (first) {
				dst = (unsigned short*) ((char*) dst + *(int*) (s + 0x10) * 2);
			}
			line = q;
			q++;
			row++;
		}
		return 1;
	}
	while (row < (int) h) {
		d = dst;
		first = (row % (int) zoom) == 0;
		k = 0;
		if (*line > 0) {
			do {
				off += *q >> 1;
				d += off / zoom;
				off = off % zoom;
				if (first) {
					src = q + 2;
					r = 0;
					n = (q[1] + off) / zoom;
					if (n > 0) {
						do {
							if ((row / (int) zoom + (int) y) >= d2_ClipTop) {
								*d = *(unsigned short*) src;
							}
							src = (unsigned int*) ((char*) src + zoom * 2);
							d++;
							r++;
						} while (r < (q[1] + off) / zoom);
					}
					off = (q[1] + off) % zoom;
				}
				k++;
				q = (unsigned int*) ((char*) q + q[1] * 2 + 8);
			} while (k < *line);
		}
		if (first) {
			dst += *(int*) (s + 0x10);
		}
		line = q;
		q++;
		row++;
	}

	return 1;
}
#endif
