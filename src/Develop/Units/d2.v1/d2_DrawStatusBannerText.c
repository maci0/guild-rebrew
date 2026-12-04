extern char d2_StatusBannerText[];
extern int main_LoopFlags;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_StatusBannerStartTick;
extern volatile int gm_GameTicks;


void __cdecl d2_SelectFont(int);
void __cdecl d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
#ifdef REBREW_GOLD
void __cdecl d2_AddDirtyRect(int, int, int, int);
#endif

/* ADDRESS: GOLDDE 0x0051c0e0 */
void __cdecl d2_DrawStatusBannerText(void)
{
	int x;
	int y;

	if (d2_StatusBannerText[0] != 0) {
		d2_SelectFont(0x53);
		if (main_LoopFlags & 0x8000) {
			x = d2_CenterX - 0x12c;
			y = (d2_UiScale * 505.0f);
		} else {
			x = d2_CenterX - 0x12c;
			y = (d2_UiScale * 575.0f);
		}
		d2_DrawWordWrappedText(x, y, 0x258, 0x18, d2_ScreenSurface, d2_StatusBannerText, 0x28);
#ifdef REBREW_GOLD
		d2_AddDirtyRect(x, y, *(int*) 0x6ed968, *(int*) 0x6ed96c);
#endif
		if ((*(unsigned int*)&gm_GameTicks) >= (unsigned int)(d2_StatusBannerStartTick + 0x15e)) {
			d2_StatusBannerText[0] = 0;
		}
	}
}
