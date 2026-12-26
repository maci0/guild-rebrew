/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_quadtree_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

#ifdef REBREW_GOLD
/* Model of the first draw part and the flag of an active object. */
#define DRAW_DATA_MODEL_OFF 0x104
#define OBJECT_ACTIVE_OFF 0x213
#define OBJECT_ACTIVE_FLAG 4
#define d3_HAS_CAMERA_TRANSFORM(e) ((e)[0x212] & 0x80)
#else
#define DRAW_DATA_MODEL_OFF 0x40c
#define OBJECT_ACTIVE_OFF 0x217
#define OBJECT_ACTIVE_FLAG 1
#define d3_HAS_CAMERA_TRANSFORM(e) (*(unsigned char*) ((e) + 0x216) & 0x20)
#endif
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Link {
	char* e;
	struct Link* next;
} Link;

typedef struct Box {
	char pad0[0x10];
	float min[3];
	float pad1c;
	float max[3];
} Box;

typedef struct Corner {
	float x;
	float y;
	float z;
	char padc[0x50 - 0xc];
} Corner;
/* SIZE 0x50 */

typedef struct Res {
	unsigned char lo : 6;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} Res;
/* SIZE 0x1 */

typedef struct Cell {
	struct Cell* child[4];
	int pad[8];
	int count;
	int pad2[2];
	Link* head;
	Link* tail;
} Cell;
/* SIZE 0x44 */

Corner d3_TransformedBoundsCorners[8] = {0};
void* d3_QuadtreeNodePool = 0;
void* d3_QuadtreeLinkPool = 0;

void d3_UpdateObjectCameraTransform(char* e, char* cam, int f);
char* d3_ComputeNodeBoundsBox(char* e, int h, char* p);
#ifndef REBREW_GOLD
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
#endif
void d3_SplitQuadtreeNode(unsigned int* node, unsigned int splitLimit, unsigned int depth, unsigned int maxDepth);
Res d3_TestBoxAgainstFrustum(int, char*, char*);

/* ADDRESS: GOLD 0x00457c20 */
/* ADDRESS: GOLDTL 0x00454560 */
/* ADDRESS: GOLDDETL 0x00449e10 */
/* ADDRESS: GOLDDE 0x00457c30 */
void d3_FreeQuadtreeNode(char** n)
{
	char* p;
	char* nx;
	unsigned int i;

	if (n != 0) {
		p = n[0xf];
		while (p != 0) {
			nx = *(char**) (p + 4);
			m_pool_free(&d3_QuadtreeLinkPool, p);
			p = nx;
		}
		for (i = 0; i < 4; i++) {
			if (n[i] != 0) {
				d3_FreeQuadtreeNode((char**) n[i]);
			}
		}
		m_pool_free(&d3_QuadtreeNodePool, n);
	}
}

