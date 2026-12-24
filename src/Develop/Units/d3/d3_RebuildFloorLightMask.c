#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

extern float d3_UnitAxisVectors[3];

void d3_TransformDirection(char* node, float* input, float* output);
char d3_CollectFloorLightCallback(char* node, void* context);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);

/* The handler stores the first light it finds. */
typedef struct {
	D3_FLOOR_GOLD* floor;
	char* light;
} LIGHT_SEARCH;

/* Sets size bytes at dst to 0. */
__inline static void fill0(void* dst, int count)
{
#ifdef NOASM
	{
		char* fill_dst_ = dst;
		int fill_len_ = count;

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: bytewise up to a 4-byte boundary, then dwords, then the tail.
	 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
	 * used. Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst         ; edi = destination
		mov ebx, count       ; ebx = byte count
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

/* Stores a float as an integer, rounded by the current FPU mode (to nearest). The same three instructions as
 * d3_FloatToInt, with the arguments in the other order: native takes the address of the result before it computes a
 * value that needs a call. Clobbers edx. */
__inline static void round_to_int(float value, int* out)
{
#ifdef NOASM
	double base = floor(value);
	double fraction = value - base;

	*out = (int) base;
	if (fraction > 0.5 || (fraction == 0.5 && (*out & 1))) {
		++*out;
	}
#else
	/* clang-format off */
	__asm {
		fld value               ; st0 = value
		mov edx, out            ; edx = destination
		fistp dword ptr [edx]   ; store rounded, pop
	}
	/* clang-format on */
#endif
}

/* Rebuilds the light mask from the slopes of the height map, then the triangle direction of every cell at three
 * levels of detail. */
/* ADDRESS: GOLD 0x00441860 */
/* ADDRESS: GOLDDE 0x00441860 */
void d3_UpdateFloorLighting(D3_FLOOR_GOLD* self)
{
	LIGHT_SEARCH search;
	/* The rounded light value, later the level of detail. Inferred: native keeps both in one stack slot. */
	unsigned int value;
	/* Side of the height grid, then of each level. Inferred: native keeps both in one stack slot. */
	int size;

	if ((self->renderFlags.c & 2) != 0 || self->lightMask.vp == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) self);
	size = self->heightGridSide.s32;
	fill0(self->lightMask.vp, size * size);
	search.floor = self;
	search.light = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0xe, d3_CollectFloorLightCallback, &search);
	if (search.light != 0) {
		unsigned char *heights, *mask;
		float normal[4];
		float direction[4];
		float strength, slope_x_scale, slope_y_scale, up, dx, dy, scale, dot;
		int x, y, wrap;

		strength = *(float*) (search.light + 0x94) * 0.5f;
		self->lightRed = *(float*) (search.light + 0x5c) * 0.003921569f;
		self->lightGreen = *(float*) (search.light + 0x60) * 0.003921569f;
		self->lightBlue = *(float*) (search.light + 0x64) * 0.003921569f;
		d3_TransformDirection(search.light, d3_UnitAxisVectors, direction);
		wrap = size - 1;
		heights = self->heightMap.up;
		slope_x_scale = self->negativeCellStep;
		slope_x_scale *= self->heightUnitScale.f32;
		slope_x_scale += slope_x_scale;
		mask = self->lightMask.up;
		up = self->negativeCellStep;
		up *= self->horizontalCellSize.f32;
		up *= -4.0f;
		slope_y_scale = self->heightUnitScale.f32;
		slope_y_scale *= self->horizontalCellSize.f32;
		slope_y_scale += slope_y_scale;
		for (y = 0; y < size; y++) {
			for (x = 0; x < size; x++) {
				dx = (heights[y * size + ((x + 1) & wrap)] - heights[y * size + ((x - 1) & wrap)]) * slope_x_scale;
				dy = (heights[((y + 1) & wrap) * size + x] - heights[((y - 1) & wrap) * size + x]) * slope_y_scale;
				scale = 1.0f / (float) sqrt(dx * dx + dy * dy + up * up);
				normal[0] = dx * scale;
				normal[1] = up * scale;
				normal[2] = dy * scale;
				dot = direction[0] * normal[0] + direction[1] * normal[1] + direction[2] * normal[2];
				if (dot < 0.0f) {
					round_to_int(strength * d3_FloorLightFalloffTable[(int) (dot * -1023.0)], (int*) &value);
					mask[y * size + x] |= value > 0x7f ? 0x7f : value;
				}
			}
		}
	}
	else {
		self->lightRed = 255.0f;
		self->lightGreen = 255.0f;
		self->lightBlue = 255.0f;
	}
	{
		int steps[3];
		int x, y, step;
		unsigned char *output, *cell;

		value = 0;
		steps[0] = 1;
		steps[1] = 2;
		steps[2] = 4;
		for (; value < 3; value++) {
			step = steps[value];
			size = self->heightGridSide.s32 / step;
			output = ((unsigned char**) &self->fullResolutionSubdivision)[value];
			for (y = 0; y < size - 1; y++) {
				for (x = 0, cell = output + y * size; x < size - 1; x++, cell++) {
					int corner = (self->heightGridSide.s32 * y + x) * step;
					unsigned char c0 = self->lightMask.up[corner] >> 7;
					unsigned char c1 = self->lightMask.up[corner + step] >> 7;
					unsigned char c2 = self->lightMask.up[corner + self->heightGridSide.s32 * step] >> 7;
					unsigned char c3 = self->lightMask.up[corner + (self->heightGridSide.s32 + 1) * step] >> 7;

					/* The diagonal cuts off a corner that differs from the other three. */
					/* NOLINTBEGIN(bugprone-branch-clone): native keeps these branches apart. */
					if ((!c0 && c1 && c2 && c3) || (c0 && !c1 && !c2 && !c3)) {
						*cell |= 0x80;
					}
					else if ((c0 && !c1 && c2 && c3) || (!c0 && c1 && !c2 && !c3)) {
						*cell &= 0x7f;
					}
					else if ((c0 && c1 && !c2 && c3) || (!c0 && !c1 && c2 && !c3)) {
						*cell &= 0x7f;
					}
					else if ((c0 && c1 && c2 && !c3) || (!c0 && !c1 && !c2 && c3)) {
						*cell |= 0x80;
					}
					else if (c0 && !c1 && !c2 && c3) {
						*cell &= 0x7f;
					}
					else if (!c0 && c1 && c2 && !c3) {
						*cell |= 0x80;
					}
					/* NOLINTEND(bugprone-branch-clone) */
				}
			}
		}
	}
}
