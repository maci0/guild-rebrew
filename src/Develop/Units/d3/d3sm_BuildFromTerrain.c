/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0045a3a0 */
/* ADDRESS: GOLDDETL 0x0044f460 */
void d3sm_BuildFromTerrain(int* text, int* fmt)
{
	int* text_local = text;
	unsigned int width;
	unsigned int count;
	unsigned int lines;
	unsigned int q;
	unsigned int div;
	unsigned int rows;
	unsigned int r;
	unsigned int x;
	unsigned int y;
	unsigned int x0;
	unsigned int y0;
	unsigned int xx;
	unsigned int yy;
	unsigned int endx;
	unsigned int endy;
	unsigned int outrow;
	unsigned int srcrow;
	unsigned int recordrow;
	unsigned int cellofs;
	unsigned int sum;
	unsigned int best;
	unsigned int widths[15];
	unsigned int* fill;
	int cells;
	int besti;
	int i;
	float ratio;
	unsigned int level;
	unsigned int half;
	unsigned int n;
	unsigned int row_a;
	unsigned int row_b;
	unsigned int right;
	unsigned int src;
	unsigned int dst;
	unsigned int a;
	unsigned int c;
	unsigned int d;
	int avg;

	width = text_local[0];
	count = fmt[8];
	ratio = flt_1_0 / *(float*) (fmt + 5);
	lines = count / width;
	if (lines == 0) {
		recordrow = 0;
		outrow = 0;
		cells = 0x3c;
		q = width / count;
		div = q * q;
		fill = widths;
		y0 = 0;
		for (rows = 0; rows < count; rows++) {
			endy = y0 + q;
			x0 = 0;
			cellofs = recordrow;
			for (r = 0; r < count; r++) {
				endx = x0 + q;
				sum = 0;
				for (yy = y0; yy < endy; yy++) {
					for (xx = x0; xx < endx; xx++) {
						sum += (int) (((float) ((unsigned char*) text_local[4])[yy * width + xx] *
										   *(float*) ((char*) text_local + 0x84) +
									   *(float*) ((char*) text_local + 0x54) - *(float*) (fmt + 1)) *
									  ratio);
					}
				}
				((unsigned char*) fmt[10])[outrow + r] = (sum / div);
				/* Reviewed native histogram fill at 0x45a4de-0x45a4fe. */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fill);
					int fill_len_ = (int) (cells);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, fill        ; edi = destination
					mov ebx, cells       ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
				for (yy = y0; yy < endy; yy++) {
					for (xx = x0; xx < endx; xx++) {
						widths[d3sm_GetCellMaterial(xx, yy, text_local)]++;
					}
				}
				best = 0;
				besti = -1;
				for (i = 0; i < 15; i++) {
					if (widths[i] > best) {
						best = widths[i];
						besti = i;
					}
				}
				*(int*) ((char*) fmt[9] + cellofs) = besti == -1 ? 0 : besti;
				x0 += q;
				cellofs += 0x1c;
			}
			y0 = endy;
			outrow += count;
			recordrow += count * 0x1c;
		}
		return;
	}
	srcrow = 0;
	outrow = 0;
	for (y = 0; y < width; y++) {
		for (x = 0; x < width; x++) {
			dst = outrow + x * lines;
			((unsigned char*) fmt[10])[dst] =
				(int) (((float) ((unsigned char*) text_local[4])[srcrow + x] * *(float*) ((char*) text_local + 0x84) +
						*(float*) ((char*) text_local + 0x54) - *(float*) (fmt + 1)) *
					   ratio);
			*(int*) ((char*) fmt[9] + dst * 0x1c) = d3sm_GetCellMaterial(x, y, text_local);
		}
		srcrow += width;
		outrow += lines * count;
	}
	for (level = lines; level > 1; level = half) {
		half = level >> 1;
		n = count / level;
		for (y = 0; y < n; y++) {
			y0 = y * level;
			row_a = y0 * count;
			row_b = ((y0 + level) & (count - 1)) * count;
			for (x = 0; x < n; x++) {
				x0 = x * level;
				right = (x0 + level) & (count - 1);
				src = row_a + x0;
				d = ((unsigned char*) fmt[10])[row_b + right];
				sum = ((unsigned char*) fmt[10])[row_a + right];
				c = ((unsigned char*) fmt[10])[row_b + x0];
				a = ((unsigned char*) fmt[10])[src];
				avg = (int) (a + sum + c + d) / 4;
				((unsigned char*) fmt[10])[src + half] = ((avg + 2U * (a + sum)) / 5U);
				dst = (y0 + half) * count + x0;
				((unsigned char*) fmt[10])[dst] =
					((avg + 2U * ((unsigned int) ((unsigned char*) fmt[10])[row_b + x0] +
								  (unsigned int) ((unsigned char*) fmt[10])[src])) /
					 5U);
				((unsigned char*) fmt[10])[dst + half] = avg;
				*(int*) ((char*) fmt[9] + (src + half) * 0x1c) = *(int*) ((char*) fmt[9] + src * 0x1c);
				*(int*) ((char*) fmt[9] + (dst + half) * 0x1c) = *(int*) ((char*) fmt[9] + src * 0x1c);
				*(int*) ((char*) fmt[9] + dst * 0x1c) = *(int*) ((char*) fmt[9] + src * 0x1c);
			}
		}
	}
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
