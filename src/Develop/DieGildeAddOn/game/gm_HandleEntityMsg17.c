#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char gm_EntitySlotTable[];
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int  __cdecl gm_FindEntityCandidatesInRange(void*, int, int*, float, float, unsigned short*);
unsigned short __cdecl gm_RandomMod(int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
void __cdecl io_FormatTextBuffer(void*, int, int, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDE 0x004a5f20 */
int __cdecl gm_HandleEntityMsg17(void* request)
{
	char buf[0x400];
	int d2;
	unsigned short w1;
	ENTITY_SLOT* p;
	ENTITY_SLOT* e;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	d2 = 0x600c01;
	if (gm_FindEntityCandidatesInRange(p, 1, &d2, 33.0f, 100.0f, &w1) == 0) {
		return 0x400;
	}
	e = (void*) ((int) ((char *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[w1]));
	n = 2 * gm_RandomMod(7) + 6;
	cm_RequestCopyEntityData(p->entity_id.s32, e->entity_id.s32, n, 1);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7,
	    e->entity_index.u16, e->entity_index.u16);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf,
	    (unsigned) strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
