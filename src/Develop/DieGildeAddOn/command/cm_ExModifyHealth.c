#include "Develop/DieGildeAddOn/command/cm_modify_health_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

#include "Develop/DieGildeAddOn/command/command_internal.h"

/* ADDRESS: GOLD 0x004ccaa0 */
/* ADDRESS: GOLDTL 0x004cd620 */
/* ADDRESS: GOLDDETL 0x004bae00 */
/* ADDRESS: GOLDDE 0x004ccaa0 */
int cm_ExModifyHealth(CM_MODIFY_HEALTH_CMD* cmd, char* result)
{
	ENTITY_SLOT* entity_slot;
	int candidate_health;

	entity_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(cmd->entity_id);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (entity_slot == 0) {
		return 1;
	}
	candidate_health = cmd->health_delta + entity_slot->f_194.s32;
	entity_slot->f_194.s32 = MIN(MAX(candidate_health, 0), 0x32);
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
