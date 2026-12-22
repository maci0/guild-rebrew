#include "Develop/Units/d3/d3_floor_gold.h"

#include <string.h>

extern int* d3_CachedTerrainMap;
extern int d3_TerrainLayerSurfaceTypes[8];
extern char d3_TerrainSurfaceNames[15][9];

/* GOLD twin of GOLDTL d3sm_GetCellMaterial: the name strings sit at img + 0x1a64
 * instead of 0x7e24. */

/* ADDRESS: GOLDDE 0x0045db40 */
int d3_GetTerrainSurfaceType(int x, int y, int* img)
{
	int off;
	int k;
	int i;

	off = (img[0] - 1 & y) * img[0] + (img[0] - 1 & x);
	if ((((unsigned char*) img[5])[off] & 0x80) != 0) {
		return 0;
	}
	if (d3_CachedTerrainMap != img) {
		for (k = 0; k < 8; k++) {
			d3_TerrainLayerSurfaceTypes[k] = 1;
			if (((D3_FLOOR_GOLD*) img)->textureNames[k * 0x40] != 0) {
				for (i = 0; i < 15; i++) {
					if (strstr(_strupr(((D3_FLOOR_GOLD*) img)->textureNames + k * 0x40), d3_TerrainSurfaceNames[i]) !=
						0) {
						d3_TerrainLayerSurfaceTypes[k] = i;
						break;
					}
				}
			}
		}
		d3_CachedTerrainMap = img;
	}
	return d3_TerrainLayerSurfaceTypes[((unsigned char*) img[5])[off]];
}

/* ADDRESS: GOLDDE 0x0045dc00 */
void d3_ResampleTerrainSupermap(unsigned int* srcMap, int* dstMap)
{
	unsigned int* srcMap_local = srcMap;
	int* dstMap_local = dstMap;
	unsigned int dstW, srcW, scale, half, blocks, x, y, k;
	float invScaleY;
	unsigned char* srcH;
	unsigned char* dstH;
	int* dstTypes;
	unsigned int hist[15];
	unsigned int histBytes;
	unsigned int bestCnt, sum, sx, sy, s;
	int bestType;
	unsigned char hv;
	unsigned int st;
	unsigned char h10;
	unsigned char h00;
	unsigned char h11;
	int mid;
	int t00;

	dstW = dstMap_local[8];
	srcW = srcMap_local[0];
	dstH = (unsigned char*) dstMap_local[10];
	invScaleY = 1.0f / ((float*) dstMap_local)[5];
	srcH = (unsigned char*) srcMap_local[4];
	scale = dstW / srcW;
	dstTypes = (int*) dstMap_local[9];
	histBytes = (dstW * 8 - dstW) * 4;
	if (scale == 0) {
		s = srcW / dstW;
		if (dstW > 0) {
			for (y = 0; y < dstW; y++) {
				for (x = 0; x < dstW; x++) {
					sum = 0;
					for (sy = y * s; sy < (y + 1) * s; sy++) {
						for (sx = x * s; sx < (x + 1) * s; sx++) {
							hv = ((unsigned char*) srcMap_local[4])[sy * srcW + sx];
							sum += (unsigned int) (int) (((double) hv * (double) ((float*) srcMap_local)[0x31] +
														  (double) ((float*) srcMap_local)[0x25] -
														  (double) ((float*) dstMap_local)[1]) *
														 (double) invScaleY);
						}
					}
					((unsigned char*) dstMap_local[10])[y * dstW + x] = (sum / (s * s));
					{
						int n;
						char* dst;
						n = (int) histBytes;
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
							st = d3_GetTerrainSurfaceType(sx, sy, (int*) srcMap_local);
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
						*(unsigned int*) ((char*) dstMap_local[9] + (y * dstW + x) * 0x1c) = bestType;
					}
					else {
						*(unsigned int*) ((char*) dstMap_local[9] + (y * dstW + x) * 0x1c) = 0;
					}
				}
			}
		}
	}
	else {
		if (srcW > 0) {
			for (y = 0; y < srcW; y++) {
				for (x = 0; x < srcW; x++) {
					hv = ((unsigned char*) srcMap_local[4])[y * srcW + x];
					((unsigned char*) dstMap_local[10])[(y * scale) * dstW + x * scale] =
						(int) (((double) hv * (double) ((float*) srcMap_local)[0x31] +
								(double) ((float*) srcMap_local)[0x25] - (double) ((float*) dstMap_local)[1]) *
							   (double) invScaleY);
					*(int*) ((char*) dstMap_local[9] + ((y * scale) * dstW + x * scale) * 0x1c) =
						d3_GetTerrainSurfaceType(x, y, (int*) srcMap_local);
				}
			}
		}
	}
	while (scale > 1) {
		blocks = dstW / scale;
		half = scale >> 1;
		if (blocks <= 0) {
			return;
		}
		for (y = 0; y < blocks; y++) {
			for (x = 0; x < blocks; x++) {
				h00 = ((unsigned char*) dstMap_local[10])[(y * scale) * dstW + x * scale];
				h10 = ((unsigned char*) dstMap_local[10])[(y * scale) * dstW + (((x * scale + scale) & (dstW - 1)))];
				h11 = ((
					unsigned char*
				) dstMap_local[10])[(((y * scale + scale) & (dstW - 1))) * dstW + (((x * scale + scale) & (dstW - 1)))];
				hv = ((unsigned char*) dstMap_local[10])[(((y * scale + scale) & (dstW - 1))) * dstW + x * scale];
				t00 = *(int*) ((char*) dstMap_local[9] + ((y * scale) * dstW + x * scale) * 0x1c);
				mid = (hv + (h00 + h11) + h10) >> 2;
				((unsigned char*) dstMap_local[10])[(y * scale) * dstW + x * scale + half] =
					((mid + (h00 + h10) * 2) / 5);
				((unsigned char*) dstMap_local[10])[(y * scale + half) * dstW + x * scale] =
					((mid + (h00 + hv) * 2) / 5);
				((unsigned char*) dstMap_local[10])[(y * scale + half) * dstW + x * scale + half] = mid;
				*(int*) ((char*) dstMap_local[9] + ((y * scale) * dstW + x * scale + half) * 0x1c) = t00;
				*(int*) ((char*) dstMap_local[9] + ((y * scale + half) * dstW + x * scale + half) * 0x1c) = t00;
				*(int*) ((char*) dstMap_local[9] + ((y * scale + half) * dstW + x * scale) * 0x1c) = t00;
			}
		}
		scale = half;
	}
}

