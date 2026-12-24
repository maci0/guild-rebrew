/* GOLD twin of GOLDTL d3_GetShadowPlaneHeight with the GOLD object layout: entity array
 * at 0x754 with 0x80-byte slots, parent at 0x1f8, flags byte at 0x211. */
/* m is a double compared as !(m < b[i].y): that is the spelling that loads the
 * float first and copies m for fld/fld st(1)/fcompp with the test ah,5 mask. */

extern int d3_TerrainLayerSurfaceTypes[8];
extern int d3s_ShadowsDrawn;
extern void* dd_LockedPixels;
extern char* d3_FlaggedObjects[];
extern unsigned char g_633450;
typedef struct D3_SHADOW_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_SHADOW_VEC4;
/* SIZE 0x10 */

typedef struct D3_SHADOW_PLANE_ENTRY {
	int active;
	char pad4[0x18 - 4];
	float vectorX;
	float vectorY;
	float vectorZ;
	char pad24[0x58 - 0x24];
	float planeValue;
	char pad5c[0x80 - 0x5c];
} D3_SHADOW_PLANE_ENTRY;

typedef struct D3_SHADOW_OV {
	char pad0[0x754];
	D3_SHADOW_PLANE_ENTRY ents[4];
	float height;
} D3_SHADOW_OV;

typedef struct D3_SHADOW_OBJ {
	char pad0[0x4c];
	int x4c;
	char pad50[0x1ec - 0x50];
	D3_SHADOW_OV* ov;
	char pad1f0[0x1f8 - 0x1f0];
	struct D3_SHADOW_OBJ* parent;
	char pad1fc[0x211 - 0x1fc];
	unsigned char flags;
} D3_SHADOW_OBJ;

typedef struct D3_SHADOW_API {
	char pad0[0x1d4];
	float base;
	char pad1d8[0x1f4 - 0x1d8];
	struct D3_SHADOW_BOX* (*query)(D3_SHADOW_OBJ* o, void* ctx, char* data);
} D3_SHADOW_API;

typedef struct D3_SHADOW_BOX {
	float x;
	float y;
	char pad8[0x50 - 8];
} D3_SHADOW_BOX;

typedef struct D3_SHADOW_CTX {
	char pad0[0x10];
	D3_SHADOW_API* api;
} D3_SHADOW_CTX;

typedef struct D3_SHADOW_H_PLANE_ENTRY {
	int active;
	char pad4[0x1c - 4];
	float vectorX;
	float vectorY;
	float vectorZ;
	char pad28[0x5c - 0x28];
	float planeValue;
	char pad60[0x9c - 0x60];
} D3_SHADOW_H_PLANE_ENTRY;

typedef struct D3_SHADOW_OVERLAY {
	char pad0[0x1384];
	D3_SHADOW_H_PLANE_ENTRY ents[4];
	float height;
} D3_SHADOW_OVERLAY;

typedef struct D3_SHADOW_H_OBJ {
	char pad0[0x4c];
	int x4c;
	char pad50[0x1ec - 0x50];
	D3_SHADOW_OVERLAY* ov;
	char pad1f0[0x1fc - 0x1f0];
	struct D3_SHADOW_H_OBJ* parent;
	char pad200[0x215 - 0x200];
	unsigned char flags;
} D3_SHADOW_H_OBJ;

typedef struct D3_SHADOW_H_API {
	char pad0[0x1d4];
	float base;
	char pad1d8[0x1f0 - 0x1d8];
	struct D3_SHADOW_H_BOX* (*query)(D3_SHADOW_H_OBJ* node, void* ctx, char* data);
} D3_SHADOW_H_API;

typedef struct D3_SHADOW_H_BOX {
	float x;
	float y;
	char pad8[0x50 - 8];
} D3_SHADOW_H_BOX;

typedef struct D3_SHADOW_H_CTX {
	char pad0[0x318];
	D3_SHADOW_H_API* api;
} D3_SHADOW_H_CTX;

static const float flt_1_0000ep10 = 1.0e10f;

