/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* d2_StartScreenFade();
void d2_MarkDialogFormControls();
void d2_ClearScreen();
void d2_UpdateHudVisibility();
void main_RunFrameLoop();
void d2_SetBackdropResource(int arg);
void d2_ReleaseOverlaySprite(void* node);

/* ADDRESS: GOLD 0x005d70f0 */
/* ADDRESS: GOLDTL 0x005e3b70 */
/* ADDRESS: GOLDDETL 0x005c50c0 */
/* ADDRESS: GOLDDE 0x005d6fa0 */
void d2_EnterMenuScreen(void)
{
	void* node;
	int flags;

	flags = (main_LoopFlags & 0xffffdfff) | 0x100000;
	node = d2_StartScreenFade(0, 0, (int) d2_ViewportWidth, (int) d2_ScreenHeight, "BLACK", 0x1e, 1);
	while ((*(unsigned char*) node & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	d2_DirtyMinX = 0;
	d2_DirtyMaxX = (int) d2_ViewportWidth;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = (int) d2_ScreenHeight;
	main_LoopFlags = 0x24087;
	d2_MarkDialogFormControls(1);
	d2_ClearScreen();
	d2_SetBackdropResource(0x794);
	d2_ReleaseOverlaySprite(node);
	d2_UpdateHudVisibility(0);
	d2_StartScreenFade(0, 0, (int) d2_ViewportWidth, (int) d2_ScreenHeight, "BLACK", 0x32, 0xa);
}
