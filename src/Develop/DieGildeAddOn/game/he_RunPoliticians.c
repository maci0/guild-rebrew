/* SIZE 0x10 */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct job {
	int house;
	int item;
	unsigned char f8;
	unsigned char flags;
	char pada[6];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_GetCommandStatus(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int he_ReturnPoliticianFromJob(struct job*);
int cm_SendSetHE(int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x005401f0 */
/* ADDRESS: GOLDDE 0x00551b70 */
void he_RunPoliticians(char* u)
{
	int n;
	int i;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
			return;
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
		n = 0;
		((HE_ACTION_RECORD*) u)->pending_command_id = -1;
		if (((HE_ACTION_RECORD*) u)->f_56.u16 >= 0x11) {
			for (i = 0; i < 10; i++) {
				if (he_ReturnPoliticianFromJob(&((struct job*) (u + 0xac))[i]) == 2) {
					n++;
				}
			}
			if (n == 0) {
				((HE_ACTION_RECORD*) u)->f_56.u16 = n;
				(((HE_ACTION_RECORD*) u)->f_52)++;
			}
			cm_SendSetHE(0, u);
			return;
		}
		for (i = 0; i < 10; i++) {
			if (((struct job*) (u + 0xac))[i].flags & 4) {
				he_ReturnPoliticianFromJob(&((struct job*) (u + 0xac))[i]);
			}
			else {
				gm_SimulatePoliticians(&((struct job*) (u + 0xac))[i]);
			}
			if (((struct job*) (u + 0xac))[i].flags & 1) {
				n++;
			}
		}
		for (i = 0; i < 10; i++) {
			((HE_ACTION_RECORD*) u)->pending_command_id =
				he_TryDispatchNpcAction((char*) &((struct job*) (u + 0xac))[i], n, 0);
			if (((HE_ACTION_RECORD*) u)->pending_command_id != -1) {
				*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
				break;
			}
		}
		cm_SendSetHE(0, u);
	}
	else {
		he_FreeAction(u);
	}
}
