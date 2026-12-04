#include "Develop/DieGildeAddOn/game/spiel.h"



#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;
extern float g_66414c;
extern char g_67eb84[];


void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
int __cdecl gm_GetTypeProductValue(int k);
void __cdecl cm_RequestMoveCredits(int a, int b, char c, int n);
void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDDE 0x0048f2d0 */
int __cdecl ai_RunUpgradeZunft(char* a1, char* a2, char* a3)
{
	OBJECT_INSTANCE* resolved;
	char* other;
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;

	if (*a2 == 1 && *a3 == 0x12 && *(unsigned int*) (a3 + 8) > 0) {
		gm_ResolveEntityById(0, (void**) (&resolved), 0, *(int*) (a2 + 4));
		if (resolved == 0) {
			return 0;
		}
		cm_RequestMoveCredits(resolved->entity_id.s32, *(int*) (a1 + 4), (*(char*)&gm_ActiveTownIndex), *(int*) (a3 + 8));
		return 0x39;
	}
	if (*a2 == 4 && *a3 == 1) {
		gm_ResolveEntityById((void**) (&other), 0, 0, *(int*) (a2 + 0xc));
		if (other == 0) {
			return 0;
		}
		gm_ResolveEntityById(0, (void**) (&resolved), 0, *(int*) (a3 + 4));
		if (resolved == 0) {
			return 0;
		}
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		msg_record->f_8.s32 = *(int*) (a1 + 4);
		msg_record->f_c = *(int*) (a2 + 0xc);
		msg_record->f_28 = (*(int*)&gm_GameTime);
		msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
		msg[0x36] = 1;
		msg_record->f_30 = gm_GameTimeSliceDword;
		msg_record->f_34.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (a2 + 0xc);
		cm_SendLogAction(g_67eb84);
		cm_RequestMoveCredits(-1, resolved->entity_id.s32, (*(char*)&gm_ActiveTownIndex), (gm_GetTypeProductValue(*(int*) (a2 + 4)) * 0.3f));
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd(g_67eb84);
		return 0x39;
	}
	return 0;
}
