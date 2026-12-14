#include <string.h>

void d3_ScaleSurface8(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface32(unsigned int* destination, unsigned int* source);
void d3_ScatterSurface8(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source);

/* ADDRESS: GOLD 0x00420140 */
void d3_ScaleSurface(void* destination, void* source)
{
	unsigned int* dst;
	unsigned int* src;
	unsigned int bpp;
	unsigned int pal;
	unsigned int dst_dim;
	unsigned int src_dim;
	unsigned int row_bytes;
	unsigned int y;
	char* src_ptr;
	char* dst_ptr;

	src = (unsigned int*) source;
	dst = (unsigned int*) destination;
	bpp = src[0x15];
	if (bpp != dst[0x15]) {
		return;
	}
	pal = src[0x13] & 0x20;
	if (pal == 0 && bpp != 16 && bpp != 24 && bpp != 32) {
		return;
	}
	dst_dim = dst[3];
	src_dim = src[3];
	if (dst_dim < src_dim) {
		if (pal != 0) {
			d3_ScaleSurface8(dst, src);
			return;
		}
		if (bpp == 16) {
			d3_DownsampleSurface16(dst, src);
			return;
		}
		if (bpp == 24) {
			d3_DownsampleSurface24(dst, src);
			return;
		}
		if (bpp == 32) {
			d3_DownsampleSurface32(dst, src);
			return;
		}
		return;
	}
	if (dst_dim == src_dim) {
		if (pal != 0) {
			row_bytes = src_dim;
		}
		else if (bpp == 16) {
			row_bytes = src_dim + src_dim;
		}
		else if (bpp == 24) {
			row_bytes = src_dim + src_dim + src_dim;
		}
		else if (bpp == 32) {
			row_bytes = src_dim * 4;
		}
		y = 0;
		if (y < dst[3]) {
			do {
				src_ptr = (char*) src[9] + src[4] * y;
				dst_ptr = (char*) dst[9] + dst[4] * y;
				memcpy(dst_ptr, src_ptr, row_bytes);
				y++;
			} while (y < dst[3]);
			if ((unsigned int) &dst_ptr == 4294967295U) {
				*dst_ptr = *src_ptr;
			}
		}
		return;
	}
	if (pal != 0) {
		d3_ScatterSurface8(dst, src);
		return;
	}
	if (bpp == 16) {
		d3_UpsampleSurface16(dst, src);
		return;
	}
	if (bpp == 24) {
		d3_UpsampleSurface24(dst, src);
		return;
	}
	if (bpp == 32) {
		d3_UpsampleSurface32(dst, src);
	}
}

/* Inferred: expand indexed RGB palette entries to a masked 16-bit surface. */
/* ADDRESS: GOLD 0x004202d0 */
void d3_ExpandIndexedSurface16(unsigned int *destination,
    unsigned int *source, unsigned char *palette)
{
    unsigned int mask;
    unsigned int row;
    unsigned int rs;
    unsigned int bs;
    unsigned int gs;
    unsigned int rb;
    unsigned int gb;
    unsigned int bb;
    unsigned int column;
    unsigned char *input;
    unsigned short *output;

    mask = destination[0x16];
    rs = 0;
    while (!(mask & 1)) {
        mask >>= 1;
        rs++;
    }
    rb = 0;
    while (mask) {
        mask >>= 1;
        rb++;
    }
    mask = destination[0x17];
    gs = 0;
    while (!(mask & 1)) {
        mask >>= 1;
        gs++;
    }
    gb = 0;
    while (mask) {
        mask >>= 1;
        gb++;
    }
    mask = destination[0x18];
    bs = 0;
    while (!(mask & 1)) {
        mask >>= 1;
        bs++;
    }
    bb = 0;
    while (mask) {
        mask >>= 1;
        bb++;
    }

    for (row = 0; row < source[2]; row++) {
        input = (unsigned char *) (source[9] + source[4] * row);
        output = (unsigned short *) (destination[9] + destination[4] * row);
        for (column = 0; column < source[3]; column++) {
            output[column] = (unsigned short)
                ((((unsigned int) palette[input[column] * 4 + 2] >> (unsigned char) (8 - (unsigned char) bb)) << bs) |
                 (((unsigned int) palette[input[column] * 4 + 1] >> (unsigned char) (8 - (unsigned char) gb)) << gs) |
                 (((unsigned int) palette[input[column] * 4 + 0] >> (unsigned char) (8 - (unsigned char) rb)) << rs));
        }
    }
}

/* Inferred: convert packed RGB24 pixels to a masked 16-bit surface. */
/* ADDRESS: GOLD 0x00420450 */
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rs, gs, bs;
	unsigned int rb, gb, bb;
	unsigned int row;
	unsigned int column;
	unsigned char* input;
	unsigned short* output;
	unsigned char* color;
	unsigned char shift_r, shift_g, shift_b;

	rs = 0;
	mask = destination[0x16];
	while (!(mask & 1)) {
		mask >>= 1;
		rs++;
	}
	rb = 0;
	while (mask) {
		mask >>= 1;
		rb++;
	}
	gs = 0;
	mask = destination[0x17];
	while (!(mask & 1)) {
		mask >>= 1;
		gs++;
	}
	gb = 0;
	while (mask) {
		mask >>= 1;
		gb++;
	}
	bs = 0;
	mask = destination[0x18];
	while (!(mask & 1)) {
		mask >>= 1;
		bs++;
	}
	bb = 0;
	while (mask) {
		mask >>= 1;
		bb++;
	}

	for (row = 0; row < source[2]; row++) {
		input = (unsigned char*) (source[9] + source[4] * row);
		output = (unsigned short*) (destination[9] + destination[4] * row);
		for (column = 0; column < source[3]; column++) {
			color = input + 3 * column;
			shift_r = (unsigned char) (8 - rb);
			shift_g = (unsigned char) (8 - gb);
			shift_b = (unsigned char) (8 - bb);
			output[column] = (unsigned short) (((unsigned int) color[1] >> shift_g << gs) |
											   ((unsigned int) color[2] >> shift_b << bs) |
											   ((unsigned int) color[0] >> shift_r << rs));
		}
	}
}
