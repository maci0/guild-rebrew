/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
extern float g_10092c0[16];
extern char str_sabotage[];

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
	cm_SendLogAction(str_sabotage);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd(str_sabotage);
	g_10092c0[8] = g_10092c0[0] * *(float*) (cmd + 0x14);
	g_10092c0[10] = g_10092c0[2] * *(float*) (cmd + 0x14);
	g_10092c0[12] = g_10092c0[4] * *(float*) (cmd + 0x14);
	g_10092c0[14] = g_10092c0[6] * *(float*) (cmd + 0x14);
	return 0x17;
}
