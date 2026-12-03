


#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
extern float g_10092c0[16];
extern char g_67eac4[];

BUILDING_RECORD* __cdecl gm_SearchTable67(int id);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDDE 0x00487f00 */
int __cdecl ai_RunSabotieren(char* actor, char* cmd)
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
	*(int*) (msg + 8) = *(int*) (actor + 4);
	o = *(char**) (actor + 0x170);
	if (o != 0) {
		*(int*) (msg + 0xc) = *(int*) (o + 1);
	} else {
		*(int*) (msg + 0xc) = -1;
	}
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = t->entity_id.s32;
	*(int*) (msg + 0x7c) = *(int*) (cmd + 0x10);
	cm_SendLogAction(g_67eac4);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd(g_67eac4);
	g_10092c0[8] = g_10092c0[0] * *(float*) (cmd + 0x14);
	g_10092c0[10] = g_10092c0[2] * *(float*) (cmd + 0x14);
	g_10092c0[12] = g_10092c0[4] * *(float*) (cmd + 0x14);
	g_10092c0[14] = g_10092c0[6] * *(float*) (cmd + 0x14);
	return 0x17;
}
