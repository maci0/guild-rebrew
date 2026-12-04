


#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;
extern float g_66414c;
extern char g_67e968[];

void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
int __cdecl gm_GetTypeProductValue(int k);
void __cdecl cm_RequestMoveCredits(int a, int b, char c, int n);
void __cdecl cm_SendCopyEntityData(char* msg);
int __cdecl amt_ExecGebaeudeBauen(char* a1, char* a2, char* a3);

/* ADDRESS: GOLDDE 0x0047d970 */
int __cdecl ai_RunSculpture(char* a1, char* a2, char* a3)
{
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;

	if (*a3 == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		msg_record->f_8.s32 = *(int*) (a1 + 4);
		msg_record->f_c = *(int*) (a3 + 4);
		msg[0x36] = 1;
		msg_record->f_28 = (*(int*)&gm_GameTime);
		msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
		msg_record->f_30 = gm_GameTimeSliceDword;
		msg_record->f_34.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (a3 + 4);
		cm_SendLogAction(g_67e968);
		cm_RequestMoveCredits(-1, *(int*) (a1 + 4), (*(char*)&gm_ActiveTownIndex), (gm_GetTypeProductValue(*(int*) (a2 + 4)) * 0.3f));
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd(g_67e968);
		return 0x43;
	}
	return amt_ExecGebaeudeBauen(a1, a2, a3) ? 0x43 : 0;
}
