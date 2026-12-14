#include "Develop/DieGildeAddOn/command/cm_modify_health_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

#include "Develop/DieGildeAddOn/command/command_internal.h"

/* ADDRESS: GOLD 0x004ccaa0 */
/* ADDRESS: GOLDTL 0x004cd620 */
/* ADDRESS: GOLDDE 0x004bae00 */
int cm_ExModifyHealth(CM_MODIFY_HEALTH_CMD* cmd, char* result)
{
	ENTITY_SLOT* e;
	int v;

	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(cmd->f_10);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (e == 0) {
		return 1;
	}
	v = cmd->f_14 + e->f_194.s32;
	e->f_194.s32 = MIN(MAX(v, 0), 0x32);
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
