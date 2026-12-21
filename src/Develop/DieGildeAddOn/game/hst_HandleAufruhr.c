#include <string.h>

/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;

void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDETL 0x0049f430 */
/* ADDRESS: GOLDDE 0x004b0fd0 */
int hst_HandleAufruhr(void)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x7d;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = 0;
	*(pos14_7f4c00*) (msg + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 8;
	*(int*) (msg + 0x2e) = 0;
	cm_SendCopyEntityData(msg);
	return 1;
}
