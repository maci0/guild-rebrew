


// SIZE 0x8
#include "Develop/Units/d3/d3_quadtree_record.h"
typedef struct Link {
	char* e;
	struct Link* next;
} Link;

extern char g_6b89a0[];

void* __cdecl m_PoolAlloc(void*, int, int);
void __cdecl m_pool_free(void*, void*);
char __cdecl d3_CollectActiveMeshObjects(char*, char*);

/* ADDRESS: GOLDDE 0x00449ee0 */
char* __cdecl d3_CollectObjectsInBounds(char* src, float* lo, float* hi)
{
	char* ctx;
	Link* l;
	char* d;

	ctx = m_PoolAlloc(g_6b89a0, 0x48, 0x40);
	for (l = *(Link**) (src + 0x3c); l != 0; l = l->next) {
		d = *(char**) (l->e + 0x1ec);
		if (*(float*) (d + 0x90) <= hi[0] && *(float*) (d + 0xa0) >= lo[0] && *(float*) (d + 0x98) <= hi[2] && *(float*) (d + 0xa8) >= lo[2]) {
			d3_CollectActiveMeshObjects(l->e, ctx);
		}
	}
	if (((D3_QUADTREE_RECORD*) ctx)->f_30 == 0) {
		m_pool_free(g_6b89a0, ctx);
		return 0;
	}
	return ctx;
}
