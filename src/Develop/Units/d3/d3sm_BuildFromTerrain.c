/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* Supermap record written by d3sm_BuildFromTerrain; the offsets are native, the names inferred. */
typedef struct D3_SUPERMAP_TILE {
	int surface;
	unsigned char rest[0x18];
} D3_SUPERMAP_TILE;

typedef struct D3_SUPERMAP {
	int unknown0;
	float baseHeight;
	int unknown8[3];
	float heightScale;
	int unknown18[2];
	unsigned int size;
	D3_SUPERMAP_TILE* tiles;
	unsigned char* heights;
} D3_SUPERMAP;

/* ADDRESS: GOLDTL 0x0045a3a0 */
/* ADDRESS: GOLDDETL 0x0044f460 */
void d3sm_BuildFromTerrain(int* srcMap, int* dstMap)
{
	D3_SUPERMAP* dst = (D3_SUPERMAP*) dstMap;
	unsigned int dstW, srcW, scale, half, blocks, x, y, k;
	float invScaleY;
	unsigned int hist[15];
	unsigned int bestCnt, sum, sx, sy, s;
	int bestType;
	unsigned char hv;
	unsigned int st;
	unsigned int mid;

	dstW = dst->size;
	srcW = srcMap[0];
	invScaleY = 1.0f / dst->heightScale;
	scale = dstW / srcW;
	if (scale == 0) {
		s = srcW / dstW;
		if (dstW > 0) {
			for (y = 0; y < dstW; y++) {
				for (x = 0; x < dstW; x++) {
					sum = 0;
					for (sy = y * s; sy < (y + 1) * s; sy++) {
						for (sx = x * s; sx < (x + 1) * s; sx++) {
							hv = ((unsigned char*) srcMap[4])[sy * srcW + sx];
							sum += (unsigned int) (int) (((double) hv * (double) ((float*) srcMap)[0x21] +
														  (double) ((float*) srcMap)[0x15] - (double) dst->baseHeight) *
														 (double) invScaleY);
						}
					}
					dst->heights[y * dstW + x] = (sum / (s * s));
					{
						int n;
						char* dst;
						n = sizeof(hist);
						dst = (char*) hist;
#ifdef NOASM
						{
							char* fill_dst_ = (char*) dst;
							int fill_len_ = (int) n;

							while (fill_len_-- > 0) {
								*fill_dst_++ = 0;
							}
						}
#else
						/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
						 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
						 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
						 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
						 * (docs/handwritten-asm.md). */
						/* clang-format off */
						__asm {
							mov edi, dst         ; edi = destination
							mov ebx, n           ; ebx = byte count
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
					}
					for (sy = y * s; sy < (y + 1) * s; sy++) {
						for (sx = x * s; sx < (x + 1) * s; sx++) {
							st = d3sm_GetCellMaterial(sx, sy, (int*) srcMap);
							hist[st]++;
						}
					}
					bestCnt = 0;
					bestType = -1;
					for (k = 0; k < 15; k++) {
						if (hist[k] > bestCnt) {
							bestCnt = hist[k];
							bestType = k;
						}
					}
					if (bestType != -1) {
						dst->tiles[y * dstW + x].surface = bestType;
					}
					else {
						dst->tiles[y * dstW + x].surface = 0;
					}
				}
			}
		}
	}
	else {
		if (srcW > 0) {
			for (y = 0; y < srcW; y++) {
				for (x = 0; x < srcW; x++) {
					hv = ((unsigned char*) srcMap[4])[y * srcW + x];
					dst->heights[(y * scale) * dstW + x * scale] =
						(int) (((double) hv * (double) ((float*) srcMap)[0x21] + (double) ((float*) srcMap)[0x15] -
								(double) dst->baseHeight) *
							   (double) invScaleY);
					dst->tiles[(y * scale) * dstW + x * scale].surface = d3sm_GetCellMaterial(x, y, (int*) srcMap);
				}
			}
		}
	}
	while (scale > 1) {
		half = scale >> 1;
		blocks = dstW / scale;
		for (y = 0; y < blocks; y++) {
			for (x = 0; x < blocks; x++) {
				mid = (dst->heights[(y * scale) * dstW + x * scale] +
					   dst->heights[(y * scale) * dstW + ((x * scale + scale) & (dstW - 1))] +
					   dst->heights[((y * scale + scale) & (dstW - 1)) * dstW + x * scale] +
					   dst->heights[((y * scale + scale) & (dstW - 1)) * dstW + ((x * scale + scale) & (dstW - 1))]) /
					  4;
				dst->heights[(y * scale) * dstW + x * scale + half] =
					(mid + (dst->heights[(y * scale) * dstW + x * scale] +
							dst->heights[(y * scale) * dstW + ((x * scale + scale) & (dstW - 1))]) *
							   2) /
					5;
				dst->heights[(y * scale + half) * dstW + x * scale] =
					(mid + (dst->heights[(y * scale) * dstW + x * scale] +
							dst->heights[((y * scale + scale) & (dstW - 1)) * dstW + x * scale]) *
							   2) /
					5;
				dst->heights[(y * scale + half) * dstW + x * scale + half] = mid;
				dst->tiles[(y * scale) * dstW + x * scale + half].surface =
					dst->tiles[(y * scale) * dstW + x * scale].surface;
				dst->tiles[(y * scale + half) * dstW + x * scale].surface =
					dst->tiles[(y * scale) * dstW + x * scale].surface;
				dst->tiles[(y * scale + half) * dstW + x * scale + half].surface =
					dst->tiles[(y * scale) * dstW + x * scale].surface;
			}
		}
		scale = half;
	}
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
