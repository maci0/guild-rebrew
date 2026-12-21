#include <string.h>

/* SIZE 0xf8 */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int who;
	char pad5c[0x9c];
};

extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void cm_SendCopyEntityData(struct msg*);
void cm_RequestSetEntityLevel(int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x0054b140 */
/* ADDRESS: GOLDDE 0x0055cb00 */
void he_RunMeisterpruefungFinish(char* action)
{
	struct msg msg;
	ENTITY_SLOT* entity;

	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case -2:
	case -1:
		he_FreeAction(action);
		break;
	case 0:
		(((HE_ACTION_RECORD*) action)->f_b8)--;
		entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (((HE_ACTION_RECORD*) action)->f_b8 < 0 && entity != 0) {
			if (entity->entity_state.c == 6 || entity->entity_state.c == 7) {
				memset(&msg, 0, sizeof(msg));
				msg.kind = 0x26;
				msg.target = -1;
				msg.code = 9;
				msg.owner = ((HE_ACTION_RECORD*) action)->f_ac.s32;
				msg.when = gm_GameTime;
				msg.who = ((HE_ACTION_RECORD*) action)->f_ac.s32;
				cm_SendCopyEntityData(&msg);
			}
			cm_RequestSetEntityLevel(entity->entity_id.s32, entity->occupation_code.u8 - 1);
			he_FreeAction(action);
		}
		break;
	}
}
