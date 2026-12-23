#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>
#include <string.h>

/* Compiler float/double pools and lighting constants. */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_neg_4_0;
extern float d3_UnitAxisVectors[3];
#include "Develop/client_types.h"
extern VECTOR3 d3_SceneLightingVec;
extern float g_6b86c8;
extern float g_6b86cc;
extern float d3_FloorLightFalloffTable[0x400];

void d3_TransformDirection(char* node, float* in, float* out);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, void*), void* ctx);
char d3_CollectFloorLightCallback(char* node, void* ctx);

typedef void(__stdcall* LightLock)(char*, int, char**);
typedef void(__stdcall* LightUnlock)(char*);

/* Iterator context: the handle lives at ctx+0, the first hit at ctx+4. */
typedef struct LightIter {
	char* obj;
	void* item;
} LightIter;

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0043ef20 */
/* ADDRESS: GOLDDETL 0x00437af0 */
void d3_UpdateFloorLighting(char* floor_data)
{
	char* lum;
	char* bmp;
	char* prevRow;
	char* curRow;
	char* planep;
	unsigned char b0;
	int w;
	int rowOff;
	int i;
	int j;
	int k;
	int y;
	int x;
	int c1;
	int c2;
	int d1;
	int d2;
	int idx;
	unsigned int texel;
	unsigned int t;
	int val;
	float u[4];
	float n[4];
	float f27;
	float grad;
	float ka;
	float kb;
	float kaa;
	float s1;
	float s2;
	float nrm;
	float tot;
	float shade;
	LightIter it;
	char* fillDst;
	char* self = floor_data; /* native stores the fill count over the floor_data argument slot */

	if ((((D3_FLOOR_TL*) self)->renderFlags & 2) == 0 && ((D3_FLOOR_TL*) self)->lightMask != 0) {
		d3_InvalidateFloorChunks(self);
		w = *(int*) self;
		floor_data = (char*) (w * w);
		fillDst = (char*) ((D3_FLOOR_TL*) self)->lightMask;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fillDst);
			int fill_len_ = (int) (floor_data);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fillDst        ; edi = destination
			mov ebx, floor_data     ; ebx = byte count
			xor eax, eax            ; fill value 0
			lea ecx, [edi+edi*2]    ; ecx = 3 * destination
			and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx            ; bytes left after the head
			jle short LightFillTail ; too short for the aligned path: do it all bytewise
			rep stosb               ; fill one byte at a time
			mov ecx, ebx            ; ecx = bytes after the head
			and ebx, 3              ; ebx = tail bytes
			shr ecx, 2              ; ecx = whole dwords
			rep stosd               ; fill four bytes at a time
		LightFillTail:
			add ecx, ebx            ; ecx = remaining bytes
			rep stosb               ; fill one byte at a time
		}
		/* clang-format on */
