/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
/* ADDRESS: GOLD 0x004ce170 */
/* ADDRESS: GOLDTL 0x004cef70 */
/* ADDRESS: GOLDDETL 0x004bc4d0 */
/* ADDRESS: GOLDDE 0x004ce170 */
int gm_GetEntityControlMask(int entityIndex, char* entityRecord)
{
	int r;

	r = 0;
	if (*(int*) (entityRecord + 0x16c) == (int) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entityIndex]))) {
		r = 0x800;
	}
	if (*(int*) ((char*) &gm_AllEntitiesControllable) != 0) {
		r = 0x800;
	}
	return r;
}
