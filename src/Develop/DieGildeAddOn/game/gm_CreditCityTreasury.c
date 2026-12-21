#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
char* gm_GetGuildHall(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);

/* ADDRESS: GOLDDETL 0x004fa650 */
/* ADDRESS: GOLDDE 0x0050c4e0 */
void gm_DebitCityTreasury(int amount)
{
	char* e;
	OBJECT_INSTANCE* r;

	e = gm_GetGuildHall(1);
	r = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 0, 0x115);
	cm_RequestTransferCurrencyNoKill(-1, r->entity_id.s32, (*(char*) &gm_ActiveTownIndex), amount);
}
