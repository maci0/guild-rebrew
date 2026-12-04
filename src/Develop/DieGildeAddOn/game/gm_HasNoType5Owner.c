#include "Develop/DieGildeAddOn/game/g_7f4ca2.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
extern Slot7f4ca2 gm_SlotTableKindView[768];

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int arg_count, ...);
char* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);


/* ADDRESS: GOLDTL 0x004b5020 */
/* ADDRESS: GOLDDE 0x004a3310 */
int __cdecl gm_HasNoType5Owner(void)
{
	BUILDING_RECORD* entity;
	unsigned short owner_slot;

	for (entity = gm_StartFilteredEntitySearch(1, 6); entity != 0; entity = gm_FindNextFilteredEntity()) {
		owner_slot = entity->slot_index.u16;
		if (owner_slot != 0xffff && gm_SlotTableKindView[owner_slot].kind == 5)
			return 0;
	}
	return 1;
}
