/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern unsigned short gm_LastGameTimeHour;
extern int gm_BaseGameSpeedStep;
extern pos14_7f4c00 gm_SyncGameTime;

void gm_AddTime(char*, int, int, int);

/* ADDRESS: GOLDDETL 0x0051f960 */
void gm_AdvanceGameClock(void)
{
	int t;
	int h;
	int m;

	if ((gm_LastGameTimeHour < 0x17 && gm_GameTimeHour < 0x17) || (gm_ClientModeFlags & 0x80) != 0) {
		t = ((io_OptGameSpeed * 0.00625f + 0.5) * gm_BaseGameSpeedStep);
		h = t / 3600;
		m = (t - h * 3600) / 60;
		gm_AddTime((char*) &gm_SyncGameTime, h, m, t - (h * 60 + m) * 60);
	}
}
