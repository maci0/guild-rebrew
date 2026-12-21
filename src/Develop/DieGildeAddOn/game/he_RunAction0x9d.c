/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_GetCommandStatus(int);
char* gm_LookupEntityRecordById(int);
int cm_SendSetHE(int, char*);
void he_FreeAction(char*);
void he_DispatchZigeunerEvent(ENTITY_RECORD*, char*, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x00561bb0 */
/* ADDRESS: GOLDDE 0x00573580 */
void he_RunAction0x9d(char* u)
{
	char* h2;
	ENTITY_RECORD* h;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
			return;
		}
		((HE_ACTION_RECORD*) u)->pending_command_id = -1;
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		h2 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		if (h2 == 0 ||
			(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])->entity_index == 0xffff) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
		h = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house]);
		switch (((HE_ACTION_RECORD*) u)->action_state) {
		case 0:
			he_DispatchZigeunerEvent(h, h2, ((HE_ACTION_RECORD*) u)->f_ac.s32);
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
			((HE_ACTION_RECORD*) u)->f_56.s16 = 6;
			((HE_ACTION_RECORD*) u)->f_58 = gm_RandomMod(4) * 15 + 5;
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(1, u);
			break;
		case 1:
			he_ChargeOrCurseZigeuner(h, ((HE_ACTION_RECORD*) u)->f_ac.s32);
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			break;
		}
	}
	else {
		he_FreeAction(u);
	}
}
