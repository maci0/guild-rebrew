#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_record.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
unsigned short* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_HasActiveSpecialObject(void*, int);
unsigned char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
unsigned char* __cdecl gm_AddObjekt(void);
unsigned char* __cdecl gm_FindNextFilteredEntity(void);

unsigned short __cdecl gm_RandomMod(unsigned short);
void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short, int);


/* ADDRESS: GOLD 0x004b86c0 */
/* ADDRESS: GOLDTL 0x004b8a70 */
/* ADDRESS: GOLDDE 0x004a6b20 */
int __cdecl gm_HandleMsg1fDrainHealth(int* request)
{
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	ENTITY_SLOT* rec;
	int n;
	int k;
	int i;
	int found;
	int a;
	int b;

	n = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0)
		return 1;
	if (gm_HasActiveSpecialObject(e, 0x290) != 0)
		return 0x400;
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8; it = gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2)
			ents[n++] = (char*) it;
	}
	if (n == 0)
		return 0x400;
	found = -1;
	chosen = ents[gm_RandomMod(n)];
	for (i = 0; i < 768; i++) {
		rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[i]);
		if (rec->entity_state.u8 != 0xffff && rec->home_building.p == chosen
		    && rec->active.c != 0)
			found = i;
	}
	if (found == -1 || chosen == 0)
		return 0x400;
	if (gm_RandomMod(2) != 0) {
		io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, chosen);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
		a = (e->scale.f32 * 0.25);
		b = (e->scale.f32 * 0.05);
		gm_ApplyEntityHealthDelta(e->entity_index.u16, -(gm_RandomMod(a) + b));
	}
	return 0;
}
