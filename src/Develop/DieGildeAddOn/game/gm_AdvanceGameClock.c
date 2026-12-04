#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned short gm_LastGameTimeHour;
extern unsigned short gm_GameTimeHour;
extern int io_OptGameSpeed;
extern int gm_BaseGameSpeedStep;
extern pos14_7f4c00 gm_SyncGameTime;


void __cdecl gm_AddTime(char*, int, int, int);

/* ADDRESS: GOLDDE 0x0051f960 */
void __cdecl gm_AdvanceGameClock(void)
{
	int t;
	int h;
	int m;

	if ((gm_LastGameTimeHour < 0x17 && gm_GameTimeHour < 0x17) || (gm_ClientModeFlags & 0x80) != 0) {
		t = ((io_OptGameSpeed * 0.00625f + 0.5) * gm_BaseGameSpeedStep);
		h = t / 3600;
		m = (t - h * 3600) / 60;
		gm_AddTime((char*)&gm_SyncGameTime, h, m, t - (h * 60 + m) * 60);
	}
}
