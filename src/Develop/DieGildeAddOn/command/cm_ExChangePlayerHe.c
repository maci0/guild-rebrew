/* clang-format off */
#include "Develop/DieGildeAddOn/command/cm_change_player_he_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* Literal: invalid sp id message for ReportClientMessage. */
extern char str_cm_ExChangePlayerHe_invalid_sp_id[];

/* ADDRESS: GOLD 0x004cb940 */
/* ADDRESS: GOLDTL 0x004cc4c0 */
/* ADDRESS: GOLDDETL 0x004b9ca0 */
/* ADDRESS: GOLDDE 0x004cb940 */
int cm_ExChangePlayerHe(CM_CHANGE_PLAYER_HE_CMD* x, char* out)
{
	ENTITY_SLOT* e;

	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(x->entity_id);
	if (e == 0) {
		ReportClientMessage(str_cm_ExChangePlayerHe_invalid_sp_id);
	}
	if (e->entity_index.u16 != 0xffff) {
		he_AssignActionSlot(
			(struct BUILDING_RECORD*) e->home_building.s32,
			(char*) x->scene_object,
			e->entity_index.u16,
			0
		);
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
