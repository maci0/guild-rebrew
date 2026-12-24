extern char d2_StatusBannerText[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_StatusBannerStartTick;

void d2_SelectFont(int);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
#ifdef REBREW_GOLD
void d2_AddDirtyRect(int, int, int, int);
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
#endif

/* ADDRESS: GOLDDETL 0x0051c0e0 */
/* ADDRESS: GOLDDE 0x0052e0c0 */
void d2_DrawStatusBannerText(void)
{
	int x;
	int y;

	if (d2_StatusBannerText[0] != 0) {
		d2_SelectFont(0x53);
		if (main_LoopFlags & 0x8000) {
			x = d2_CenterX - 0x12c;
			y = (d2_UiCenterScale * 505.0f);
		}
		else {
			x = d2_CenterX - 0x12c;
			y = (d2_UiCenterScale * 575.0f);
		}
		d2_DrawWordWrappedText(x, y, 0x258, 0x18, d2_ScreenSurface, d2_StatusBannerText, 0x28);
#ifdef REBREW_GOLD
		d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
#endif
		if ((*(unsigned int*) &gm_GameTicks) >= (unsigned int) (d2_StatusBannerStartTick + 0x15e)) {
			d2_StatusBannerText[0] = 0;
		}
	}
}
