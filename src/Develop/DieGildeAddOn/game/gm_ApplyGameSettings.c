extern unsigned char gm_ClientModeFlags;
extern int io_SwapMouseButtonsFlag;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int io_OptGameSpeed;
extern float ch_GameWalkSpeedScale;
extern int io_OptMouseSpeed;


/* ADDRESS: GOLDDE 0x005c3a70 */
void __cdecl gm_ApplyGameSettings(void)
{
	io_SwapMouseButtonsFlag = 0;
	if (gm_ClientModeFlags & 4) {
		ch_GameWalkSpeedScale = (((*(unsigned int*)cm_GameSpeedSetting) * 0.25 + 0.5) * 0.8);
	}
	else {
		ch_GameWalkSpeedScale = (io_OptGameSpeed * 0.00625f + 0.25);
	}
	io_SetMouseSensitivity(io_OptMouseSpeed - 0x40);
	d3_CameraAnimDuration = 100 - ((*(int *)&io_OptCameraSpeed) & 0xff);
}
