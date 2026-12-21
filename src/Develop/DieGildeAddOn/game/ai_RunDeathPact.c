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

/* ADDRESS: GOLD 0x004905f0 */
/* ADDRESS: GOLDTL 0x0048fba0 */
/* ADDRESS: GOLDDETL 0x0047ea70 */
/* ADDRESS: GOLDDE 0x00490600 */
int ai_RunDeathPact(char* actor, char* home, int req, char* out)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x8a;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = ((BUILDING_RECORD*) home)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x58) = *(int*) (out + 4);
	((HE_MESSAGE_HEADER*) msg)->f_38 = *(int*) (out + 4);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}
