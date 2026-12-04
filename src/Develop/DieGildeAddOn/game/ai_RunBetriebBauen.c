#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;

char* __cdecl he_StartHandlungSearch(int, int, int);
void __cdecl gm_BuyBuilding(int, int, int, char*, int);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
void __cdecl cm_RequestMoveCredits(int a, int b, char c, int n);
void __cdecl cm_SendCopyEntityData(char* msg);
int __cdecl amt_ExecGebaeudeBauen(char* actor, char* building_spec, char* target_arg);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDE 0x00487700 */
int __cdecl ai_RunBetriebBauen(char* actor, char* building_spec, char* target_arg)
{
	char msg[0xf8];
	char* owner_building;

	if (*building_spec == 4 && *target_arg == 8) {
		owner_building = he_StartHandlungSearch(1, 1, *(int*) (target_arg + 4));
		if (owner_building == 0) {
			return 0;
		}
		gm_BuyBuilding(*(int*) (building_spec + 4), *(int*) (actor + 4), ((HE_ACTION_RECORD*) owner_building)->f_b0, owner_building, 1);
		return 0x13;
	}
	if (*target_arg == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (target_arg + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->f_28 = (*(int*)&gm_GameTime);
		((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = (*(int*)&gm_GameTimeHour);
		((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->f_34.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (target_arg + 4);
		cm_SendLogAction(str_building_upgrade);
		cm_RequestMoveCredits(-1, *(int*) (actor + 4), (*(char*)&gm_ActiveTownIndex), (gm_GetTypeProductValue(*(int*) (building_spec + 4)) * 0.3f));
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd(str_building_upgrade);
		return 0x13;
	}
	if (amt_ExecGebaeudeBauen(actor, building_spec, target_arg) != 0) {
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x1000000, 0);
		return 0x13;
	}
	return 0;
}
