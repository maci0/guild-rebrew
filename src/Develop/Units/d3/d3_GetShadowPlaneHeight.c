/* GOLD twin of GOLDTL d3_GetShadowPlaneHeight with the GOLD object layout: entity array
 * at 0x754 with 0x80-byte slots, parent at 0x1f8, flags byte at 0x211. */
/* m is a double compared as !(m < b[i].y): that is the spelling that loads the
 * float first and copies m for fld/fld st(1)/fcompp with the test ah,5 mask. */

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

extern float flt_1_0000ep10;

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

void dd_FillSurfaceRect(int surf, int a, int b);
int d3_LockSurface(unsigned int surf, int flags);
void d3_UnlockSurface(unsigned int surf);
void d3_BuildTextureMipMaps(unsigned int surf, int a);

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
	int tex;
	float planeY;
	float minX, maxX, minZ, maxZ;
	float pt[3];
	float* v;
	int i;
	double t;
	float dx, dy, dz;
	double adx, adz, maxXCheck, minXCheck, maxZCheck, minZCheck;
	int mapW, bx0, bx1, by0, by1, by, count;
	unsigned char* cellPtr;
	unsigned int maxStep, mask, alignedEndX, alignedEndY;
	float* smap;
	float scaleX, scaleZ;
	int facePtr;

	tex = decal[0];
	(*(int*) 0x633dc0)++;
	*(float*) &decal[6] = lightDir[0];
	*(float*) &decal[7] = lightDir[1];
	*(float*) &decal[8] = lightDir[2];
	planeY = ((float (*)(D3_SHADOW_OBJ*, D3_SHADOW_CTX*, void*)) d3_GetShadowPlaneHeight)(obj, ctx, lightObj);
	minZ = 1e+10f;
	minX = 1e+10f;
	maxZ = -1e+10f;
	maxX = -1e+10f;
	if (*(char*) &decal[0x1f] != 0) {
		d3_TransformPoint(obj, (int*) ((char*) obj + 0x4c), pt);
		planeY = planeY + 3.0f;
		minX = pt[0] - 16.0f;
		maxX = pt[0] + 16.0f;
		minZ = pt[2] - 16.0f;
		maxZ = pt[2] + 16.0f;
	}
	else {
		(*(void (**)(void*, unsigned int*, int))(meshBuf[4] + 0x1f0))(obj, meshBuf, ((int*) obj)[0x7b] + 8);
		((unsigned char*) obj)[0x210] |= 0x10;
		v = (float*) meshBuf[0];
		if (((unsigned char*) lightObj)[0x211] & 0x10) {
			t = 1.0 / -(double) lightDir[1];
			for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
				t = ((double) v[1] - (double) planeY) * t;
				v[0] = (t * (double) lightDir[0] + (double) v[0]);
				v[1] = (t * (double) lightDir[1] + (double) v[1]);
				v[2] = (t * (double) lightDir[2] + (double) v[2]);
				if (!(minZ < v[2])) {
					minZ = v[2];
				}
				if (maxZ < v[2]) {
					maxZ = v[2];
				}
				if (!(minX < v[0])) {
					minX = v[0];
				}
				if (maxX < v[0]) {
					maxX = v[0];
				}
			}
		}
		else {
			for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
				dx = lightPos[0] - v[0];
				dy = lightPos[1] - v[1];
				dz = lightPos[2] - v[2];
				t = -(((double) lightPos[1] - (double) planeY) / (double) dy);
				v[0] = ((double) dx * t + (double) lightPos[0]);
				v[1] = ((double) dy * t + (double) lightPos[1]);
				v[2] = ((double) dz * t + (double) lightPos[2]);
				if (!(minZ < v[2])) {
					minZ = v[2];
				}
				if (maxZ < v[2]) {
					maxZ = v[2];
				}
				if (!(minX < v[0])) {
					minX = v[0];
				}
				if (maxX < v[0]) {
					maxX = v[0];
				}
			}
		}
	}
	if (!((maxXCheck = maxX) < 0.0 ? -maxXCheck : maxXCheck) > 16384.0 &&
				!((minXCheck = minX) < 0.0 ? -minXCheck : minXCheck) > 16384.0 &&
				!((maxZCheck = maxZ) < 0.0 ? -maxZCheck : maxZCheck) > 16384.0 &&
				!((minZCheck = minZ) < 0.0 ? -minZCheck : minZCheck) > 16384.0 &&
				(adx = (double) maxX - (double) minX) >= 0.0
			? !(adx > 16384.0)
		: !(-adx > 16384.0) && (adz = (double) maxZ - (double) minZ) >= 0.0 ? !(adz > 16384.0)
																			: !(adz > 16384.0)) {
		decal[0x1b] = -1;
		decal[3] = 0;
		decal[4] = 0;
		if (*(unsigned char*) 0xfb91f0 != 0) {
			if (lodMap != 0 && *(char*) &decal[0x1f] == 0) {
				decal[0x17] = (((double) minX - (double) ((float*) lodMap)[0x24]) / (double) ((float*) lodMap)[0x28]);
				decal[0x18] =
					(((double) maxX - (double) ((float*) lodMap)[0x24]) / (double) ((float*) lodMap)[0x28] + 1.0);
				decal[0x19] = (((double) maxZ - (double) ((float*) lodMap)[0x26]) / (double) ((float*) lodMap)[0x2e]);
				decal[0x1a] =
					(((double) minZ - (double) ((float*) lodMap)[0x26]) / (double) ((float*) lodMap)[0x2e] + 1.0);
				mapW = lodMap[0];
				if (decal[0x17] < mapW && decal[0x18] >= 1 && decal[0x19] < mapW && decal[0x1a] >= 1) {
					bx1 = decal[0x18];
					if (bx1 > mapW - 1) {
						bx1 = mapW - 1;
					}
					by1 = decal[0x1a];
					if (by1 > mapW - 1) {
						by1 = mapW - 1;
					}
					bx0 = decal[0x17] < 0 ? 0 : decal[0x17];
					by0 = decal[0x19] < 0 ? 0 : decal[0x19];
					decal[0x1c] = bx0 / lodMap[1];
					decal[0x1e] = bx1 / lodMap[1];
					decal[0x1b] = by0 / lodMap[1];
					decal[0x1d] = by1 / lodMap[1];
					maxStep = 0;
					for (by = decal[0x1b]; by <= decal[0x1d]; by++) {
						if (decal[0x1c] <= decal[0x1e]) {
							cellPtr = &((unsigned char*) lodMap)[(decal[0x1c] + by * 8) * 100 + 0x13e];
							count = decal[0x1e] - decal[0x1c] + 1;
							do {
								if (maxStep <= (unsigned int) *cellPtr) {
									maxStep = *cellPtr;
								}
								cellPtr += 100;
								count--;
							} while (count != 0);
						}
					}
					decal[5] = maxStep;
					if (maxStep >= 2) {
						mask = ~(maxStep - 1);
						decal[0x17] = ((unsigned int) decal[0x17] & mask);
						alignedEndX = decal[0x18];
						if (alignedEndX & (maxStep - 1)) {
							alignedEndX = (alignedEndX + maxStep) & mask;
						}
						decal[0x18] = alignedEndX;
						decal[0x19] = ((unsigned int) decal[0x19] & mask);
						alignedEndY = decal[0x1a];
						if (alignedEndY & (maxStep - 1)) {
							alignedEndY = (alignedEndY + maxStep) & mask;
						}
						decal[0x1a] = alignedEndY;
					}
					decal[3] = lodMap[4];
					decal[4] = lodMap[0];
					decal[10] = lodMap[0x28];
					decal[11] = lodMap[0x31];
					decal[12] = lodMap[0x2e];
					decal[14] = lodMap[0x24];
					decal[15] = lodMap[0x25];
					decal[16] = lodMap[0x26];
					minX = ((double) decal[0x17] * (double) ((float*) lodMap)[0x28] + (double) ((float*) lodMap)[0x24]);
					maxX = ((double) decal[0x18] * (double) ((float*) lodMap)[0x28] + (double) ((float*) lodMap)[0x24]);
					minZ = ((double) decal[0x19] * (double) ((float*) lodMap)[0x2e] + (double) ((float*) lodMap)[0x26]);
					maxZ = ((double) decal[0x1a] * (double) ((float*) lodMap)[0x2e] + (double) ((float*) lodMap)[0x26]);
				}
			}
			else if (*(float**) 0x633df8 != 0 && *(char*) &decal[0x1f] == 0) {
				smap = *(float**) 0x633df8;
				decal[0x17] = (((double) minX - (double) smap[0]) / (double) smap[4]);
				decal[0x18] = (((double) maxX - (double) smap[0]) / (double) smap[4] + 1.0);
				decal[0x19] = (((double) maxZ - (double) smap[2]) / (double) smap[6]);
				decal[0x1a] = (((double) minZ - (double) smap[2]) / (double) smap[6] + 1.0);
				if (decal[0x17] < ((int*) smap)[8] && decal[0x18] >= 1 && decal[0x19] < ((int*) smap)[8] &&
					decal[0x1a] >= 1) {
					decal[3] = ((int*) smap)[10];
					decal[4] = ((int*) smap)[8];
					decal[10] = ((int*) smap)[4];
					decal[11] = ((int*) smap)[5];
					decal[14] = ((int*) smap)[0];
					decal[12] = ((int*) smap)[6];
					decal[15] = ((int*) smap)[1];
					decal[16] = ((int*) smap)[2];
					minX = ((double) decal[0x17] * (double) smap[4] + (double) smap[0]);
					maxX = ((double) decal[0x18] * (double) smap[4] + (double) smap[0]);
					minZ = ((double) decal[0x19] * (double) smap[6] + (double) smap[2]);
					maxZ = ((double) decal[0x1a] * (double) smap[6] + (double) smap[2]);
				}
			}
		}
		*(float*) &decal[0x14] = minZ;
		*(float*) &decal[0x12] = minX;
		*(float*) &decal[0x13] = maxX;
		*(float*) &decal[0x15] = maxZ;
		*(float*) &decal[0x16] = planeY;
		if (*(char*) &decal[0x1f] == 0) {
			scaleX = ((double) *(unsigned int*) (tex + 0x74) / ((double) maxX - (double) minX));
			scaleZ = ((double) *(unsigned int*) (tex + 0x74) / ((double) maxZ - (double) minZ));
			v = (float*) meshBuf[0];
			for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
				v[4] = (((double) v[0] - (double) minX) * (double) scaleX);
				v[5] = (((double) v[2] - (double) minZ) * (double) scaleZ);
			}
			if (*(int*) (tex + 0x60) == 0 && *(unsigned char*) 0x633450 != 0) {
				((void (*)(int, int, int)) 0x45f8c0)(tex, 2, 0x5ebbe0);
			}
			if (*(int*) (tex + 0x60) != 0) {
				dd_FillSurfaceRect(*(int*) (tex + 0x60), 0, 0);
				*(int*) 0x1463590 = d3_LockSurface(*(unsigned int*) (tex + 0x60), 0x20);
				facePtr = meshBuf[1];
				for (i = 0; i < (int) meshBuf[3]; i++, facePtr += 0x28) {
					((
						void (*)(int, unsigned int, unsigned int)
					) 0x45a870)(facePtr, *(unsigned char*) (tex + 0x7c), *(unsigned int*) (tex + 0x74));
				}
				d3_UnlockSurface(*(unsigned int*) (tex + 0x60));
				*(int*) 0x1463590 = 0;
				if (*(char*) (decal[2] + 0x10) != 0) {
					d3_BuildTextureMipMaps(*(unsigned int*) (tex + 0x60), 0);
				}
			}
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
