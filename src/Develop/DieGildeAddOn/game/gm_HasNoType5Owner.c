/* clang-format off */
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
extern GM_SLOT_TABLE_KIND gm_SlotTableKindView[768];

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, ...);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDTL 0x004b5020 */
/* ADDRESS: GOLDDETL 0x004a3310 */
/* ADDRESS: GOLDDE 0x004b4eb0 */
int gm_HasNoType5Owner(void)
{
	BUILDING_RECORD* entity;
	unsigned short owner_slot;

	for (entity = gm_StartFilteredEntitySearch(1, 6); entity != 0; entity = gm_FindNextFilteredEntity()) {
		owner_slot = entity->slot_index.u16;
		if (owner_slot != 0xffff && gm_SlotTableKindView[owner_slot].kind == 5) {
			return 0;
		}
	}
	return 1;
}