void d3_TransformPoint(void* o, int* p, void* out);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0045bcc0 */
/* ADDRESS: GOLDDE 0x0045bcd0 */
float d3_GetShadowPlaneHeight(D3_SHADOW_OBJ* o, D3_SHADOW_CTX* ctx)
{
	D3_SHADOW_OBJ* p;
	D3_SHADOW_OV* ov;
	D3_SHADOW_BOX* b;
	float res;
	double m;
	D3_SHADOW_VEC4 pos;
	char found;
	int i;

	res = 0.0f;
	found = 0;
	d3_TransformPoint(o, &o->x4c, &pos);
	if (o->parent != 0) {
		for (p = o->parent; p != 0; p = p->parent) {
			if ((p->flags & 4) && p->ov != 0) {
				ov = p->ov;
				for (i = 0; i < 4; i++) {
					if (found) {
						break;
					}
					if (ov->ents[i].active != 0 && ov->ents[i].vectorX * ov->ents[i].vectorX +
														   ov->ents[i].vectorY * ov->ents[i].vectorY +
														   ov->ents[i].vectorZ * ov->ents[i].vectorZ >
													   0.0f) {
						res = ov->ents[i].planeValue;
						found = 1;
					}
				}
			}
		}
		if (found) {
			goto done;
		}
	}
	if (o->ov != 0) {
		if (o->flags & 0x20) {
			return pos.y - ctx->api->base + o->ov->height;
		}
		b = ctx->api->query(o, ctx, (char*) o->ov + 8);
		m = flt_1_0000ep10;
		for (i = 0; i < 8; i++) {
			if (!(m < b[i].y)) {
				m = b[i].y;
			}
		}
		res = m + o->ov->height;
	}
done:
	return res;
}

#include <math.h>

void dd_FillSurfaceRect(int surf, int a, int b);
int d3_LockSurface(unsigned int surf, int flags);
void d3_UnlockSurface(unsigned int surf);
void d3_BuildTextureMipMaps(unsigned int surf, int a);
extern const unsigned char d3_ShadowPalette[6];
void d3_AcquireCachedSurface(int texture, int count, char* fallback);
void d3_RasterizeShadowTriangle(char* face, unsigned char depth, int size);

#define SHADOW_BOUNDS_LIMIT 16384.0
#define SUPERMAP (*(float**) ((char*) d3_TerrainLayerSurfaceTypes + 0x20))

