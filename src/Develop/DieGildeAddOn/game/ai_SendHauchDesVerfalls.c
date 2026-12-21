#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_89.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004904b0 */
/* ADDRESS: GOLDTL 0x0048fa60 */
/* ADDRESS: GOLDDETL 0x0047e930 */
/* ADDRESS: GOLDDE 0x004904c0 */
int ai_SendHauchDesVerfalls(char* a1, char* a2, int a3, char* p)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x89;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (a1 + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = ((BUILDING_RECORD*) a2)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	((HE_MESSAGE_89*) msg)->f_5c = *(int*) (p + 0xc);
	((HE_MESSAGE_89*) msg)->f_60 = *(int*) (p + 4);
	((HE_MESSAGE_89*) msg)->f_64 = *(int*) (p + 0x10);
	((HE_MESSAGE_89*) msg)->f_58 = *(int*) (p + 8);
	((HE_MESSAGE_HEADER*) msg)->f_38 = *(int*) (p + 4);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}
