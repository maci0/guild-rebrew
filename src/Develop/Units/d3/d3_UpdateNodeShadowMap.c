#if defined(REBREW_GOLD)
#include <string.h>

extern unsigned int d3_ShadowTextureSize;
extern double dbl_0_0;
extern char d3_ShadowMapEnabled[];
extern char d3_ShadowSizeThresholds[];
extern unsigned int d3_ShadowMaxTextureSize;
extern int d3_CurrentTick;
extern char d3_ShadowFormatFlag[];
extern float d3_UnitAxisVectors[3];
extern int d3_CurrentFloor;
extern char* g_633448;
extern unsigned int g_633dc4;

typedef struct D3_SHADOW_MAP_ITEM D3_SHADOW_MAP_ITEM;
typedef struct D3_SHADOW_MAP_MASTER D3_SHADOW_MAP_MASTER;
typedef struct D3_SHADOW_MAP_NODE D3_SHADOW_MAP_NODE;
typedef struct D3_SHADOW_MAP_SUB D3_SHADOW_MAP_SUB;
typedef struct D3_SHADOW_MAP_ENT D3_SHADOW_MAP_ENT;
typedef struct D3_SHADOW_MAP_TEX D3_SHADOW_MAP_TEX;

struct D3_SHADOW_MAP_TEX {
	char name[0x60];
	int f50;
};

struct D3_SHADOW_MAP_ENT {
	char pad000[0x1d8];
	int f1d8;
};

struct D3_SHADOW_MAP_SUB {
	char pad000[0x10];
	D3_SHADOW_MAP_ENT* p318;
	char pad14[0x194 - 0x14];
	unsigned char f4a0;
};

struct D3_SHADOW_MAP_ITEM {
	D3_SHADOW_MAP_TEX* f0;
	char* f8;
	char* fc;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	char pad24[0x6c - 0x24];
	int f70;
	int f74;
	int f78;
	int f7c;
	unsigned char f98;
	char pad7d[0x80 - 0x7d];
};

struct D3_SHADOW_MAP_MASTER {
	char pad000[0x100];
	unsigned int f100;
	char pad104[0x5bc - 0x104];
	char shadow_mesh[0x5c4 - 0x5bc];
	int f11f0;
	int f11f4;
	char pad5cc[0x754 - 0x5cc];
	D3_SHADOW_MAP_ITEM items[4];
};

struct D3_SHADOW_MAP_NODE {
	char pad000[0x94];
	float f94;
	char pad098[0x1cc - 0x98];
	D3_SHADOW_MAP_SUB* p1cc;
	char pad1d0[0x1ec - 0x1d0];
	D3_SHADOW_MAP_MASTER* p1ec;
	char pad1f0[0x210 - 0x1f0];
	unsigned char f210;
	unsigned char flags;
	char pad212[0x218 - 0x212];
	int f218;
};

#define NODE_CASTS_SHADOW 4
#define NODE_SHADOW_DECAL_SHIFT 3
#define NODE_DIRECTIONAL_LIGHT 0x10
#define GRID_CELL_STRIDE 100
#define GRID_CELL_LEVEL 0x13e

