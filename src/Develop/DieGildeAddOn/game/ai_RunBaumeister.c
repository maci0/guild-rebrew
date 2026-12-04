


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
extern char g_67eb38[];
extern char g_67eb2c[];
extern char* gm_CityEntity;
extern float g_100a0a0;
extern float g_100a0c0[];

OBJECT_INSTANCE* __cdecl gm_FindPublicTreasury(int k);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
int __cdecl gm_GetTypeProductValue(int k);
void __cdecl cm_RequestMoveCredits(int a, int b, char c, int n);
void __cdecl cm_SendCopyEntityData(char* msg);
int __cdecl amt_ExecGebaeudeBauen(char* a1, char* a2, char* a3);

/* ADDRESS: GOLDDE 0x0048cf00 */
int __cdecl ai_RunBaumeister(char* entity, char* a2, char* a3)
{
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;
	char* b;

	b = gm_FindPublicTreasury(1);
	if (b == 0 || (unsigned char) entity[0x166] != 0xa) {
		goto out0;
	}
	if (*a3 == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		msg_record->f_8.s32 = *(int*) (entity + 4);
		msg_record->f_c = *(int*) (a3 + 4);
		msg[0x36] = 1;
		msg_record->f_28 = (*(int*)&gm_GameTime);
		msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
		msg_record->f_30 = gm_GameTimeSliceDword;
		msg_record->f_34.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (a3 + 4);
		cm_SendLogAction(g_67eb38);
		cm_RequestMoveCredits(-1, ((OBJECT_INSTANCE*) b)->entity_id.s32, (*(char*)&gm_ActiveTownIndex), (gm_GetTypeProductValue(*(int*) (a2 + 4)) * 0.3f));
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd(g_67eb38);
		if (*(int*) (a2 + 0x10) > 0 && *(int*) (a2 + 0x10) < 4) {
			g_100a0c0[*(int*) (a2 + 0x10) * 2] = g_100a0a0 + g_100a0a0;
		}
		return 0x2f;
	} else {
		cm_SendLogAction(g_67eb2c);
		if (amt_ExecGebaeudeBauen(gm_CityEntity, a2, a3)) {
			cm_RequestMoveCredits(-1, ((OBJECT_INSTANCE*) b)->entity_id.s32, (*(char*)&gm_ActiveTownIndex), gm_GetTypeProductValue(*(int*) (a2 + 4)));
			cm_SendTraceEnd(g_67eb2c);
			if (*(int*) (a2 + 0x10) > 0 && *(int*) (a2 + 0x10) < 4) {
				g_100a0c0[*(int*) (a2 + 0x10) * 2] = g_100a0a0 + g_100a0a0;
			}
			return 0x2f;
		} else {
			cm_SendTraceEnd(g_67eb2c);
			return 0;
		}
	}
out0:
	return 0;
}
