/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

#include "Develop/DieGildeAddOn/command/cutscene_action_ids.h"
/* clang-format on */
int gm_LookupEntityRecordIn32SlotTable(int);
void cut_SyncEntityTransform(ENTITY_SLOT*, float*, float*, int);
void cut_CancelActorActions(void*);

/* ADDRESS: GOLD 0x004cc7b0 */
/* ADDRESS: GOLDTL 0x004cd330 */
/* ADDRESS: GOLDDETL 0x004bab10 */
/* ADDRESS: GOLDDE 0x004cc7b0 */
int cm_ExDispatchCutsceneAction(unsigned char* command, char* result)
{
	char* e;

	if (cut_ActiveCutscene == 0 || *cut_ActiveCutscene != *(int*) (command + 0x10)) {
		return 1;
	}
	e = (char*) gm_LookupEntityRecordIn32SlotTable(*(int*) (command + 0x35));
	switch (command[0x14]) {
	case cm_CUT_START_COMBAT_ATTACK:
		if (e[8] != 0) {
			cut_SyncEntityTransform(
				(ENTITY_SLOT*) e,
				(float*) (command + 0x15),
				(float*) (command + 0x25),
				*(int*) (command + 0x31)
			);
			cut_StartCombatAttack((int*) (command + 0x35));
		}
		break;
	case cm_CUT_CANCEL_ENTITY_ACTION_QUEUE:
		if (e[8] != 0) {
			cut_SyncEntityTransform(
				(ENTITY_SLOT*) e,
				(float*) (command + 0x15),
				(float*) (command + 0x25),
				*(int*) (command + 0x31)
			);
			gm_CancelEntityActionQueue((int*) (command + 0x35));
		}
		break;
	case cm_CUT_QUEUE_HIDE_CHARACTER:
		if (e[8] != 0) {
			cut_QueueHideCharacter((int*) (command + 0x35));
		}
		break;
	case cm_CUT_START_GROUND_COLLECT_ACTION:
		if (e[8] != 0) {
			gm_StartGroundCollectAction((int*) (command + 0x35));
		}
		break;
	case cm_CUT_START_GROUND_PICKUP_ANIMATION:
		if (e[8] != 0) {
			gm_StartGroundPickupAnimation((int*) (command + 0x35));
		}
		break;
	case cm_CUT_CANCEL_ACTOR_ACTIONS:
		cut_CancelActorActions((int*) (command + 0x35));
		break;
	case cm_CUT_UPDATE_CONQUER_FLAG:
		if (e[8] != 0) {
			cut_SyncEntityTransform(
				(ENTITY_SLOT*) e,
				(float*) (command + 0x15),
				(float*) (command + 0x25),
				*(int*) (command + 0x31)
			);
			d3_UpdateConquerFlag((int*) (command + 0x35));
		}
		break;
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 8;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