/* ADDRESS: GOLD 0x00457c80 */
/* ADDRESS: GOLDTL 0x004545c0 */
/* ADDRESS: GOLDDETL 0x00449e70 */
/* ADDRESS: GOLDDE 0x00457c90 */
char d3_CollectActiveMeshObjects(char* e, char* ctx)
{
	char* d;
	Link* n;

	d = *(char**) (e + 0x1ec);
	if (d != 0 && *(int*) (d + DRAW_DATA_MODEL_OFF) != 0 && (e[OBJECT_ACTIVE_OFF] & OBJECT_ACTIVE_FLAG) != 0) {
		(((D3_QUADTREE_RECORD*) ctx)->object_count)++;
		n = m_PoolAlloc(&d3_QuadtreeLinkPool, 8, 0x80);
		n->e = e;
		if (*(Link**) (ctx + 0x40) != 0) {
			(*(Link**) (ctx + 0x40))->next = n;
		}
		else {
			*(Link**) (ctx + 0x3c) = n;
		}
		*(Link**) (ctx + 0x40) = n;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00449ee0 */
/* ADDRESS: GOLD 0x00457cf0 */
/* ADDRESS: GOLDTL 0x00454630 */
/* ADDRESS: GOLDDE 0x00457d00 */
char* d3_CollectObjectsInBounds(char* src, float* lo, float* hi)
{
	char* ctx;
	Link* l;
	char* d;

	ctx = m_PoolAlloc(&d3_QuadtreeNodePool, 0x48, 0x40);
	for (l = *(Link**) (src + 0x3c); l != 0; l = l->next) {
		d = *(char**) (l->e + 0x1ec);
		if (*(float*) (d + 0x90) <= hi[0] && *(float*) (d + 0xa0) >= lo[0] && *(float*) (d + 0x98) <= hi[2] &&
			*(float*) (d + 0xa8) >= lo[2]) {
			d3_CollectActiveMeshObjects(l->e, ctx);
		}
	}
	if (((D3_QUADTREE_RECORD*) ctx)->object_count == 0) {
		m_pool_free(&d3_QuadtreeNodePool, ctx);
		return 0;
	}
	return ctx;
}

/* ADDRESS: GOLDTL 0x004546e0 */
/* ADDRESS: GOLDDETL 0x00449f90 */
/* ADDRESS: GOLDDE 0x00457db0 */
char d3_ComputeObjectBounds(char* e, float* lo, float* hi)
{
	float* q;
	int i;
	int h;

	if (!d3_HAS_CAMERA_TRANSFORM(e)) {
		d3_UpdateObjectCameraTransform(e, *(char**) &d3_ActiveCamera, 0);
	}
	h = *(int*) (e + 0x1ec);
	q = (float*) d3_ComputeNodeBoundsBox(e, h + 0xf4, (char*) (h + 8));
	if (q != 0) {
		*lo = 1.0e10f;
		lo[1] = 1.0e10f;
		lo[2] = 1.0e10f;
		*hi = -1.0e10f;
		hi[1] = -1.0e10f;
		hi[2] = -1.0e10f;
		for (i = 8; i != 0; i--) {
			*lo = MIN(*lo, q[0]);
			lo[1] = MIN(lo[1], q[1]);
			lo[2] = MIN(lo[2], q[2]);
			*hi = MAX(*hi, q[0]);
			hi[1] = MAX(hi[1], q[1]);
			hi[2] = MAX(hi[2], q[2]);
			q += 20;
		}
		*(float*) (*(int*) (e + 0x1ec) + 0x90) = *lo;
		*(float*) (*(int*) (e + 0x1ec) + 0x94) = lo[1];
		*(float*) (*(int*) (e + 0x1ec) + 0x98) = lo[2];
		*(float*) (*(int*) (e + 0x1ec) + 0xa0) = *hi;
		*(float*) (*(int*) (e + 0x1ec) + 0xa4) = hi[1];
		*(float*) (*(int*) (e + 0x1ec) + 0xa8) = hi[2];
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00454850 */
/* ADDRESS: GOLD 0x00457f10 */
/* ADDRESS: GOLDDETL 0x0044a100 */
/* ADDRESS: GOLDDE 0x00457f20 */
void d3_SplitQuadtreeNode(unsigned int* node, unsigned int splitLimit, unsigned int depth, unsigned int maxDepth)
{
	float hi[4];
	unsigned int* p;
	unsigned int v;
	int first;
	char ok;
	unsigned int i;

#if defined(REBREW_GOLD)
	if ((int) node[0xc] > 0) {
#else
	if (node[0xc] > 0) {
#endif
		*((float*) (node + 4)) = 1.0e10f;
		*((float*) (node + 5)) = 1.0e10f;
		*((float*) (node + 6)) = 1.0e10f;
		*((float*) (node + 8)) = -1.0e10f;
		*((float*) (node + 9)) = -1.0e10f;
		*((float*) (node + 10)) = -1.0e10f;
		if (depth <= 1) {
			float lo[4];
			float hi[4];
			for (p = (unsigned int*) node[0xf]; p != 0; p = (unsigned int*) p[1]) {
				if (d3_ComputeObjectBounds((char*) *p, lo, hi)) {
					*((float*) (node + 4)) = (*((float*) (node + 4)) < lo[0]) ? *((float*) (node + 4)) : lo[0];
					*((float*) (node + 5)) = (*((float*) (node + 5)) < lo[1]) ? *((float*) (node + 5)) : lo[1];
					*((float*) (node + 6)) = (*((float*) (node + 6)) < lo[2]) ? *((float*) (node + 6)) : lo[2];
					*((float*) (node + 8)) = (*((float*) (node + 8)) > hi[0]) ? *((float*) (node + 8)) : hi[0];
					*((float*) (node + 9)) = (*((float*) (node + 9)) > hi[1]) ? *((float*) (node + 9)) : hi[1];
					*((float*) (node + 10)) = (*((float*) (node + 10)) > hi[2]) ? *((float*) (node + 10)) : hi[2];
				}
			}
		}
		else {
			for (p = (unsigned int*) node[0xf]; p != 0; p = (unsigned int*) p[1]) {
				*((float*) (node + 4)) =
					((double) *((float*) (node + 4)) < (double) *((float*) (*(unsigned int*) (*p + 0x1ec) + 0x90)))
						? *((float*) (node + 4))
						: *((float*) (*(unsigned int*) (*p + 0x1ec) + 0x90));
				*((float*) (node + 5)) =
					((double) *((float*) (node + 5)) < (double) *((float*) (*(unsigned int*) (*p + 0x1ec) + 0x94)))
						? *((float*) (node + 5))
						: *((float*) (*(unsigned int*) (*p + 0x1ec) + 0x94));
				*((float*) (node + 6)) =
					((double) *((float*) (node + 6)) < (double) *((float*) (*(unsigned int*) (*p + 0x1ec) + 0x98)))
						? *((float*) (node + 6))
						: *((float*) (*(unsigned int*) (*p + 0x1ec) + 0x98));
				*((float*) (node + 8)) =
					((double) *((float*) (node + 8)) > (double) *((float*) (*(unsigned int*) (*p + 0x1ec) + 0xa0)))
						? *((float*) (node + 8))
						: *((float*) (*(unsigned int*) (*p + 0x1ec) + 0xa0));
				*((float*) (node + 9)) =
					((double) *((float*) (node + 9)) > (double) *((float*) (*(unsigned int*) (*p + 0x1ec) + 0xa4)))
						? *((float*) (node + 9))
						: *((float*) (*(unsigned int*) (*p + 0x1ec) + 0xa4));
				*((float*) (node + 10)) =
					((double) *((float*) (node + 10)) > (double) *((float*) (*(unsigned int*) (*p + 0x1ec) + 0xa8)))
						? *((float*) (node + 10))
						: *((float*) (*(unsigned int*) (*p + 0x1ec) + 0xa8));
			}
		}
	}
	if (depth < maxDepth && node[0xc] > splitLimit) {
		float lo[4];
		float d[4];
		ok = 1;
		d[0] = *((float*) (node + 8)) - *((float*) (node + 4));
		d[2] = *((float*) (node + 10)) - *((float*) (node + 6));
		d[0] *= 0.5f;
		d[2] *= 0.5f;
		first = -1;
		lo[0] = *((float*) (node + 4));
		lo[2] = *((float*) (node + 6));
		hi[0] = d[0] + *((float*) (node + 4));
		hi[2] = d[2] + *((float*) (node + 6));
		node[0] = (unsigned int) d3_CollectObjectsInBounds((char*) node, lo, hi);
		lo[0] = d[0] + *((float*) (node + 4));
		lo[2] = *((float*) (node + 6));
		hi[0] = *((float*) (node + 8));
		hi[2] = d[2] + *((float*) (node + 6));
		node[1] = (unsigned int) d3_CollectObjectsInBounds((char*) node, lo, hi);
		lo[0] = d[0] + *((float*) (node + 4));
		lo[2] = d[2] + *((float*) (node + 6));
		hi[0] = *((float*) (node + 8));
		hi[2] = *((float*) (node + 10));
		node[2] = (unsigned int) d3_CollectObjectsInBounds((char*) node, lo, hi);
		lo[0] = *((float*) (node + 4));
		lo[2] = d[0] + *((float*) (node + 6));
		hi[0] = d[0] + *((float*) (node + 4));
		hi[2] = *((float*) (node + 10));
		node[3] = (unsigned int) d3_CollectObjectsInBounds((char*) node, lo, hi);
		for (i = 0; i < 4; i++) {
			v = node[i];
			if (v != 0) {
				if (first < 0) {
					first = *(int*) (v + 0x30);
				}
				else {
					if (first != *(int*) (v + 0x30)) {
						ok = 0;
					}
				}
			}
		}
		for (i = 0; i < 4; i++) {
			v = node[i];
			if (v != 0) {
				if (ok != 0) {
					d3_FreeQuadtreeNode((char**) v);
					node[i] = 0;
				}
				else {
					d3_SplitQuadtreeNode((unsigned int*) v, splitLimit, depth + 1, maxDepth);
				}
			}
		}
	}
}

/* ADDRESS: GOLD 0x004582c0 */
/* ADDRESS: GOLDTL 0x00454c00 */
/* ADDRESS: GOLDDETL 0x0044a4b0 */
/* ADDRESS: GOLDDE 0x004582d0 */
char* d3_BuildSceneQuadtree(int node, int mask, int split_limit, int max_depth)
{
	char* ctx;
	Link* l;

	ctx = m_PoolAlloc(&d3_QuadtreeNodePool, 0x48, 0x40);
	((D3_QUADTREE_RECORD*) ctx)->scene_object_mask = mask;
	((D3_QUADTREE_RECORD*) ctx)->split_limit = split_limit;
	((D3_QUADTREE_RECORD*) ctx)->max_depth = max_depth;
	d3_VisitSceneObjects(d3_ActiveScene, node, mask, d3_CollectActiveMeshObjects, ctx);
	d3_SplitQuadtreeNode((unsigned int*) ctx, split_limit, 1, max_depth);
	if (((D3_QUADTREE_RECORD*) ctx)->object_count == 0) {
		m_pool_free(&d3_QuadtreeNodePool, ctx);
		return 0;
	}
	for (l = *(Link**) (ctx + 0x3c); l != 0; l = l->next) {
		*(int*) (*(char**) (l->e + 0x1ec) + 0xb0) = -1;
	}
	return ctx;
}

/* ADDRESS: GOLDDETL 0x0044a540 */
/* ADDRESS: GOLDDE 0x00458360 */
Corner* d3_TransformBoundsCorners(Box* b, float* o, float* m)
{
	float x0;
	float y0;
	float z0;
	float d[4];

	x0 = b->min[0] - o[0];
	y0 = b->min[1] - o[1];
	z0 = b->min[2] - o[2];
	d[0] = b->max[0] - o[0];
	d[1] = b->max[1] - o[1];
	d[2] = b->max[2] - o[2];
	d3_TransformedBoundsCorners[0].x = x0 * m[0] + y0 * m[4] + z0 * m[8] + m[12];
	d3_TransformedBoundsCorners[0].y = x0 * m[1] + y0 * m[5] + z0 * m[9] + m[13];
	d3_TransformedBoundsCorners[0].z = x0 * m[2] + y0 * m[6] + z0 * m[10] + m[14];
	d3_TransformedBoundsCorners[1].x = d[0] * m[0] + y0 * m[4] + z0 * m[8];
	d3_TransformedBoundsCorners[1].y = d[0] * m[1] + y0 * m[5] + z0 * m[9];
	d3_TransformedBoundsCorners[1].z = d[0] * m[2] + y0 * m[6] + z0 * m[10];
	d3_TransformedBoundsCorners[2].x = x0 * m[0] + d[1] * m[4] + z0 * m[8];
	d3_TransformedBoundsCorners[2].y = x0 * m[1] + d[1] * m[5] + z0 * m[9];
	d3_TransformedBoundsCorners[2].z = x0 * m[2] + d[1] * m[6] + z0 * m[10];
	d3_TransformedBoundsCorners[3].x = d[0] * m[0] + d[1] * m[4] + z0 * m[8];
	d3_TransformedBoundsCorners[3].y = d[0] * m[1] + d[1] * m[5] + z0 * m[9];
	d3_TransformedBoundsCorners[3].z = d[0] * m[2] + d[1] * m[6] + z0 * m[10];
	d3_TransformedBoundsCorners[4].x = x0 * m[0] + y0 * m[4] + d[2] * m[8];
	d3_TransformedBoundsCorners[4].y = x0 * m[1] + y0 * m[5] + d[2] * m[9];
	d3_TransformedBoundsCorners[4].z = x0 * m[2] + y0 * m[6] + d[2] * m[10];
	d3_TransformedBoundsCorners[5].x = d[0] * m[0] + y0 * m[4] + d[2] * m[8];
	d3_TransformedBoundsCorners[5].y = d[0] * m[1] + y0 * m[5] + d[2] * m[9];
	d3_TransformedBoundsCorners[5].z = d[0] * m[2] + y0 * m[6] + d[2] * m[10];
	d3_TransformedBoundsCorners[6].x = x0 * m[0] + d[1] * m[4] + d[2] * m[8];
	d3_TransformedBoundsCorners[6].y = x0 * m[1] + d[1] * m[5] + d[2] * m[9];
	d3_TransformedBoundsCorners[6].z = x0 * m[2] + d[1] * m[6] + d[2] * m[10];
	d3_TransformedBoundsCorners[7].x = d[0] * m[0] + d[1] * m[4] + d[2] * m[8];
	d3_TransformedBoundsCorners[7].y = d[0] * m[1] + d[1] * m[5] + d[2] * m[9];
	d3_TransformedBoundsCorners[7].z = d[0] * m[2] + d[1] * m[6] + d[2] * m[10];
	return d3_TransformedBoundsCorners;
}

/* ADDRESS: GOLDDETL 0x0044a830 */
/* ADDRESS: GOLDDE 0x00458650 */
void d3_UpdateFrustumCellVisibility(Cell* c, char* e, int v)
{
	Res r;
	Link* l;
	unsigned int i;
	int t;

	if (c == 0) {
		return;
	}
	t = (int) d3_TransformBoundsCorners((Box*) c, (float*) (e + 0x4c), (float*) (e + 0x18c));
	r = d3_TestBoxAgainstFrustum(t, 0, 0);
	if (r.b6) {
		for (l = c->head; l != 0; l = l->next) {
			if (*(char**) (l->e + 0x1ec) != 0) {
				*(int*) (*(char**) (l->e + 0x1ec) + 0xb0) = v;
			}
		}
	}
	else if (r.lo) {
		for (i = 0; i < 4; i++) {
			if (c->child[i] != 0) {
				d3_UpdateFrustumCellVisibility(c->child[i], e, v);
			}
		}
	}
}

/* ADDRESS: GOLD 0x004586c0 */
/* ADDRESS: GOLDDE 0x004586d0 */
/* ADDRESS: GOLDDETL 0x0044a8b0 */
char d3_RemoveObjectFromCellTree(char* e, Cell* c)
{
	Link* l;
	Link* prev;
	unsigned int i;
	Cell* ch;

	prev = 0;
	for (l = c->head; l != 0; l = l->next) {
		if (l->e == e) {
			break;
		}
		prev = l;
	}
	if (l == 0) {
		return 1;
	}
	if (prev != 0) {
		prev->next = l->next;
	}
	else {
		c->head = l->next;
	}
	if (c->tail == l) {
		c->tail = prev;
	}
	c->count--;
	m_pool_free(&d3_QuadtreeLinkPool, l);
	for (i = 0; i < 4; i++) {
		ch = c->child[i];
		if (ch != 0) {
			d3_RemoveObjectFromCellTree(e, ch);
			if (ch->count == 0) {
				m_pool_free(&d3_QuadtreeNodePool, ch);
				c->child[i] = 0;
			}
		}
	}
#ifdef REBREW_GOLD
	e[0x213] &= ~4;
#else
	e[0x217] &= ~1;
#endif
	return 1;
}

/* ADDRESS: GOLDDETL 0x0044a960 */
/* ADDRESS: GOLDDE 0x00458780 */
void d3_RemoveSubTreeFromCellTree(int node, int* cellTree)
{
	if (cellTree == 0) {
		return;
	}
	if (node == 0) {
		return;
	}
	d3_VisitSceneObjects(d3_ActiveScene, node, cellTree[0x44 / 4] | 0x280, d3_RemoveObjectFromCellTree, cellTree);
}

/* ADDRESS: GOLD 0x004587a0 */
/* ADDRESS: GOLDTL 0x004550e0 */
/* ADDRESS: GOLDDETL 0x0044a990 */
/* ADDRESS: GOLDDE 0x004587b0 */
void d3_PopulateQuadtreeNode(int node, int* n)
{
	int i;

	if (n != 0) {
		for (i = 0; i < 4; i++) {
			d3_FreeQuadtreeNode((char**) n[i]);
		}
		d3_VisitSceneObjects(d3_ActiveScene, node, n[0x11] | 0x200, d3_CollectActiveMeshObjects, n);
		d3_SplitQuadtreeNode((unsigned int*) n, n[0xd], 1, n[0xe]);
	}
}
