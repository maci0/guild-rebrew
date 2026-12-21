#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_quadtree_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

typedef struct Link {
	char* e;
	struct Link* next;
} Link;

/* ADDRESS: GOLDDETL 0x00449ee0 */
/* ADDRESS: GOLD 0x00457cf0 */
/* ADDRESS: GOLDTL 0x00454630 */
/* ADDRESS: GOLDDE 0x00457d00 */
char* d3_CollectObjectsInBounds(char* src, float* lo, float* hi)
{
	char* ctx;
	Link* l;
	char* d;

	ctx = m_PoolAlloc(d3_QuadtreeNodePool, 0x48, 0x40);
	for (l = *(Link**) (src + 0x3c); l != 0; l = l->next) {
		d = *(char**) (l->e + 0x1ec);
		if (*(float*) (d + 0x90) <= hi[0] && *(float*) (d + 0xa0) >= lo[0] && *(float*) (d + 0x98) <= hi[2] &&
			*(float*) (d + 0xa8) >= lo[2]) {
			d3_CollectActiveMeshObjects(l->e, ctx);
		}
	}
	if (((D3_QUADTREE_RECORD*) ctx)->object_count == 0) {
		m_pool_free(d3_QuadtreeNodePool, ctx);
		return 0;
	}
	return ctx;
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
