#include "Develop/DieGildeAddOn/game/game_data.h"

void cm_RequestSysMessage(char kind, char* data);

/* ADDRESS: GOLD 0x004c3f20 */
/* ADDRESS: GOLDTL 0x004c4890 */
/* ADDRESS: GOLDDETL 0x004b22a0 */
/* ADDRESS: GOLDDE 0x004c3f20 */
void cm_RequestIncreaseGameSpeed(void)
{
	char buf[0x7c];

	if (*(unsigned*) cm_GameSpeedSetting < 4) {
		*(int*) buf = *(unsigned*) cm_GameSpeedSetting + 1;
		cm_RequestSysMessage(0x12, buf);
	}
}
