#include "Develop/DieGildeAddOn/game/game_data.h"

void cm_RequestSysMessage(char kind, char* data);

/* ADDRESS: GOLD 0x004c3ef0 */
/* ADDRESS: GOLDTL 0x004c4860 */
/* ADDRESS: GOLDDE 0x004b2270 */
void cm_SetGameSpeedSetting(unsigned int speed)
{
	char buf[0x7c];

	if (speed >= 4) {
		speed = 4;
	}
	if (speed != (*(unsigned int*)cm_GameSpeedSetting)) {
		*(unsigned int*) buf = speed;
		cm_RequestSysMessage(0x12, buf);
	}
}
