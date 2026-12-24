/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
extern AM_METHOD am_Methods[];

BUILDING_RECORD* gm_SearchTable67(int id);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDDETL 0x00487f00 */
/* ADDRESS: GOLDDE 0x00499a90 */
int ai_RunSabotieren(char* actor, char* cmd)
{
	char msg[0xf8];
	BUILDING_RECORD* t;
	char* o;

	if (*cmd != 4) {
		return 0;
	}
	t = gm_SearchTable67(*(int*) (cmd + 4));
	if (t == 0) {
		return 0;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x19;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	o = *(char**) (actor + 0x170);
	if (o != 0) {
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (o + 1);
	}
	else {
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	}
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = t->entity_id.s32;
	*(int*) (msg + 0x7c) = *(int*) (cmd + 0x10);
	cm_SendLogAction("sabotage");
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd("sabotage");
	am_Methods[am_METHOD_SABOTIEREN].saved_effects[0].value =
		am_Methods[am_METHOD_SABOTIEREN].effects[0].value * *(float*) (cmd + 0x14);
	am_Methods[am_METHOD_SABOTIEREN].saved_effects[1].value =
		am_Methods[am_METHOD_SABOTIEREN].effects[1].value * *(float*) (cmd + 0x14);
	am_Methods[am_METHOD_SABOTIEREN].saved_effects[2].value =
		am_Methods[am_METHOD_SABOTIEREN].effects[2].value * *(float*) (cmd + 0x14);
	am_Methods[am_METHOD_SABOTIEREN].saved_effects[3].value =
		am_Methods[am_METHOD_SABOTIEREN].effects[3].value * *(float*) (cmd + 0x14);
	return 0x17;
}
