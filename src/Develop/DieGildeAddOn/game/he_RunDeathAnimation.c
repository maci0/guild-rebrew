#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
char* ch_CreateAction(char*, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00554170 */
/* ADDRESS: GOLDDE 0x00565b60 */
void he_RunDeathAnimation(char* u)
{
	char* h;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		if (*(char**) (h + 0x184) != 0 && *(int*) (*(char**) (h + 0x184) + 0x28) != -1) {
			evt_RequestScriptExit(evt_FindScriptById(*(int*) (*(char**) (h + 0x184) + 0x28)));
		}
		((void (*)(char*, int, int, char*)) he_AssignActionSlot)(0, 0, *(unsigned short*) h, 0);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 1:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		if (*(char**) (h + 0x184) == 0 || *(int*) (*(char**) (h + 0x184) + 0x28) == -1) {
			(((HE_ACTION_RECORD*) u)->action_state)++;
		}
		break;
	case 2:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		h[8] = 0;
		((void (*)(char*, int, int, char*)) he_AssignActionSlot)(0, 0, *(unsigned short*) h, 0);
		*(int*) (h + 0x16c) = 0;
		if (*(char**) (h + 0x184) != 0) {
			ch_CancelActionQueue(*(char**) (h + 0x184));
			h = ch_CreateAction(*(char**) (h + 0x184), 0x36, 1);
			strcpy(h + 0xf0, "bewegung/zu_boden_sinken");
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 3:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h != 0 && (u[0x78] & 2) != 0) {
			cm_RequestKillSpieler(*(int*) (h + 4), 1);
		}
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}
