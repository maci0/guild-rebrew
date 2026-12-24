/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "d3_fixed_math.h"
extern int d3_RasterGridRadius;
extern int d3_RasterLeftStepZ;
extern int d3_RasterRowWidth;
/* clang-format on */

extern int d3_RasterLeftX;
extern int d3_RasterLeftZ;
#define GRID (*(char**) &d3_RasterHeightGrid)
#define HEIGHTS (*(unsigned char**) &d3_RasterRowOffset)
#define RECORD_SIZE 0x1c

/* Writes the integer part of the 16.16 height z, stepped by step, to width bytes. */
__inline static void d3_FillHeightSpan(int z, int width, unsigned char* heights, int step)
{
#ifdef NOASM
	unsigned int height = ((unsigned int) z >> 16) | ((unsigned int) z << 16);
	unsigned int delta = ((unsigned int) step >> 16) | ((unsigned int) step << 16);
	unsigned int carry = 0;
	unsigned int sum;

	do {
		*heights++ = (unsigned char) height;
		sum = height + delta + carry;
		carry = carry ? sum <= height : sum < height;
		height = sum;
	} while (--width != 0);
#else
	/* clang-format off */
	__asm {
		mov eax, z              ; eax = height
		mov edx, width          ; edx = count
		mov ebx, heights        ; ebx = destination
		mov ecx, step           ; ecx = step
		ror eax, 16             ; fraction in the high word
		ror ecx, 16
		clc                     ; no carry yet
	next:
		mov byte ptr [ebx], al  ; integer part
		adc eax, ecx            ; the carry of the fraction enters the integer part
		inc ebx
		dec edx                 ; inc and dec keep the carry
		jnz next
	}
	/* clang-format on */
#endif
}

/* Inferred name. */
/* ADDRESS: GOLD 0x00459fa0 */
/* ADDRESS: GOLDDE 0x00459fb0 */
void d3_RasterizeHeightRows(int rows, int stride, unsigned char flags, char capTop, int startY)
{
	char capped;
	char mark;
	int capValue;
	int value;
	int row;
	int lastX;
	int lastWidth;
	char* lastGrid;
	int left;
	int x;
	int k;
	int span;
	int inset;

	value = 0;
	capValue = 0;
	capped = 0;
	mark = (flags & 5) != 0;
	if (mark && !(flags & 1)) {
		value = capValue = 11;
	}
	lastX = -1;
	for (row = 0; row < rows; row++) {
		left = (d3_RasterLeftX + 0xffff) >> 16;
		d3_RasterRowWidth = ((d3_RasterRightX + 0xffff) >> 16) - left;
		if (d3_RasterRowWidth > 0) {
			lastX = left;
			lastWidth = d3_RasterRowWidth;
			lastGrid = GRID;
			if (flags & 2) {
				d3_FillHeightSpan(
					d3_RasterLeftZ + imul16((left << 16) - d3_RasterLeftX, d3_RasterSpanZStep),
					d3_RasterRowWidth,
					HEIGHTS + left,
					d3_RasterSpanZStep
				);
			}
			if (mark) {
				if (d3_RasterGridRadius > 0) {
					x = left - d3_RasterGridRadius;
					x = x <= 0 ? 0 : x;
					span = d3_RasterRowWidth + d3_RasterGridRadius * 2;
					span = span < stride - left ? span : stride - left;
					d3_FillVertexRecordValues(capValue, span, (int*) (GRID + x * RECORD_SIZE));
					if (capTop && !capped) {
						for (k = d3_RasterGridRadius; k > 0; k--) {
							if (row - k + startY > 0) {
								inset = d3_RasterGridRadius - k;
								x = left - inset;
								x = x <= 0 ? 0 : x;
								span = d3_RasterRowWidth + inset * 2;
								span = span < stride - left ? span : stride - left;
								d3_FillVertexRecordValues(
									capValue,
									span,
									(int*) (GRID + (x - k * stride) * RECORD_SIZE)
								);
							}
						}
						capped = 1;
					}
				}
				d3_FillVertexRecordValues(value, d3_RasterRowWidth, (int*) (GRID + left * RECORD_SIZE));
			}
		}
		d3_RasterLeftX += d3_RasterLeftXStep;
		d3_RasterRightX += d3_RasterRightXStep;
		d3_RasterLeftZ += d3_RasterLeftStepZ;
		HEIGHTS += stride;
		GRID += stride * RECORD_SIZE;
	}
	if (lastX >= 0 && mark) {
		for (k = d3_RasterGridRadius; k > 0; k--) {
			if (k + rows + startY <= stride) {
				inset = d3_RasterGridRadius - k;
				x = lastX - inset;
				x = x <= 0 ? 0 : x;
				span = lastWidth + inset * 2;
				d3_FillVertexRecordValues(
					capValue,
					span < stride - lastX ? span : stride - lastX,
					(int*) (lastGrid + (x + k * stride) * RECORD_SIZE)
				);
			}
		}
	}
}
