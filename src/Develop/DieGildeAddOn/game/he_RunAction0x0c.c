#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
char* cm_GetCommandResult(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);

void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00559a00 */
/* ADDRESS: GOLDDE 0x0056b3f0 */
void he_RunAction0x0c(char* u)
{
	char* x;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		if (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_GameTime) > 0) {
			break;
		}
		((HE_ACTION_RECORD*) u)->f_c8.s32 = cm_SendSellObjekt(
			((HE_ACTION_RECORD*) u)->f_ac.s32,
			-1,
			((HE_ACTION_RECORD*) u)->f_b4.s32,
			1,
			gm_ActiveTownIndex,
			0
		);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 1:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_c8.s32) == 0) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_c8.s32) == 2) {
			goto kill;
		}
		x = cm_GetCommandResult(((HE_ACTION_RECORD*) u)->f_c8.s32);
		((HE_ACTION_RECORD*) u)->f_b8 = *(int*) (x + 2);
		((HE_ACTION_RECORD*) u)->f_c0 = 0x20;
		((HE_ACTION_RECORD*) u)->f_c4.s32 = 0;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 2:
		if (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_GameTime) >= 0) {
			break;
		}
		do {
			gm_ResolveEntityById(0, (void**) (&x), 0, ((HE_ACTION_RECORD*) u)->f_b8);
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
			if (((HE_ACTION_RECORD*) u)->f_c4.s32 > ((HE_ACTION_RECORD*) u)->f_c0) {
				d3_BindEntitySceneObject(*(int*) (x + 0x18), x, 1);
				he_FreeAction(u);
				break;
			}
		} while (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_GameTime) < 0);
		break;
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}
