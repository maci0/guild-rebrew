#include "Develop/Units/d2.v1/d2_gui.h"
extern int cut_SkipMode;
extern unsigned char* cut_BlackFadeOverlay;
#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned char* __cdecl d2_StartScreenFade(int, int, int, int, char*, int, int);
int __cdecl main_RunFrameLoop(int, int);

/* ADDRESS: GOLDDE 0x004d1250 */
void __cdecl cut_FadeToBlack(void)
{
	if (cut_SkipMode == 0) {
		cut_BlackFadeOverlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
		while ((*cut_BlackFadeOverlay & 4) == 0) {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		}
	}
}
