/* SIZE 0x24 */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct {
	int f0;
	int f4;
	int f8;
	char pad[0x14];
	char f20;
	char pad2[3];
} rec24;

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* SIZE 0x7c */
struct req {
	int who;
	char pad4[0x78];
};

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern signed char gm_SelectedMissionIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

void he_FreeAction(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_RequestSysMessage(int, struct req*);

/* ADDRESS: GOLDDETL 0x0055b440 */
/* ADDRESS: GOLDDE 0x0056ce40 */
void he_RunMissionCheck(char* u)
{
	struct req q;
	int i;
	int r;

	if ((*(char*) &gm_SelectedMissionIndex) <= -1) {
		he_FreeAction(u);
		return;
	}
	for (i = 0; i < 128; i++) {
		if (((rec24*) gm_MissionJobs)[i].f0 != 0 &&
			((rec24*) gm_MissionJobs)[i].f4 ==
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id) {
			break;
		}
	}
	if (i >= 128) {
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0x1e, 0);
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		if (((rec24*) gm_MissionJobs)[i].f20 == 0 && (unsigned short) gm_GameTime.b < 0x16 &&
			gm_CheckMissionCondition((struct Cmd*) &((rec24*) gm_MissionJobs)[i]) != 0) {
			((rec24*) gm_MissionJobs)[i].f20 = 1;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			return;
		}
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 10, 0);
		return;
	case 1:
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		if (((rec24*) gm_MissionJobs)[i].f20 == 1 && (unsigned short) gm_GameTime.b < 0x16 &&
			gm_ActiveMissionEntityId == -1) {
			q.who = ((rec24*) gm_MissionJobs)[i].f4;
			((HE_ACTION_RECORD*) u)->f_ac.s32 = cm_RequestSysMessage(8, &q);
			((HE_ACTION_RECORD*) u)->action_state = 2;
			return;
		}
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		((HE_ACTION_RECORD*) u)->action_state = 1;
		return;
	case 2:
		r = cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_ac.s32);
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
		if (r == 0) {
			return;
		}
		if (r == 1) {
			((HE_ACTION_RECORD*) u)->action_state = 0;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
			return;
		}
		((HE_ACTION_RECORD*) u)->action_state = 1;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0x1e, 0);
		return;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}
