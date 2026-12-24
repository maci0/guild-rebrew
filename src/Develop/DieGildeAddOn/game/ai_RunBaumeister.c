#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;
extern AM_METHOD am_Methods[];

char* gm_FindPublicTreasury(int k);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* msg);
int amt_ExecGebaeudeBauen(int actor, char* building_spec, char* site_spec);

/* ADDRESS: GOLDDETL 0x0048cf00 */
/* ADDRESS: GOLDDE 0x0049ea90 */
int ai_RunBaumeister(char* entity, char* primary_order, char* secondary_order)
{
	char msg[0xf8];
	char* b;

	b = gm_FindPublicTreasury(1);
	if (b == 0 || (unsigned char) entity[0x166] != 0xa) {
		goto out0;
	}
	if (*secondary_order == 4) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x1e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (secondary_order + 4);
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = *(int*) (secondary_order + 4);
		cm_SendLogAction("upgr_brunnen");
		cm_RequestMoveCredits(
			-1,
			((OBJECT_INSTANCE*) b)->entity_id.s32,
			(*(char*) &gm_ActiveTownIndex),
			(gm_GetTypeProductValue(*(int*) (primary_order + 4)) * 0.3f)
		);
		cm_SendCopyEntityData(msg);
		cm_SendTraceEnd("upgr_brunnen");
		if (*(int*) (primary_order + 0x10) > 0 && *(int*) (primary_order + 0x10) < 4) {
			am_Methods[am_METHOD_BAUMEISTER].saved_effects[*(int*) (primary_order + 0x10)].value =
				am_Methods[am_METHOD_BAUMEISTER].effects[0].value + am_Methods[am_METHOD_BAUMEISTER].effects[0].value;
		}
		return 0x2f;
	}
	else {
		cm_SendLogAction("bau_brunnen");
		if (((int (*)(char* a1, char* primary_order, char* secondary_order))
				 amt_ExecGebaeudeBauen)(gm_CityEntity, primary_order, secondary_order)) {
			cm_RequestMoveCredits(
				-1,
				((OBJECT_INSTANCE*) b)->entity_id.s32,
				(*(char*) &gm_ActiveTownIndex),
				gm_GetTypeProductValue(*(int*) (primary_order + 4))
			);
			cm_SendTraceEnd("bau_brunnen");
			if (*(int*) (primary_order + 0x10) > 0 && *(int*) (primary_order + 0x10) < 4) {
				am_Methods[am_METHOD_BAUMEISTER].saved_effects[*(int*) (primary_order + 0x10)].value =
					am_Methods[am_METHOD_BAUMEISTER].effects[0].value +
					am_Methods[am_METHOD_BAUMEISTER].effects[0].value;
			}
			return 0x2f;
		}
		else {
			cm_SendTraceEnd("bau_brunnen");
			return 0;
		}
	}
out0:
	return 0;
}
