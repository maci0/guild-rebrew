#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004902a0 */
/* ADDRESS: GOLDTL 0x0048f850 */
/* ADDRESS: GOLDDETL 0x0047e720 */
/* ADDRESS: GOLDDE 0x004902b0 */
int ai_SendNecromancerFog(char* actor, char* home, int req, char* plan)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x90;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = ((BUILDING_RECORD*) home)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x5c) = *(int*) (plan + 4);
	*(int*) (msg + 0x60) = *(int*) (plan + 8);
	*(int*) (msg + 0x58) = *(int*) (plan + 0xc);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}
