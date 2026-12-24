#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#ifdef REBREW_GOLD
extern int cut_SkipMode;
#endif

unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(int, int);

/* ADDRESS: GOLDTL 0x004e48b0 */
/* ADDRESS: GOLDDETL 0x004d1250 */
/* ADDRESS: GOLD 0x004e3060 */
/* ADDRESS: GOLDDE 0x004e3060 */
void cut_FadeToBlack(void)
{
	if (cut_SkipMode == 0) {
		cut_BlackFadeOverlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
		while ((*cut_BlackFadeOverlay & 4) == 0) {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		}
	}
}
