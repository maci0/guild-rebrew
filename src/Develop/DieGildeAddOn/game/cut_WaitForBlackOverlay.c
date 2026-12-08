#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern int cut_SkipMode;
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_BLACK[6];
int d2_CreateOverlaySprite(int, int, int, int, int, int, int);
void main_RunFrameLoop(int, int);

/* ADDRESS: GOLD 0x004e3060 */
void cut_WaitForBlackOverlay(void)
{
	int r;

	if (cut_SkipMode != 0)
		return;
	r = d2_CreateOverlaySprite(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x5a, 1);
	*(int *)0x6f0da0 = r;
	if ((*(unsigned char *)r & 4) == 0) {
		do {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		} while ((*(unsigned char *)*(int *)0x6f0da0 & 4) == 0);
	}
}