/* ADDRESS: GOLDDE 0x0045e180 */
char d3_ExpandObjectBounds(void* obj, float* bounds)
{
	int* mesh;
	float* vertex_coords;
	int vertex_index, axis;

	mesh = ((int**) obj)[0x73];
	if (mesh != 0 && ((((unsigned char*) obj)[0x212] & 0xc) == 0 || (((unsigned char*) obj)[0x212] & 0x10) != 0)) {
		vertex_coords = (float*) mesh[0];
		for (vertex_index = 0; vertex_index < ((int**) obj)[0x73][2]; vertex_index++, vertex_coords += 0x14) {
			for (axis = 0; axis < 3; axis++) {
				bounds[axis] =
					(double) bounds[axis] < (double) vertex_coords[axis] ? bounds[axis] : vertex_coords[axis];
				bounds[axis + 4] =
					(double) bounds[axis + 4] > (double) vertex_coords[axis] ? bounds[axis + 4] : vertex_coords[axis];
			}
		}
	}
	return 1;
}

void d3_CalculateTriangleNormal(void*, void*, void*, float*);

/* ADDRESS: GOLDDE 0x0045e210 */
char d3_ProjectObjectToSupermap(void* obj, void* smap)
{
	unsigned char _mk_38 = 0x10;
	unsigned char _mk_43;
	float invScale[4];
	float* vertex_coords;
	unsigned char flags;
	int i, remaining_faces;
	int* face;
	float projected_height;
	int vertex_a, vertex_b, vertex_c;
	signed char face_flags;
	int cflag;
	register int highest_vertex;
	_mk_43 = 2;

	if (((int**) obj)[0x73] != 0) {
		flags = ((unsigned char*) obj)[0x212];
		if ((((flags >> 2) & 3) & ((unsigned char*) smap)[0x30]) && ((flags & 0x10) == 0)) {
			return 1;
		}
		for (i = 0; i < 3; ++i) {
			*(invScale + i) = 1.0f / ((float*) smap)[4 + i];
		}
		/* fabs intrinsic target pattern */
		vertex_coords = (float*) ((int**) obj)[0x73][0];
		for (i = 0; i < ((int**) obj)[0x73][_mk_43]; i++, vertex_coords += 0x14) {
			vertex_coords[4] = (vertex_coords[0] - ((float*) smap)[0]) * 0 [invScale] + 0.875f;
			vertex_coords[5] = 2 [invScale] * (vertex_coords[2] - ((float*) smap)[2]) + 0.875f;
			projected_height = ((*(vertex_coords + 1)) - ((float*) smap)[1]) * invScale[1];
			projected_height = 254.0f < (1.0f > projected_height ? 1.0 : projected_height)
								   ? 254.0f
								   : (1.0f > projected_height ? 1.0f : projected_height);
			((unsigned char*) vertex_coords)[0x42] = projected_height;
			flags = ((unsigned char*) obj)[0x212];
			((unsigned char*) vertex_coords)[0x41] =
				((((((flags >> 2) & 3) & ((unsigned char*) smap)[0x30]) == 0) | (((flags & 0x20) == 0x20) << 1)) << 1 |
				 ((flags & 0x10) == 0x10));
		}
		remaining_faces = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
		if (((int**) obj)[0x73][3] < remaining_faces) {
			remaining_faces = ((int**) obj)[0x73][3];
		}
		face = (int*) ((int**) obj)[0x73][1];
		for (; remaining_faces > 0; --remaining_faces, face += 10) {
			vertex_a = face[0];
			vertex_c = 2 [face];
			vertex_b = face[1];
			d3_CalculateTriangleNormal((void*) vertex_a, (void*) vertex_b, (void*) vertex_c, invScale);
			if (fabs(invScale[1]) < 0.05 && ((((unsigned char*) obj)[0x212] & 0x40) == 0)) {
				face_flags = (0xc0 | ((unsigned char*) face)[0x24]);
				((unsigned char*) face)[0x24] = face_flags;
			}
			else {
				if (!(((((unsigned char*) face)[0x26] & 4) != 0 ||
					   (*(float*) (vertex_b + 0x14) * *(float*) (vertex_c + 0x10) -
							*(float*) (0x10 + vertex_b) * *(float*) (vertex_c + 0x14) +
							*(float*) (vertex_b + _mk_38) * *(float*) (vertex_a + 0x14) -
							(*(float*) (vertex_b + 0x14)) * (*(float*) (vertex_a + 0x10)) +
							*(float*) (vertex_c + 0x14) * *(float*) (vertex_a + 0x10) -
							*(float*) (vertex_c + 0x10) * *(float*) (vertex_a + 0x14) <
						0.0f)))) {
					cflag = 1;
				}
				else {
					cflag &= 0;
				}
				face_flags = (((cflag << 7) & 0x80) ^ (((unsigned char*) face)[0x24] & 0x3f));
			}
			((unsigned char*) face)[0x24] = face_flags;
			if ((0 > face_flags && (((unsigned char*) face)[0x26] & 2) == 0 && *(float*) (vertex_a + 0x10) >= 0.0f &&
				 *(float*) (vertex_a + 0x10) < (float) ((int*) smap)[8] && *(float*) (vertex_a + 0x14) >= 0.0f &&
				 *(float*) (vertex_a + 0x14) < (float) ((int*) smap)[8] && *(float*) (vertex_b + 0x10) >= 0.0f &&
				 *(float*) (vertex_b + 0x10) < (float) ((int*) smap)[8] && *(float*) (vertex_b + 0x14) >= 0.0f &&
				 *(float*) (vertex_b + 0x14) < (float) ((int*) smap)[8] && *(float*) (vertex_c + 0x10) >= 0.0f &&
				 *(float*) (vertex_c + 0x10) < (float) ((int*) smap)[8] && *(float*) (vertex_c + 0x14) >= 0.0f) &&
				(*(float*) (vertex_c + 0x14) < (float) ((int*) smap)[8])) {
				((int*) *(int**) 0xfc2dc8)[1] = face;
				(*(int*) 0xfc2dcc)++;
				highest_vertex = *(signed char*) (vertex_a + 0x42);
				if (highest_vertex <= *(unsigned char*) (vertex_b + 0x42)) {
					highest_vertex = *(unsigned char*) (vertex_b + 0x42);
				}
				if (highest_vertex <= *(unsigned char*) (vertex_c + 0x42)) {
					highest_vertex = *(unsigned char*) (vertex_c + 0x42);
				}
				{
					((int*) *(int**) 0xfc2dc8)[0] = (highest_vertex * 0x300);
					*(int**) 0xfc2dc8 = (int**) ((int*) *(int**) 0xfc2dc8 + 2);
				}
			}
		}
	}
	return 1;
}
