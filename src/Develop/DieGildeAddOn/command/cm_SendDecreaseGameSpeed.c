#include "Develop/DieGildeAddOn/game/game_data.h"



void __cdecl cm_RequestSysMessage(int, void*);

/* ADDRESS: GOLDDE 0x004b22d0 */
void __cdecl cm_SendDecreaseGameSpeed(void)
{
	char buf[0x7c];

	if (*(unsigned*) cm_GameSpeedSetting > 0) {
		*(int*) buf = *(unsigned*) cm_GameSpeedSetting - 1;
		cm_RequestSysMessage(0x12, buf);
	}
}
