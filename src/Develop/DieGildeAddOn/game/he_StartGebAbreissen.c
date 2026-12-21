#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, ...);
void cm_RequestChangeBits(int id, int offset, int size, int setMask, int clearMask);

/* ADDRESS: GOLD 0x0055bf70 */
/* ADDRESS: GOLDTL 0x005641b0 */
/* ADDRESS: GOLDDETL 0x0054a360 */
/* ADDRESS: GOLDDE 0x0055bd20 */
void he_StartGebAbreissen(void* event)
{
	BUILDING_RECORD* entity;

	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) event + 0xac));
	if (entity != 0) {
		cm_RequestChangeBits(entity->entity_id.s32, 0x5a, 2, 0x400, 0);
	}
	*(pos14_7f4c00*) ((char*) event + 0x52) = gm_GameTime;
}