#endif
		it.obj = self;
		it.item = 0;
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0xe, d3_CollectFloorLightCallback, &it);
		if (it.item != 0) {
			char* e;

			e = it.item;
			f27 = *(float*) (e + 0x94) * 0.5f;
			*(float*) (self + 0x90) = *(float*) (e + 0x5c) * 0.003921569f;
			*(float*) (self + 0x94) = *(float*) (e + 0x60) * 0.003921569f;
			*(float*) (self + 0x98) = *(float*) (e + 0x64) * 0.003921569f;
			d3_TransformDirection(e, d3_UnitAxisVectors, u);
			grad = *(float*) (self + 0x78) * *(float*) (self + 0x84);
			grad += grad;
			lum = *(char**) (self + 0x10);
			bmp = (char*) ((D3_FLOOR_TL*) self)->lightMask;
			ka = *(float*) (self + 0x78) * *(float*) (self + 0x60) * flt_neg_4_0;
			kb = *(float*) (self + 0x84) * *(float*) (self + 0x60);
			kb += kb;
			if (w > 0) {
				kaa = ka * ka;
				rowOff = 0;
				for (y = 0; y < w; y++) {
					curRow = (char*) (((y + 1) & (w - 1)) * w) + (int) lum;
					prevRow = (char*) (((y - 1) & (w - 1)) * w) + (int) lum;
					for (x = 0; x < w; x++) {
						c1 = (unsigned char) lum[rowOff + ((x - 1) & (w - 1))];
						c2 = (unsigned char) lum[rowOff + ((x + 1) & (w - 1))];
						d1 = c2 - c1;
						d2 = (int) (unsigned char) curRow[x] - (int) (unsigned char) prevRow[x];
						s1 = (float) d1 * grad;
						s2 = (float) d2 * kb;
						nrm = 1.0f / (float) sqrt(s2 * s2 + s1 * s1 + kaa);
						n[0] = s1 * nrm;
						n[1] = ka * nrm;
						n[2] = s2 * nrm;
						tot = u[2] * n[2] + u[1] * n[1] + u[0] * n[0];
						if (tot < flt_0_0) {
							idx = (int) (tot * -1023.0);
							d3_FloatToInt(&val, f27 * d3_FloorLightFalloffTable[idx]);
							if ((unsigned int) val > 0x7f) {
								val = 0x7f;
							}
							bmp[rowOff + x] = bmp[rowOff + x] | (unsigned char) val;
						}
					}
					rowOff += w;
				}
			}
		}
		else {
			*(int*) (self + 0x90) = 0x437f0000;
			*(int*) (self + 0x94) = 0x437f0000;
			*(int*) (self + 0x98) = 0x437f0000;
		}
		curRow = self + 0xc0;
		planep = curRow;
		i = 8;
		do {
			k = 8;
			do {
				j = 8;
				do {
					if (*(unsigned int*) curRow > 0) {
						(**(LightLock***) (curRow - 0xc))[0xe](*(char**) (curRow - 0xc), 0x2000, &floor_data);
						t = 0;
						if (*(unsigned int*) curRow > 0) {
							do {
								int red;
								int grn;
								int blu;

								texel = *(unsigned int*) (*(int*) (curRow - 0x1c) + (int) t * 4) & 0xffffff;
								*(float*) floor_data =
									(float) (texel % *(unsigned int*) self) * *(float*) (self + 0x60);
								*(float*) (floor_data + 4) =
									(float) (unsigned char) (*(char**) (self + 0x10))[texel] * *(float*) (self + 0x84);
								*(float*) (floor_data + 8) =
									(float) (texel / *(unsigned int*) self) * *(float*) (self + 0x78);
								b0 = ((char*) ((D3_FLOOR_TL*) self)->lightMask)[texel];
								shade = (b0 & 0x7f);
								shade += shade;
								if (b0 & 0x80) {
									d3_FloatToInt(
										&red,
										d3_SceneLightingVec.x +
											(shade * *(float*) (self + 0x90) + d3_SceneAmbientColor.x)
									);
									if ((unsigned int) red > 0xff) {
										red = 0xff;
									}
									d3_FloatToInt(
										&grn,
										d3_SceneLightingVec.y +
											(shade * *(float*) (self + 0x94) + d3_SceneAmbientColor.y)
									);
									if ((unsigned int) grn > 0xff) {
										grn = 0xff;
									}
									d3_FloatToInt(
										&blu,
										d3_SceneLightingVec.z +
											(shade * *(float*) (self + 0x98) + d3_SceneAmbientColor.z)
									);
									if ((unsigned int) blu > 0xff) {
										blu = 0xff;
									}
								}
								else {
									d3_FloatToInt(&red, shade * *(float*) (self + 0x90) + d3_SceneAmbientColor.x);
									if ((unsigned int) red > 0xff) {
										red = 0xff;
									}
									red = red & 0xff;
									d3_FloatToInt(&grn, shade * *(float*) (self + 0x94) + d3_SceneAmbientColor.y);
									if ((unsigned int) grn > 0xff) {
										grn = 0xff;
									}
									grn = grn & 0xff;
									d3_FloatToInt(&blu, shade * *(float*) (self + 0x98) + d3_SceneAmbientColor.z);
									if ((unsigned int) blu > 0xff) {
										blu = 0xff;
									}
									blu = blu & 0xff;
								}
								*(unsigned int*) (floor_data + 0xc) =
									(*(unsigned int*) (*(int*) (curRow - 0x1c) + (int) t * 4) & 0xff000000) +
									(unsigned int) blu + (unsigned int) (red * 0x100 + grn) * 0x100;
								*(int*) (floor_data + 0x10) = *(int*) (*(int*) (self + 0x20) + (int) texel * 8);
								*(int*) (floor_data + 0x14) = *(int*) (*(int*) (self + 0x20) + (int) texel * 8 + 4);
								floor_data += 0x18;
								t++;
							} while (t < *(unsigned int*) curRow);
						}
						(**(LightUnlock***) (curRow - 0xc))[0xf](*(char**) (curRow - 0xc));
					}
					if (*(unsigned int*) (curRow + 4) > 0) {
						(**(LightLock***) (curRow - 8))[0xe](*(char**) (curRow - 8), 0x2000, &floor_data);
						t = 0;
						if (*(unsigned int*) (curRow + 4) > 0) {
							do {
								int red;
								int grn;
								int blu;

								texel = *(unsigned int*) (*(int*) (curRow - 0x18) + (int) t * 4) & 0xffffff;
								*(float*) floor_data =
									(float) (texel % *(unsigned int*) self) * *(float*) (self + 0x60);
								*(float*) (floor_data + 4) =
									(float) (unsigned char) (*(char**) (self + 0x10))[texel] * *(float*) (self + 0x84);
								*(float*) (floor_data + 8) =
									(float) (texel / *(unsigned int*) self) * *(float*) (self + 0x78);
								b0 = ((char*) ((D3_FLOOR_TL*) self)->lightMask)[texel];
								shade = (b0 & 0x7f);
								shade += shade;
								if (b0 & 0x80) {
									d3_FloatToInt(
										&red,
										d3_SceneLightingVec.x +
											(shade * *(float*) (self + 0x90) + d3_SceneAmbientColor.x)
									);
									if ((unsigned int) red > 0xff) {
										red = 0xff;
									}
									d3_FloatToInt(
										&grn,
										d3_SceneLightingVec.y +
											(shade * *(float*) (self + 0x94) + d3_SceneAmbientColor.y)
									);
									if ((unsigned int) grn > 0xff) {
										grn = 0xff;
									}
									d3_FloatToInt(
										&blu,
										d3_SceneLightingVec.z +
											(shade * *(float*) (self + 0x98) + d3_SceneAmbientColor.z)
									);
									if ((unsigned int) blu > 0xff) {
										blu = 0xff;
									}
								}
								else {
									d3_FloatToInt(&red, shade * *(float*) (self + 0x90) + d3_SceneAmbientColor.x);
									if ((unsigned int) red > 0xff) {
										red = 0xff;
									}
									red = red & 0xff;
									d3_FloatToInt(&grn, shade * *(float*) (self + 0x94) + d3_SceneAmbientColor.y);
									if ((unsigned int) grn > 0xff) {
										grn = 0xff;
									}
									grn = grn & 0xff;
									d3_FloatToInt(&blu, shade * *(float*) (self + 0x98) + d3_SceneAmbientColor.z);
									if ((unsigned int) blu > 0xff) {
										blu = 0xff;
									}
									blu = blu & 0xff;
								}
								*(unsigned int*) (floor_data + 0xc) =
									(*(unsigned int*) (*(int*) (curRow - 0x18) + (int) t * 4) & 0xff000000) +
									(unsigned int) blu + (unsigned int) (red * 0x100 + grn) * 0x100;
								*(int*) (floor_data + 0x10) = *(int*) (*(int*) (self + 0x20) + (int) texel * 8);
								*(int*) (floor_data + 0x14) = *(int*) (*(int*) (self + 0x20) + (int) texel * 8 + 4);
								floor_data += 0x18;
								t++;
							} while (t < *(unsigned int*) (curRow + 4));
						}
						(**(LightUnlock***) (curRow - 8))[0xf](*(char**) (curRow - 8));
					}
					curRow += 0x34;
					j--;
				} while (j);
				planep += 0x1f4;
				curRow = planep;
				k--;
			} while (k);
			curRow = planep;
			i--;
		} while (i);
	}
}