typedef struct D3_SHADOW_MAP_COLOR {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_SHADOW_MAP_COLOR;

D3_SHADOW_MAP_TEX* d3_LoadTexture(char* name, D3_SHADOW_MAP_COLOR style, unsigned int flags, unsigned int control);
void d3_LoadTextureSurface(D3_SHADOW_MAP_TEX* texture, int selector);
int d3_AcquireCachedShadowTexture(int a, char b, unsigned int key, unsigned int stamp, int unused);
void d3_TransformPoint(char* object, float* in, float* out);
void d3_TransformDirection(char* node, float* in, float* out);
int CompareVector3WithinTolerance(float* a, float* b, float eps);
void d3_RenderObjectShadowMap(
	char* a0,
	char* p2,
	char* p1,
	char* a2,
	float* va,
	float* vb,
	char* a1,
	D3_SHADOW_MAP_ITEM* rec
);
char d3_SubmitShadowDecal(D3_SHADOW_MAP_ITEM* rec, int floor);
/* ADDRESS: GOLD 0x0045c610 */
char d3_UpdateNodeShadowMap(D3_SHADOW_MAP_NODE* node, D3_SHADOW_MAP_NODE* other, char* a2)
{
	D3_SHADOW_MAP_MASTER* m;
	D3_SHADOW_MAP_ITEM* rec;
	D3_SHADOW_MAP_SUB* q;
	float tol;
	char* p1;
	float va[4];
	float vb[4];
	float vc[4];
	unsigned char b;
	int i;
	int r;

	rec = 0;
	if (d3_ShadowTextureSize != 0 && node->f218 < 5 && (node->flags & NODE_CASTS_SHADOW) != 0 && node->p1ec != 0 &&
		(other->flags & NODE_CASTS_SHADOW) != 0 &&
		((D3_SHADOW_MAP_NODE*) g_633448)->p1ec->f100 < g_633dc4 * 2 - 2 &&
		other->f94 != dbl_0_0) {
		m = node->p1ec;
		i = 0;
		do {
			if (m->items[i].f0 != 0 && m->items[i].f8 == (char*) other) {
				rec = &m->items[i];
				break;
			}
		} while (++i < 4);
		if (i == 4) {
			i = 0;
			do {
				if (m->items[i].f0 == 0) {
					goto alloc;
				}
			} while (++i < 4);
			return 0;
		alloc:
			rec = &m->items[i];
			rec->f8 = (char*) other;
			rec->f10 = 0;
			rec->f14 = 0;
			rec->f18 = 0;
			rec->f70 = -1;
			rec->f98 = ((node->flags >> NODE_SHADOW_DECAL_SHIFT) & 1);
			rec->f1c = 0;
			rec->f20 = 0;
			rec->f24 = 0;
			if (rec->f98 != 0) {
				D3_SHADOW_MAP_COLOR c;
				D3_SHADOW_MAP_TEX* t;

				memset(&c, 0, sizeof(c));
				c.a = 0x7f;
				c.c1 = 1;
				t = d3_LoadTexture("Schatten", c, 0, 0);
				rec->f0 = t;
				if (t != 0 && t->f50 == 0) {
					d3_LoadTextureSurface(t, 0);
				}
			}
			else {
				D3_SHADOW_MAP_ENT* e;
				unsigned int lim;
				unsigned int off;
				float v;

				q = node->p1cc;
				lim = d3_ShadowTextureSize;
				e = q->p318;
				if (e != 0 && *(char*) &d3_ShadowMapEnabled != 0) {
					v = *(float*) ((char*) e + 0x1d8);
					off = 0;
					do {
						if (v < *(float*) ((int) &d3_ShadowSizeThresholds + off)) {
							break;
						}
						off += 4;
						lim += lim;
					} while (off < 8);
					if (lim >= d3_ShadowMaxTextureSize) {
						lim = d3_ShadowMaxTextureSize;
					}
				}
				rec->f0 = (D3_SHADOW_MAP_TEX*) d3_AcquireCachedShadowTexture(
					(int) rec,
					*(char*) &d3_ShadowFormatFlag,
					lim,
					(unsigned int) d3_CurrentTick,
					(int) &rec->fc
				);
			}
		}
		if (rec == 0) {
			goto end;
		}
		if (rec->f0 == 0) {
			goto end;
		}
		if (rec->fc != 0) {
			*(int*) (rec->fc + 8) = d3_CurrentTick;
		}
		m = node->p1ec;
		p1 = (char*) node->p1cc;
		q = (D3_SHADOW_MAP_SUB*) p1;
		if (m->f11f4 > 0 && m->f11f0 > 0) {
			p1 = m->shadow_mesh;
		}
		d3_TransformPoint((char*) other, (float*) ((char*) other + 0x4c), vb);
		if ((other->flags & NODE_DIRECTIONAL_LIGHT) != 0) {
			tol = 0.01f;
			d3_TransformDirection((char*) other, d3_UnitAxisVectors, va);
		}
		else {
			tol = 1.0f;
			d3_TransformPoint((char*) node, (float*) ((char*) node + 0x4c), vc);
			va[0] = vc[0] - vb[0];
			va[1] = vc[1] - vb[1];
			va[2] = vc[2] - vb[2];
		}
		r = CompareVector3WithinTolerance(va, (float*) &rec->f1c, tol);
		b = (r != 0 && q->f4a0 == 0) ? 0 : 1;
		if (a2 != 0) {
			unsigned char mx;
			unsigned char cv;
			int x;
			int y;

			if (b != 0) {
				goto submit;
			}
			if (rec->f70 == -1) {
				goto unchanged;
			}
			if (rec->f98 != 0) {
				goto unchanged;
			}
			mx = 0;
			for (y = rec->f70; y <= rec->f78; y++) {
				for (x = rec->f74; x <= rec->f7c; x++) {
					cv = *(unsigned char*) (a2 + GRID_CELL_LEVEL + (y * 8 + x) * GRID_CELL_STRIDE);
					mx = (mx > cv) ? mx : cv;
				}
			}
			if (mx == 0) {
				goto end;
			}
			if (mx == rec->f18) {
				goto unchanged;
			}
		}
		else {
			if (b == 0) {
				goto unchanged;
			}
		}
	submit:
		d3_RenderObjectShadowMap((char*) node, (char*) q, p1, a2, va, vb, (char*) other, rec);
	unchanged:
		if (d3_SubmitShadowDecal(rec, d3_CurrentFloor)) {
			((D3_SHADOW_MAP_NODE*) g_633448)->f210 |= 4;
		}
	}
end:
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_ShadowSizeThresholds[];
extern unsigned int d3_ShadowMaxTextureSize;
extern char d3_ShadowMapEnabled[];
extern char d3_ShadowFormatFlag[];
extern char dbl_0_0[];
extern char d3_UnitAxisVectors[];
typedef struct D3_SHADOW_MAP_ITEM D3_SHADOW_MAP_ITEM;
typedef struct D3_SHADOW_MAP_MASTER D3_SHADOW_MAP_MASTER;
typedef struct D3_SHADOW_MAP_NODE D3_SHADOW_MAP_NODE;
typedef struct D3_SHADOW_MAP_SUB D3_SHADOW_MAP_SUB;
typedef struct D3_SHADOW_MAP_ENT D3_SHADOW_MAP_ENT;
typedef struct D3_SHADOW_MAP_TEX D3_SHADOW_MAP_TEX;

#if defined(REBREW_GOLD)
struct D3_SHADOW_MAP_TEX {
	char name[0x60];
	int f50;
};
#else
/* SIZE 0x70 */
struct D3_SHADOW_MAP_TEX {
	char name[0x50];
	int f50;
};
#endif

struct D3_SHADOW_MAP_ENT {
	char pad000[0x1d8];
	int f1d8;
};

#if defined(REBREW_GOLD)
struct D3_SHADOW_MAP_SUB {
	char pad000[0x10];
	D3_SHADOW_MAP_ENT* p318;
	char pad14[0x194 - 0x14];
	unsigned char f4a0;
};

/* SIZE 0x80 */
struct D3_SHADOW_MAP_ITEM {
	D3_SHADOW_MAP_TEX* f0;
	char* f8;
	char* fc;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	char pad24[0x6c - 0x24];
	int f70;
	int f74;
	int f78;
	int f7c;
	unsigned char f98;
	char pad7d[0x80 - 0x7d];
};

struct D3_SHADOW_MAP_MASTER {
	char pad000[0x100];
	unsigned int f100;
	char pad104[0x5bc - 0x104];
	char shadow_mesh[0x5c4 - 0x5bc];
	int f11f0;
	int f11f4;
	char pad5cc[0x754 - 0x5cc];
	D3_SHADOW_MAP_ITEM items[4];
};

/* SIZE 0x21c */
struct D3_SHADOW_MAP_NODE {
	char pad000[0x94];
	float f94;
	char pad098[0x1cc - 0x98];
	D3_SHADOW_MAP_SUB* p1cc;
	char pad1d0[0x1ec - 0x1d0];
	D3_SHADOW_MAP_MASTER* p1ec;
	char pad1f0[0x210 - 0x1f0];
	unsigned char f210;
	unsigned char flags;
	char pad212[0x218 - 0x212];
	int f218;
};

#define NODE_CASTS_SHADOW 4
#define NODE_SHADOW_DECAL_SHIFT 3
#define NODE_DIRECTIONAL_LIGHT 0x10
#define GRID_CELL_STRIDE 100
#define GRID_CELL_LEVEL 0x13e
#else
/* SIZE 0x4a4 */
struct D3_SHADOW_MAP_SUB {
	char pad000[0x318];
	D3_SHADOW_MAP_ENT* p318;
	char pad31c[0x4a0 - 0x31c];
	unsigned char f4a0;
};

/* SIZE 0x9c */
struct D3_SHADOW_MAP_ITEM {
	D3_SHADOW_MAP_TEX* f0;
	int f4;
	char* f8;
	char* fc;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	char pad28[0x70 - 0x28];
	int f70;
	int f74;
	int f78;
	int f7c;
	char pad80[0x98 - 0x80];
	unsigned char f98;
	char pad99[0x9c - 0x99];
};

struct D3_SHADOW_MAP_MASTER {
	char pad000[0xee0];
	char shadow_mesh[0x11f0 - 0xee0];
	int f11f0;
	int f11f4;
	char pad11f8[0x1384 - 0x11f8];
	D3_SHADOW_MAP_ITEM items[4];
};

/* SIZE 0x21c */
struct D3_SHADOW_MAP_NODE {
	char pad000[0x94];
	float f94;
	char pad098[0x1cc - 0x98];
	D3_SHADOW_MAP_SUB* p1cc;
	char pad1d0[0x1ec - 0x1d0];
	D3_SHADOW_MAP_MASTER* p1ec;
	char pad1f0[0x215 - 0x1f0];
	unsigned char flags;
	char pad216[2];
	int f218;
};

#define NODE_CASTS_SHADOW 1
#define NODE_SHADOW_DECAL_SHIFT 1
#define NODE_DIRECTIONAL_LIGHT 4
#define GRID_CELL_STRIDE 500
#define GRID_CELL_LEVEL 0x28e
#endif

typedef struct D3_SHADOW_MAP_COLOR {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_SHADOW_MAP_COLOR;

void d3_TransformPoint(char* object, float* in, float* out);
void d3_TransformDirection(char* node, float* in, float* out);
#if defined(REBREW_GOLD)
D3_SHADOW_MAP_TEX* d3_LoadTexture(char* name, D3_SHADOW_MAP_COLOR style, unsigned int flags, unsigned int control);
void d3_LoadTextureSurface(D3_SHADOW_MAP_TEX* texture, int selector);
void d3_RenderObjectShadowMap(
	char* a0,
	char* p2,
	char* p1,
	char* a2,
	float* va,
	float* vb,
	char* a1,
	D3_SHADOW_MAP_ITEM* rec
);
char d3_SubmitShadowDecal(D3_SHADOW_MAP_ITEM* rec, int floor);
extern unsigned int g_633dc4;
extern char* g_633448;
#else
D3_SHADOW_MAP_TEX* d3_LoadOrReuseTexture(
	char* name,
	D3_SHADOW_MAP_COLOR style,
	unsigned int flags,
	unsigned int control
);
void d3_LoadTextureSurfaceTl(D3_SHADOW_MAP_TEX* texture);
int d3_RenderProjectedShadow(
	char* a0,
	char* p2,
	char* p1,
	char* a2,
	float* va,
	float* vb,
	char* a1,
	D3_SHADOW_MAP_ITEM* rec,
	char* a3
);
int d3_SubmitShadowPatch(D3_SHADOW_MAP_ITEM* rec, unsigned int map);
#endif

#include <string.h>

/* ADDRESS: GOLDTL 0x00457290 */
/* ADDRESS: GOLDDETL 0x0044ca50 */
char d3_UpdateNodeShadowMap(D3_SHADOW_MAP_NODE* node, D3_SHADOW_MAP_NODE* other, char* a2, char* a3)
{
	D3_SHADOW_MAP_MASTER* m;
	D3_SHADOW_MAP_ITEM* rec;
	D3_SHADOW_MAP_SUB* q;
	float tol;
	char* p1;
	float va[4];
	float vb[4];
	float vc[4];
	unsigned char b;
	int i;
	int r;

	rec = 0;
	if (*(int*) &d3_ShadowTextureSize != 0 && node->f218 < 5 && (node->flags & NODE_CASTS_SHADOW) != 0 && node->p1ec != 0 &&
		(other->flags & NODE_CASTS_SHADOW) != 0 &&
#if defined(REBREW_GOLD)
		((D3_SHADOW_MAP_NODE*) g_633448)->p1ec->f100 < g_633dc4 * 2 - 2 &&
#endif
		other->f94 != *(double*) &dbl_0_0) {
		m = node->p1ec;
		i = 0;
		do {
			if (m->items[i].f0 != 0 && m->items[i].f8 == (char*) other) {
				rec = &m->items[i];
				break;
			}
		} while (++i < 4);
		if (i == 4) {
			i = 0;
			do {
				if (m->items[i].f0 == 0) {
					goto alloc;
				}
			} while (++i < 4);
			return 0;
		alloc:
			rec = &m->items[i];
			rec->f8 = (char*) other;
			rec->f10 = 0;
			rec->f14 = 0;
			rec->f18 = 0;
			rec->f70 = -1;
			rec->f98 = ((node->flags >> NODE_SHADOW_DECAL_SHIFT) & 1);
			rec->f1c = 0;
			rec->f20 = 0;
			rec->f24 = 0;
			if (rec->f98 != 0) {
				D3_SHADOW_MAP_COLOR c;
				D3_SHADOW_MAP_TEX* t;

				memset(&c, 0, sizeof(c));
				c.a = 0x7f;
				c.c1 = 1;
#if defined(REBREW_GOLD)
				t = d3_LoadTexture("Schatten", c, 0, 0);
				rec->f0 = t;
				if (t != 0 && t->f50 == 0) {
					d3_LoadTextureSurface(t, 0);
				}
#else
				t = d3_LoadOrReuseTexture("Schatten", c, 0, 0);
				rec->f0 = t;
				if (t != 0 && t->f50 == 0) {
					d3_LoadTextureSurfaceTl(t);
				}
#endif
			}
			else {
				D3_SHADOW_MAP_ENT* e;
				unsigned int lim;
				unsigned int off;
				float v;

				q = node->p1cc;
				lim = *(unsigned int*) ((int) &d3_ShadowTextureSize);
				e = q->p318;
				if (e != 0 && *(char*) &d3_ShadowMapEnabled != 0) {
					v = *(float*) ((char*) e + 0x1d8);
					off = 0;
					do {
						if (v < *(float*) ((int) &d3_ShadowSizeThresholds + off)) {
							break;
						}
						off += 4;
						lim += lim;
					} while (off < 8);
					if (lim >= *&d3_ShadowMaxTextureSize) {
						lim = *&d3_ShadowMaxTextureSize;
					}
				}
				rec->f0 = (D3_SHADOW_MAP_TEX*) d3_AcquireCachedShadowTexture(
					(int) rec,
					*(char*) &d3_ShadowFormatFlag,
					lim,
					*(unsigned int*) ((int) &d3_CurrentTick),
					(int) &rec->fc
				);
			}
		}
		if (rec == 0) {
			goto end;
		}
		if (rec->f0 == 0) {
			goto end;
		}
#if !defined(REBREW_GOLD)
		if (rec->f0->f50 == 0) {
			goto end;
		}
#endif
		if (rec->fc != 0) {
			*(int*) (rec->fc + 8) = *&d3_CurrentTick;
		}
		m = node->p1ec;
		p1 = (char*) node->p1cc;
		q = (D3_SHADOW_MAP_SUB*) p1;
		if (m->f11f4 > 0 && m->f11f0 > 0) {
			p1 = m->shadow_mesh;
		}
		d3_TransformPoint((char*) other, (float*) ((char*) other + 0x4c), vb);
		if ((other->flags & NODE_DIRECTIONAL_LIGHT) != 0) {
			tol = 0.01f;
			d3_TransformDirection((char*) other, (float*) &d3_UnitAxisVectors, va);
		}
		else {
			tol = 1.0f;
			d3_TransformPoint((char*) node, (float*) ((char*) node + 0x4c), vc);
			va[0] = vc[0] - vb[0];
			va[1] = vc[1] - vb[1];
			va[2] = vc[2] - vb[2];
		}
		r = CompareVector3WithinTolerance(va, (float*) &rec->f1c, tol);
		b = (r != 0 && q->f4a0 == 0) ? 0 : 1;
		if (a2 != 0) {
			unsigned char mx;
			unsigned char cv;
			int x;
			int y;

			if (b != 0) {
				goto submit;
			}
			if (rec->f70 == -1) {
				goto unchanged;
			}
			if (rec->f98 != 0) {
				goto unchanged;
			}
			mx = 0;
			for (y = rec->f70; y <= rec->f78; y++) {
				for (x = rec->f74; x <= rec->f7c; x++) {
					cv = *(unsigned char*) (a2 + GRID_CELL_LEVEL + (y * 8 + x) * GRID_CELL_STRIDE);
					if (mx <= cv) {
						mx = cv;
					}
				}
			}
			if (mx == 0) {
				goto end;
			}
			if (mx == rec->f18) {
				goto unchanged;
			}
		}
		else {
			if (b == 0) {
				goto unchanged;
			}
		}
	submit:
#if defined(REBREW_GOLD)
		d3_RenderObjectShadowMap((char*) node, (char*) q, p1, a2, va, vb, (char*) other, rec);
	unchanged:
		/* Gold submits the decal even when the shadow map was not re-rendered. */
		if (d3_SubmitShadowDecal(rec, d3_CurrentFloor)) {
			((D3_SHADOW_MAP_NODE*) g_633448)->f210 |= 4;
		}
#else
		d3_RenderProjectedShadow((char*) node, (char*) q, p1, a2, va, vb, (char*) other, rec, a3);
		d3_SubmitShadowPatch(rec, *(unsigned int*) ((int) &d3_CurrentTick + 0x2f8));
	unchanged:;
#endif
	}
end:
	return 0;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
#endif
