


#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
unsigned short __cdecl gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
int  __cdecl gm_HasActiveSpecialObject(void*, int);

void __cdecl io_FormatTextBuffer(void*, int, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDE 0x004a5890 */
int __cdecl gm_ApplyOfficePercentCredit(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* entity;
	int amount;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (entity->f_166.c == 0 && entity->grade.c == 0) {
		return 0x400;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	v = gm_RandomMod(4);
	d = (double) v + 1.0;
	amount = (int) (((double) gm_CalcPersonWealth(entity->entity_index.u16) * d) *
	    0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, amount);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, (*(char*)&gm_ActiveTownIndex), amount);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf,
	    (unsigned) strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
