#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;

void gm_ModifyHealth(int id, int amount);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004abc60 */
/* ADDRESS: GOLDTL 0x004abd80 */
/* ADDRESS: GOLDDE 0x0049a0c0 */
int ai_RunTheater(char* actor, char* x)
{
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;

	gm_ModifyHealth(*(int*) (actor + 4), -*(int*) (x + 0x10));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0xa0;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (x + 4);
	((HE_MESSAGE_HEADER*) msg)->f_28 = (*(int*)&gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->f_34.s16 = gm_GameTimeTailWord;
	msg[0x36] = 2;
	*(int*) (msg + 0x58) = *(int*) (x + 0xc);
	cm_SendCopyEntityData(msg);
	return 0x46;
}
