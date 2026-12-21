#include "Develop/DieGildeAddOn/command/cm_update_residence_decor_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_UpdateResidenceOwnerDecor(unsigned char*);

/* ADDRESS: GOLD 0x004cb850 */
/* ADDRESS: GOLDTL 0x004cc3d0 */
/* ADDRESS: GOLDDETL 0x004b9bb0 */
/* ADDRESS: GOLDDE 0x004cb850 */
int cm_ExUpdateResidenceDecor(CM_UPDATE_RESIDENCE_DECOR_CMD* command, char* result)
{
	ENTITY_SLOT* entity_slot;

	entity_slot = gm_LookupEntityRecordById(command->entity_id);
	if (entity_slot != 0 && entity_slot->current_building.s32 != 0) {
		gm_UpdateResidenceOwnerDecor((unsigned char*) entity_slot->current_building.s32);
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
