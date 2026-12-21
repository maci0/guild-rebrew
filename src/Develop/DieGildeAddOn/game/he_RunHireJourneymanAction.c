#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

void he_FreeAction(char*);
char* cm_GetCommandResult(int);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);

/* ADDRESS: GOLDDETL 0x005365f0 */
/* ADDRESS: GOLDDE 0x00547f90 */
void he_RunHireJourneymanAction(char* action)
{
	int target_id;
	int caller_id;
	char buf[0x200];
	char* journeyman;
	int role_str;

	caller_id = 0;
	target_id = 0;
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 4, 0);
	gm_ResolveEntityById((void**) (&target_id), 0, 0, ((HE_ACTION_RECORD*) action)->f_b0);
	gm_ResolveEntityById(0, 0, (void**) (&caller_id), ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (((HE_ACTION_RECORD*) action)->action_state == -2 || target_id == 0) {
		he_FreeAction(action);
	}
	if (((HE_ACTION_RECORD*) action)->action_state == 0 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) action)->f_bc) != 0) {
		journeyman = cm_GetCommandResult(((HE_ACTION_RECORD*) action)->f_bc);
		if (journeyman != 0) {
			role_str = (journeyman[9] != 0 ? 0x230 : 0x20d) + *(unsigned char*) (journeyman + 0x165);
			ch_StartMovement(
				*(int*) (journeyman + 4),
				((HE_ACTION_RECORD*) action)->f_b0,
				((HE_ACTION_RECORD*) action)->f_b4.s32,
				0,
				0,
				"RndGeselle"
			);
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (action + 0xb8),
				*(unsigned short*) journeyman,
				role_str,
				target_id
			);
			he_MessageBoxQuickjump(
				((HE_ACTION_RECORD*) action)->f_ac.s32,
				((HE_ACTION_RECORD*) action)->f_ac.s32,
				buf,
				0,
				0x5ec,
				((HE_ACTION_RECORD*) action)->f_b0,
				((HE_ACTION_RECORD*) action)->f_b4.s32,
				0,
				"_NACHRICHTEN_HS_00"
			);
		}
		he_FreeAction(action);
	}
}
