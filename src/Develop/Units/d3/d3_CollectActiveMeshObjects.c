/* SIZE 0x8 */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_quadtree_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct D3_MESH_LINK {
	char* e;
	struct D3_MESH_LINK* next;
} D3_MESH_LINK;

/* Model of the first draw part and the flag of an active object. */
#ifdef REBREW_GOLD
#define DRAW_DATA_MODEL_OFF 0x104
#define OBJECT_ACTIVE_OFF 0x213
#define OBJECT_ACTIVE_FLAG 4
#else
#define DRAW_DATA_MODEL_OFF 0x40c
#define OBJECT_ACTIVE_OFF 0x217
#define OBJECT_ACTIVE_FLAG 1
#endif

/* ADDRESS: GOLD 0x00457c80 */
/* ADDRESS: GOLDTL 0x004545c0 */
/* ADDRESS: GOLDDETL 0x00449e70 */
/* ADDRESS: GOLDDE 0x00457c90 */
char d3_CollectActiveMeshObjects(char* e, char* ctx)
{
	char* d;
	D3_MESH_LINK* n;

	d = *(char**) (e + 0x1ec);
	if (d != 0 && *(int*) (d + DRAW_DATA_MODEL_OFF) != 0 && (e[OBJECT_ACTIVE_OFF] & OBJECT_ACTIVE_FLAG) != 0) {
		(((D3_QUADTREE_RECORD*) ctx)->object_count)++;
		n = m_PoolAlloc(d3_QuadtreeLinkPool, 8, 0x80);
		n->e = e;
		if (*(D3_MESH_LINK**) (ctx + 0x40) != 0) {
			(*(D3_MESH_LINK**) (ctx + 0x40))->next = n;
		}
		else {
			*(D3_MESH_LINK**) (ctx + 0x3c) = n;
		}
		*(D3_MESH_LINK**) (ctx + 0x40) = n;
	}
	return 1;
}
