


#include <string.h>

#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct
{
	int x0;
	int n;
	int x8[16];
	unsigned short x48[16];
	int x68[16];
	int xa8;
	int xac;
	int xb0;
	char* xb4;
} Stats;
// SIZE 0xb8

OBJECT_INSTANCE* __cdecl gm_QueryEntities(int list, int a, int b, ...);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_GetStorageSlotCapacity(char* q, int id);
float __cdecl eval_ObjektPreis2Credits(int id, int n);

/* ADDRESS: GOLDDE 0x004f8bd0 */
int __cdecl gm_CalcEntityInventoryStats(char* e, Stats* s)
{
	char* q;
	OBJECT_INSTANCE* r;

	memset(s, 0, sizeof(Stats));
	q = gm_QueryEntities(*(int*) (e + 0x14), 1, 0, 0x1dd);
	if (q == 0) {
		return 0;
	}
	r = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) q)->children, 1, 5);
	s->x0 = ((OBJECT_INSTANCE*) q)->f_1c.u8[0];
	while (r != 0) {
		s->x68[s->n] = r->f_e;
		s->x8[s->n] = gm_GetStorageSlotCapacity(q, r->type.u16);
		s->xa8 += s->x8[s->n];
		s->xac += r->f_e;
		s->x48[s->n] = r->type.u16;
		s->n++;
		s->xb0 = (eval_ObjektPreis2Credits(r->type.u16, 100) * r->f_e + s->xb0);
		r = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	s->xb4 = q;
	return 1;
}
