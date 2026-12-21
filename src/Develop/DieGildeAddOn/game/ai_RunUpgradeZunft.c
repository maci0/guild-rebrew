#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_upgr_ai_zunfthaus[];

void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDDETL 0x0048f2d0 */
/* ADDRESS: GOLDDE 0x004a0e60 */
int ai_RunUpgradeZunft(char* actor, char* primary_order, char* secondary_order)
{
	OBJECT_INSTANCE* resolved;
	char* other;
	char msg[0xf8];

	if (*primary_order == 1 && *secondary_order == 0x12 && *(unsigned int*) (secondary_order + 8) > 0) {
		gm_ResolveEntityById(0, (void**) (&resolved), 0, *(int*) (primary_order + 4));
		if (resolved == 0) {
			return 0;
		}
		cm_RequestMoveCredits(
			resolved->entity_id.s32,
			*(int*) (actor + 4),
			(*(char*) &gm_ActiveTownIndex),
			*(int*) (secondary_order + 8)
		);
		return 0x39;
	}
	if (*primary_order == 4 && *secondary_order == 1) {
		gm_ResolveEntityById((void**) (&other), 0, 0, *(int*) (primary_order + 0xc));
		if (other == 0) {
			return 0;
		}
		gm_ResolveEntityById(0, (void**) (&resolved), 0, *(int*) (secondary_order + 4));
		if (resolved == 0) {
			return 0;
		}
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (primary_order + 0xc);
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (primary_order + 0xc);
		cm_SendLogAction(str_upgr_ai_zunfthaus);
		cm_RequestMoveCredits(
			-1,
			resolved->entity_id.s32,
			(*(char*) &gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (primary_order + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd(str_upgr_ai_zunfthaus);
		return 0x39;
	}
	return 0;
}
