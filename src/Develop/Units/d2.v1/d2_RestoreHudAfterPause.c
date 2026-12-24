/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern int d3_ViewportTop_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportBottom_2;

unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_ReleaseOverlaySprite(void*);

#if defined(REBREW_GOLDDE) || defined(REBREW_GOLDDETL)
#define TOWN_VIEW_MODAL_COUNT 3
#else
#define TOWN_VIEW_MODAL_COUNT 6
#endif

/* ADDRESS: GOLD 0x005d71d0 */
/* ADDRESS: GOLDDETL 0x005c5190 */
/* ADDRESS: GOLDDE 0x005d7080 */
void d2_RestoreHudAfterPause(void)
{
	unsigned char* fade;

	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x1e, 1);
	while (!(*fade & 4)) {
		main_RunFrameLoop(0, 0x24087);
	}
	if (main_ExitGameLoopFlag != 0) {
		d2_ClearScreen();
		d2_ReleaseOverlaySprite(fade);
		d2_SceneOverlayModalCount = TOWN_VIEW_MODAL_COUNT;
		return;
	}
	d2_DirtyMinX = d3_ViewportRight_2;
	d2_DirtyMaxX = d3_ViewportLeft_2;
	d2_DirtyMaxY = d3_ViewportTop_2;
	d2_DirtyMinY = d3_ViewportBottom_2;
	d2_ClearScreen();
	d2_UpdateHudVisibility(1);
	d2_RestoreHudPanels();
	d2_MarkDialogFormControls(0);
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 0xa);
}
