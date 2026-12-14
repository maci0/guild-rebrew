/* SIZE 0x8 */
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_quadtree_record.h"
typedef struct Link {
	char* e;
	struct Link* next;
} Link;

/* ADDRESS: GOLDTL 0x004545c0 */
/* ADDRESS: GOLDDE 0x00449e70 */
char d3_CollectActiveMeshObjects(char* e, char* ctx)
{
	char* d;
	Link* n;

	d = *(char**) (e + 0x1ec);
	if (d != 0 && *(int*) (d + 0x40c) != 0 && (e[0x217] & 1) != 0) {
		(((D3_QUADTREE_RECORD*) ctx)->f_30)++;
		n = m_PoolAlloc(d3_QuadtreeLinkPool, 8, 0x80);
		n->e = e;
		if (*(Link**) (ctx + 0x40) != 0) {
			(*(Link**) (ctx + 0x40))->next = n;
		} else {
			*(Link**) (ctx + 0x3c) = n;
		}
		*(Link**) (ctx + 0x40) = n;
	}
	return 1;
}
