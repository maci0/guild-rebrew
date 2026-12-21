/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int cut_SkipMode;
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_BLACK[6];
int d2_CreateOverlaySprite(int, int, int, int, int, int, int);
void main_RunFrameLoop(int, int);

/* ADDRESS: GOLD 0x004e3060 */
/* ADDRESS: GOLDDE 0x004e3060 */
void cut_WaitForBlackOverlay(void)
{
	int r;

	if (cut_SkipMode != 0) {
		return;
	}
	r = d2_CreateOverlaySprite(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) str_BLACK, 0x5a, 1);
	cut_BlackFadeOverlay = (unsigned char*) r;
	if ((*(unsigned char*) r & 4) == 0) {
		do {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		} while ((*(unsigned char*) cut_BlackFadeOverlay & 4) == 0);
	}
}
