#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
char* __cdecl gm_GetGuildHall(int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);

/* ADDRESS: GOLDDE 0x004fa650 */
void __cdecl gm_DebitCityTreasury(int amount)
{
	char* e;
	OBJECT_INSTANCE* r;

	e = gm_GetGuildHall(1);
	r = gm_QueryEntities(((BUILDING_RECORD*) e)->f_5d.s32, 2, 6, 0, 0x115);
	cm_RequestTransferCurrencyNoKill(-1, r->entity_id.s32, (*(char*)&gm_ActiveTownIndex), amount);
}
