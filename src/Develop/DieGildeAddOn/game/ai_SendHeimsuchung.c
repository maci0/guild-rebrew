#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_88.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004900b0 */
/* ADDRESS: GOLDTL 0x0048f660 */
/* ADDRESS: GOLDDETL 0x0047e530 */
/* ADDRESS: GOLDDE 0x004900c0 */
int ai_SendHeimsuchung(char* actor, char* home, int unused, char* req)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x88;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = ((BUILDING_RECORD*) home)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	((HE_MESSAGE_88*) msg)->f_5c = *(int*) (req + 0xc);
	((HE_MESSAGE_88*) msg)->f_60 = *(int*) (req + 4);
	((HE_MESSAGE_88*) msg)->f_64 = *(int*) (req + 0x10);
	((HE_MESSAGE_88*) msg)->f_58 = *(int*) (req + 8);
	((HE_MESSAGE_HEADER*) msg)->f_38 = *(int*) (req + 4);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}
