/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3sm_map_record.h"
/* clang-format on */

/* One cell of the super map, SIZE 0x1c. */
typedef struct SM_ENTRY {
	int material;
	unsigned char unbekannt_04[0x18];
} SM_ENTRY;

#define FLOOR ((D3_FLOOR_TL*) floor)
#define MAP ((D3SM_MAP_RECORD*) map)
#define HEIGHT(record, x, y) ((record)->f_28.up[(y) * count + (x)])
#define ENTRY(record, x, y) (((SM_ENTRY*) (record)->f_24.vp)[(y) * count + (x)])

static const float flt_1_0 = 1.0f;

/* ADDRESS: GOLDTL 0x0045a3a0 */
/* ADDRESS: GOLDDETL 0x0044f460 */
void d3sm_BuildFromTerrain(int* floor, int* map)
{
	unsigned int hits[15];
	unsigned int width;
	unsigned int count;
	unsigned int step;
	unsigned int half;
	unsigned int mask;
	unsigned int size;
	unsigned int n;
	unsigned int x;
	unsigned int y;
	unsigned int xx;
	unsigned int yy;
	unsigned int i;
	unsigned int sum;
	unsigned int best;
	unsigned int average;
	int material;
	float ratio;

	width = FLOOR->heightGridSide;
	count = MAP->f_20;
	ratio = flt_1_0 / MAP->f_14;
	step = count / width;
	if (step == 0) {
		D3SM_MAP_RECORD* target = MAP;

		/* Several floor cells per entry: mean height, most frequent material. */
		size = width / count;
		for (y = 0; y < count; y++) {
			for (x = 0; x < count; x++) {
				sum = 0;
				for (yy = y * size; yy < y * size + size; yy++) {
					for (xx = x * size; xx < x * size + size; xx++) {
						sum += (int) ((FLOOR->heightMap.up[yy * width + xx] * FLOOR->cellZAxisY.f32 +
									   FLOOR->floorOriginY.f32 - MAP->f_4) *
									  ratio);
					}
				}
				HEIGHT(target, x, y) = sum / (size * size);
				{
					int block_count = sizeof(hits);
					void* block_dst = hits;

#ifdef NOASM
					{
						char* fill_dst_ = (char*) (block_dst);
						int fill_len_ = (int) (block_count);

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
					mov edi, block_dst   ; edi = destination
					mov ebx, block_count ; ebx = byte count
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
				for (yy = y * size; yy < y * size + size; yy++) {
					for (xx = x * size; xx < x * size + size; xx++) {
						hits[d3sm_GetCellMaterial(xx, yy, floor)]++;
					}
				}
				best = 0;
				material = -1;
				for (i = 0; i < 15; i++) {
					if (hits[i] > best) {
						best = hits[i];
						material = i;
					}
				}
				if (material != -1) {
					ENTRY(target, x, y).material = material;
				}
				else {
					ENTRY(target, x, y).material = 0;
				}
			}
		}
		return;
	}

	/* One floor cell every step entries; the gaps are halved until filled. */
	for (y = 0; y < width; y++) {
		for (x = 0; x < width; x++) {
			HEIGHT(MAP, x * step, y * step) = (int) ((FLOOR->heightMap.up[y * width + x] * FLOOR->cellZAxisY.f32 +
													  FLOOR->floorOriginY.f32 - MAP->f_4) *
													 ratio);
			ENTRY(MAP, x * step, y * step).material = d3sm_GetCellMaterial(x, y, floor);
		}
	}
	for (; step > 1; step >>= 1) {
		half = step >> 1;
		n = count / step;
		mask = count - 1;
		for (y = 0; y < n; y++) {
			for (x = 0; x < n; x++) {
#define NEXT(i) (((i) + 1) * step & mask)
				average = (int) (HEIGHT(MAP, x * step, y * step) + HEIGHT(MAP, NEXT(x), y * step) +
								 HEIGHT(MAP, x * step, NEXT(y)) + HEIGHT(MAP, NEXT(x), NEXT(y))) /
						  4;
				HEIGHT(MAP, x * step + half, y * step) =
					(average + 2 * (HEIGHT(MAP, x * step, y * step) + HEIGHT(MAP, NEXT(x), y * step))) / 5;
				HEIGHT(MAP, x * step, y * step + half) =
					(average + 2 * (HEIGHT(MAP, x * step, y * step) + HEIGHT(MAP, x * step, NEXT(y)))) / 5;
				HEIGHT(MAP, x * step + half, y * step + half) = average;
				ENTRY(MAP, x * step + half, y * step).material = ENTRY(MAP, x * step, y * step).material;
				ENTRY(MAP, x * step, y * step + half).material = ENTRY(MAP, x * step, y * step).material;
				ENTRY(MAP, x * step + half, y * step + half).material = ENTRY(MAP, x * step, y * step).material;
#undef NEXT
			}
		}
	}
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
