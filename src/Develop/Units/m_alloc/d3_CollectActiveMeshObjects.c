

// SIZE 0x8
#include "Develop/Units/d3/d3_quadtree_record.h"
typedef struct Link {
	char* e;
	struct Link* next;
} Link;

extern char g_6b89a4[];

void* __cdecl m_PoolAlloc(void*, int, int);

/* ADDRESS: GOLDDE 0x00449e70 */
char __cdecl d3_CollectActiveMeshObjects(char* e, char* ctx)
{
	char* d;
	Link* n;

	d = *(char**) (e + 0x1ec);
	if (d != 0 && *(int*) (d + 0x40c) != 0 && (e[0x217] & 1) != 0) {
		(((D3_QUADTREE_RECORD*) ctx)->f_30)++;
		n = m_PoolAlloc(g_6b89a4, 8, 0x80);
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
