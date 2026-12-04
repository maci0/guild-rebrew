#include "Develop/DieGildeAddOn/game/spiel.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDDE 0x004f81c0 */
short* __cdecl gm_ResolveEntityOwnerBuilding(short* entity)
{
	BUILDING_RECORD* dynamic_ent;

	gm_ResolveEntityById((void**) (&dynamic_ent), (void**) 0, (void**) &entity, *(int*) (entity + 5));
	if (entity == (short*) 0) {
		if (dynamic_ent != 0 && dynamic_ent->filter_25.u16 != 0xffff) {
			return (short*) (gm_EntitySlotTable +
			    (unsigned int) dynamic_ent->filter_25.u16 * 0x21c);
		}
		entity = (short*) 0;
	}
	return entity;
}
