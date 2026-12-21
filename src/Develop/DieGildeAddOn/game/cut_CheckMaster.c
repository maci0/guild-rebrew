/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int sprintf(char*, char*, ...);
int cm_RequestSetCutsceneMaster(int*, char*);
void cm_StepCommandQueue(void);

/* ADDRESS: GOLDTL 0x004e63e0 */
/* ADDRESS: GOLDDETL 0x004d2c30 */
/* ADDRESS: GOLDDE 0x004e4a50 */
int cut_CheckMaster(int* event)
{
	int flag;
	char buf[0x80];
	ENTITY_SLOT* e;
	int i;
	int r;

	if (cut_IsParticipant(event[3], (unsigned char*) event) == 0) {
		flag = 1;
		e = gm_LookupEntityRecordById(event[3]);
		sprintf(buf, "cut_CheckMaster(): invalid master for id %i", event[0]);
		for (i = 0; i < 16; i++) {
			if (flag == 0) {
				break;
			}
			if (event[i + 13] != -1) {
				e = gm_LookupEntityRecordById(event[i + 13]);
				if (e != 0 && (e->entity_state.c == 6 || e->entity_state.c == 7)) {
					flag = 0;
				}
			}
		}
		if (e != 0 && e->entity_id.s32 != event[3]) {
			sprintf(buf, "cut_CheckMaster(): new master for id %i => %i", event[0], e->entity_id.s32);
			r = cm_RequestSetCutsceneMaster(event, (char*) e);
			while (cm_GetCommandStatus(r) == 0) {
				cm_StepCommandQueue();
			}
			return 0;
		}
	}
	return 1;
}
