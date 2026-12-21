#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_GetCommandStatus(int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00531770 */
/* ADDRESS: GOLDDE 0x00543180 */
void he_HandleAction0x2e(char* u)
{
	char text[0x100];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
			return;
		}
		((HE_ACTION_RECORD*) u)->pending_command_id = -1;
		a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		if (b == 0 || a == 0) {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
		if (((HE_ACTION_RECORD*) u)->action_state != 0) {
			return;
		}
		if (u[0x78] & 2) {
			io_FormatTextBuffer(text, 0x175d, a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, -1, text, 0, 0x5fa, 0);
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
	}
	else {
		he_FreeAction(u);
	}
}
