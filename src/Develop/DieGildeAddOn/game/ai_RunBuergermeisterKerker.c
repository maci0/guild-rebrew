#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_upgr_kerker[];

char* gm_FindPublicTreasury(int k);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDDETL 0x0048caf0 */
/* ADDRESS: GOLDDE 0x0049e680 */
int ai_RunBuergermeisterKerker(char* actor, char* a2, char* target)
{
	char msg[0xf8];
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
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (target + 4);
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x58) = *(int*) (target + 4);
	cm_SendLogAction(str_upgr_kerker);
	cm_RequestMoveCredits(
		-1,
		((OBJECT_INSTANCE*) p)->entity_id.s32,
		(*(char*) &gm_ActiveTownIndex),
		(gm_GetTypeProductValue(*(int*) (a2 + 4)) * 0.3f)
	);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd(str_upgr_kerker);
	return 0x3c;
}