/* ADDRESS: GOLDDE 0x0045be10 */
void d3_RenderObjectShadowMap(
	void* obj,
	void* ctx,
	unsigned int* meshBuf,
	int* lodMap,
	float* lightDir,
	float* lightPos,
	void* lightObj,
	int* decal
)
{
	int* rect = decal;
	int tex;
	float planeY;
	float minX, maxX, minZ, maxZ;
	float pt[4];
	float* v;
	int i;
	double t;
	double step;
	int bx0, bx1, by0, by1, bx, by;
	int maxStep;
	float scaleX, scaleZ;
	char* facePtr;

	tex = decal[0];
	(d3s_ShadowsDrawn)++;
	decal[6] = ((int*) lightDir)[0];
	decal[7] = ((int*) lightDir)[1];
	decal[8] = ((int*) lightDir)[2];
	planeY = ((float (*)(D3_SHADOW_OBJ*, D3_SHADOW_CTX*, void*)) d3_GetShadowPlaneHeight)(obj, ctx, lightObj);
	minZ = 1e+10f;
	minX = 1e+10f;
	maxZ = -1e+10f;
	maxX = -1e+10f;
	if (*(char*) &decal[0x1f] != 0) {
		d3_TransformPoint(obj, (int*) ((char*) obj + 0x4c), pt);
		planeY += 3.0f;
		minX = pt[0] - 16.0f;
		maxX = pt[0] + 16.0f;
		minZ = pt[2] - 16.0f;
		maxZ = pt[2] + 16.0f;
	}
	else {
		(*(void (**)(void*, unsigned int*, int))(meshBuf[4] + 0x1f0))(obj, meshBuf, ((int*) obj)[0x7b] + 8);
		((unsigned char*) obj)[0x210] |= 0x10;
		if (((unsigned char*) lightObj)[0x211] & 0x10) {
			step = 1.0f / -lightDir[1];
			v = (float*) meshBuf[0];
			for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
				t = (v[1] - planeY) * step;
				v[0] = t * lightDir[0] + v[0];
				v[1] = t * lightDir[1] + v[1];
				v[2] = t * lightDir[2] + v[2];
				if (!(minZ < v[2])) {
					minZ = v[2];
				}
				if (!(maxZ > v[2])) {
					maxZ = v[2];
				}
				if (!(minX < v[0])) {
					minX = v[0];
				}
				if (!(maxX > v[0])) {
					maxX = v[0];
				}
			}
		}
		else {
			v = (float*) meshBuf[0];
			for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
				pt[0] = lightPos[0] - v[0];
				pt[1] = lightPos[1] - v[1];
				pt[2] = lightPos[2] - v[2];
				t = -((lightPos[1] - planeY) / pt[1]);
				v[0] = pt[0] * t + lightPos[0];
				v[1] = pt[1] * t + lightPos[1];
				v[2] = pt[2] * t + lightPos[2];
				if (!(minZ < v[2])) {
					minZ = v[2];
				}
				if (!(maxZ > v[2])) {
					maxZ = v[2];
				}
				if (!(minX < v[0])) {
					minX = v[0];
				}
				if (!(maxX > v[0])) {
					maxX = v[0];
				}
			}
		}
	}
	if (fabs(maxX) > SHADOW_BOUNDS_LIMIT || fabs(minX) > SHADOW_BOUNDS_LIMIT || fabs(maxZ) > SHADOW_BOUNDS_LIMIT ||
		fabs(minZ) > SHADOW_BOUNDS_LIMIT || fabs(maxX - minX) > SHADOW_BOUNDS_LIMIT ||
		fabs(maxZ - minZ) > SHADOW_BOUNDS_LIMIT) {
		return;
	}
	decal[0x1b] = -1;
	decal[3] = 0;
	decal[4] = 0;
	if (*(unsigned char*) ((char*) d3_FlaggedObjects + 0x10) != 0) {
		if (lodMap != 0 && *(char*) &decal[0x1f] == 0) {
			decal[0x17] = (int) ((minX - ((float*) lodMap)[0x24]) / ((float*) lodMap)[0x28]);
			decal[0x18] = (int) ((maxX - ((float*) lodMap)[0x24]) / ((float*) lodMap)[0x28] + 1.0);
			decal[0x19] = (int) ((maxZ - ((float*) lodMap)[0x26]) / ((float*) lodMap)[0x2e]);
			decal[0x1a] = (int) ((minZ - ((float*) lodMap)[0x26]) / ((float*) lodMap)[0x2e] + 1.0);
			if (decal[0x17] < lodMap[0] && decal[0x18] > 0 && decal[0x19] < lodMap[0] && decal[0x1a] > 0) {
				maxStep = 0;
				if (rect[0x17] < 0) {
					bx0 = 0;
				}
				else {
					bx0 = rect[0x17];
				}
				bx1 = lodMap[0];
				bx1 -= 1;
				bx1 = (bx1 < rect[0x18]) ? bx1 : rect[0x18];
				by0 = decal[0x19] < 0 ? 0 : decal[0x19];
				by1 = lodMap[0] - 1 < decal[0x1a] ? lodMap[0] - 1 : decal[0x1a];
				decal[0x1c] = bx0 / lodMap[1];
				decal[0x1e] = bx1 / lodMap[1];
				decal[0x1b] = by0 / lodMap[1];
				decal[0x1d] = by1 / lodMap[1];
				for (by = decal[0x1b]; by <= decal[0x1d]; by++) {
					for (bx = decal[0x1c]; bx <= decal[0x1e]; bx++) {
						if (maxStep <= ((unsigned char*) lodMap)[(bx + by * 8) * 100 + 0x13e]) {
							maxStep = ((unsigned char*) lodMap)[(bx + by * 8) * 100 + 0x13e];
						}
					}
				}
				decal[5] = maxStep;
				if (maxStep > 1) {
					decal[0x17] &= ~(maxStep - 1);
					if (decal[0x18] & (maxStep - 1)) {
						decal[0x18] = (decal[0x18] + maxStep) & ~(maxStep - 1);
					}
					decal[0x19] &= ~(maxStep - 1);
					if (decal[0x1a] & (maxStep - 1)) {
						decal[0x1a] = (decal[0x1a] + maxStep) & ~(maxStep - 1);
					}
				}
				decal[3] = lodMap[4];
				decal[4] = lodMap[0];
				decal[10] = lodMap[0x28];
				decal[11] = lodMap[0x31];
				decal[12] = lodMap[0x2e];
				decal[14] = lodMap[0x24];
				decal[15] = lodMap[0x25];
				decal[16] = lodMap[0x26];
				minX = decal[0x17] * ((float*) lodMap)[0x28] + ((float*) lodMap)[0x24];
				maxX = decal[0x18] * ((float*) lodMap)[0x28] + ((float*) lodMap)[0x24];
				minZ = decal[0x19] * ((float*) lodMap)[0x2e] + ((float*) lodMap)[0x26];
				maxZ = decal[0x1a] * ((float*) lodMap)[0x2e] + ((float*) lodMap)[0x26];
			}
		}
		else if (SUPERMAP != 0 && *(char*) &decal[0x1f] == 0) {
			decal[0x17] = (int) ((minX - SUPERMAP[0]) / SUPERMAP[4]);
			decal[0x18] = (int) ((maxX - SUPERMAP[0]) / SUPERMAP[4] + 1.0);
			decal[0x19] = (int) ((maxZ - SUPERMAP[2]) / SUPERMAP[6]);
			decal[0x1a] = (int) ((minZ - SUPERMAP[2]) / SUPERMAP[6] + 1.0);
			if (decal[0x17] < ((int*) SUPERMAP)[8] && decal[0x18] > 0 && decal[0x19] < ((int*) SUPERMAP)[8] &&
				decal[0x1a] > 0) {
				decal[3] = ((int*) SUPERMAP)[10];
				decal[4] = ((int*) SUPERMAP)[8];
				decal[10] = ((int*) SUPERMAP)[4];
				decal[11] = ((int*) SUPERMAP)[5];
				decal[12] = ((int*) SUPERMAP)[6];
				decal[14] = ((int*) SUPERMAP)[0];
				decal[15] = ((int*) SUPERMAP)[1];
				decal[16] = ((int*) SUPERMAP)[2];
				minX = decal[0x17] * SUPERMAP[4] + SUPERMAP[0];
				maxX = decal[0x18] * SUPERMAP[4] + SUPERMAP[0];
				minZ = decal[0x19] * SUPERMAP[6] + SUPERMAP[2];
				maxZ = decal[0x1a] * SUPERMAP[6] + SUPERMAP[2];
			}
		}
	}
	*(float*) &decal[0x12] = minX;
	*(float*) &decal[0x13] = maxX;
	*(float*) &decal[0x14] = minZ;
	*(float*) &decal[0x15] = maxZ;
	*(float*) &decal[0x16] = planeY;
	if (*(char*) &decal[0x1f] != 0) {
		return;
	}
	scaleX = *(unsigned int*) (tex + 0x74) / (maxX - minX);
	scaleZ = *(unsigned int*) (tex + 0x74) / (maxZ - minZ);
	v = (float*) meshBuf[0];
	for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
		v[4] = (v[0] - minX) * scaleX;
		v[5] = (v[2] - minZ) * scaleZ;
	}
	if (*(int*) (tex + 0x60) == 0 && g_633450 != 0) {
		d3_AcquireCachedSurface(tex, 2, (char*) d3_ShadowPalette);
	}
	if (*(int*) (tex + 0x60) != 0) {
		dd_FillSurfaceRect(*(int*) (tex + 0x60), 0, 0);
		*(int*) &dd_LockedPixels = d3_LockSurface(*(unsigned int*) (tex + 0x60), 0x20);
		facePtr = (char*) meshBuf[1];
		for (i = 0; i < (int) meshBuf[3]; i++, facePtr += 0x28) {
			d3_RasterizeShadowTriangle(facePtr, *(unsigned char*) (tex + 0x7c), *(int*) (tex + 0x74));
		}
		d3_UnlockSurface(*(unsigned int*) (tex + 0x60));
		*(int*) &dd_LockedPixels = 0;
		if (*(char*) (decal[2] + 0x10) != 0) {
			d3_BuildTextureMipMaps(*(unsigned int*) (tex + 0x60), 0);
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x00457140 */
/* ADDRESS: GOLDDETL 0x0044c900 */
float d3_GetShadowPlaneHeight(D3_SHADOW_H_OBJ* node, D3_SHADOW_H_CTX* ctx)
{
	D3_SHADOW_H_OBJ* p;
	D3_SHADOW_OVERLAY* ov;
	D3_SHADOW_H_BOX* b;
	float res;
	double m;
	D3_SHADOW_VEC4 pos;
	char found;
	int i;

	res = 0.0f;
	found = 0;
	d3_TransformPoint(node, &node->x4c, &pos);
	if (node->parent != 0) {
		for (p = node->parent; p != 0; p = p->parent) {
			if ((p->flags & 1) && p->ov != 0) {
				ov = p->ov;
				for (i = 0; i < 4; i++) {
					if (found) {
						break;
					}
					if (ov->ents[i].active != 0 && ov->ents[i].vectorX * ov->ents[i].vectorX +
														   ov->ents[i].vectorY * ov->ents[i].vectorY +
														   ov->ents[i].vectorZ * ov->ents[i].vectorZ >
													   0.0f) {
						res = ov->ents[i].planeValue;
						found = 1;
					}
				}
			}
		}
		if (found) {
			goto done;
		}
	}
	if (node->ov != 0) {
		if (node->flags & 0x10) {
			return pos.y - ctx->api->base + node->ov->height;
		}
		b = ctx->api->query(node, ctx, (char*) node->ov + 8);
		m = flt_1_0000ep10;
		for (i = 0; i < 8; i++) {
			if (!(m < b[i].y)) {
				m = b[i].y;
			}
		}
		res = (m + node->ov->height);
	}
done:
	return res;
}
#endif
