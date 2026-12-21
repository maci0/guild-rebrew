#include "Develop/DieGildeAddOn/game/game_data.h"

void cm_RequestSysMessage(char kind, char* data);

/* ADDRESS: GOLD 0x004c3f50 */
/* ADDRESS: GOLDTL 0x004c48c0 */
/* ADDRESS: GOLDDETL 0x004b22d0 */
/* ADDRESS: GOLDDE 0x004c3f50 */
void cm_SendDecreaseGameSpeed(void)
{
	char buf[0x7c];

	if (*(unsigned int*) cm_GameSpeedSetting > 0) {
		*(int*) buf = *(unsigned int*) cm_GameSpeedSetting - 1;
		cm_RequestSysMessage(0x12, buf);
	}
}
