


#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;
extern float g_66414c;
extern char g_67eb20[];

OBJECT_INSTANCE* __cdecl gm_FindPublicTreasury(int k);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
int __cdecl gm_GetTypeProductValue(int k);
void __cdecl cm_RequestMoveCredits(int a, int b, char c, int n);
void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDDE 0x0048caf0 */
int __cdecl ai_RunBuergermeisterKerker(char* actor, char* a2, char* target)
{
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;
	char* p;

	p = gm_FindPublicTreasury(1);
	if (p == 0) {
		return 0;
	}
	if (actor[0x166] != 0xf) {
		return 0;
	}
	if (*target != 4 && *(int*) (a2 + 0x10) != 0) {
		return 0;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x1e;
	msg_record->f_8.s32 = *(int*) (actor + 4);
	msg_record->f_c = *(int*) (target + 4);
	msg[0x36] = 1;
	msg_record->f_28 = (*(int*)&gm_GameTime);
	msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	msg_record->f_30 = gm_GameTimeSliceDword;
	msg_record->f_34.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x58) = *(int*) (target + 4);
	cm_SendLogAction(g_67eb20);
	cm_RequestMoveCredits(-1, ((OBJECT_INSTANCE*) p)->entity_id.s32, (*(char*)&gm_ActiveTownIndex), (gm_GetTypeProductValue(*(int*) (a2 + 4)) * 0.3f));
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd(g_67eb20);
	return 0x3c;
}
