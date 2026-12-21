#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;

void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* msg);
int amt_ExecGebaeudeBauen(int actor, char* building_spec, char* site_spec);

/* ADDRESS: GOLDDETL 0x00486ef0 */
/* ADDRESS: GOLDDE 0x00498a80 */
int ai_RunWohnsitzBauen(char* kontext, char* ziel, char* aktion)
{
	char msg[0xf8];

	if (*aktion == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (kontext + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (aktion + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (aktion + 4);
		cm_SendLogAction(str_building_upgrade);
		cm_RequestMoveCredits(
			-1,
			*(int*) (kontext + 4),
			(*(char*) &gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (ziel + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd(str_building_upgrade);
		return 0x11;
	}
	return ((int (*)(char* a1, char* a2, char* a3)) amt_ExecGebaeudeBauen)(kontext, ziel, aktion) ? 0x11 : 0;
}
