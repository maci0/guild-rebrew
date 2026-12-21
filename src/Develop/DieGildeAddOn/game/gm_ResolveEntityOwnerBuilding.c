#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x004f81c0 */
/* ADDRESS: GOLDDE 0x00509ff0 */
short* gm_ResolveEntityOwnerBuilding(short* entity)
{
	BUILDING_RECORD* dynamic_ent;

	gm_ResolveEntityById((void**) (&dynamic_ent), (void**) 0, (void**) &entity, *(int*) (entity + 5));
	if (entity == (short*) 0) {
		if (dynamic_ent != 0 && dynamic_ent->owner_slot_index.u16 != 0xffff) {
			return (short*) (gm_EntitySlotTable + (unsigned int) dynamic_ent->owner_slot_index.u16 * 0x21c);
		}
		entity = (short*) 0;
	}
	return entity;
}
