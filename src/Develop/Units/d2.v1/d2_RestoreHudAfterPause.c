#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* d2_StartScreenFade(int, int, int, int, char*, int, int);
void d2_ReleaseOverlaySprite(void*);
void d2_ClearScreen(void);
void d2_UpdateHudVisibility(int);
void d2_RestoreHudPanels(void);
void d2_MarkDialogFormControls(int);
void main_RunFrameLoop(int, int);
#if defined(REBREW_GOLDDE)
#define TOWN_VIEW_MODAL_COUNT 3
#else
#define TOWN_VIEW_MODAL_COUNT 6
#endif

/* ADDRESS: GOLD 0x005d71d0 */
/* ADDRESS: GOLDDE 0x005d7080 */
void d2_RestoreHudAfterPause(void)
{
	unsigned char* node;

	node = (unsigned char*) d2_StartScreenFade(0, 0, (int) d2_ViewportWidth, (int) d2_ScreenHeight, "BLACK", 0x1e, 1);
	while ((*node & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}

	if (main_ExitGameLoopFlag != 0) {
		d2_ClearScreen();
		d2_ReleaseOverlaySprite(node);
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
	d2_ReleaseOverlaySprite(node);
	d2_StartScreenFade(0, 0, (int) d2_ViewportWidth, (int) d2_ScreenHeight, "BLACK", 0x32, 10);
}
#else
/* SIZE 0x10 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} Rect;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_ReleaseOverlaySprite(unsigned char*);

/* ADDRESS: GOLDDETL 0x005c5190 */
void d2_RestoreHudAfterPause(void)
{
	unsigned char* p;

	p = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x1e, 1);
	while (!(*p & 4)) {
		main_RunFrameLoop(0, 0x24087);
	}
	if (main_ExitGameLoopFlag != 0) {
		d2_ClearScreen();
		d2_ReleaseOverlaySprite(p);
#if defined(REBREW_GOLDDETL)
		d2_SceneOverlayModalCount = 3; /* the German v2.06 client stores 3 here (frame-loop counter start value) */
#else
		d2_SceneOverlayModalCount = 6;
#endif
		return;
	}
	((Rect*) &d2_DirtyMaxX)->right = ((Rect*) &d3_ViewportLeft_2)->right;
	((Rect*) &d2_DirtyMaxX)->left = ((Rect*) &d3_ViewportLeft_2)->left;
	((Rect*) &d2_DirtyMaxX)->top = ((Rect*) &d3_ViewportLeft_2)->top;
	((Rect*) &d2_DirtyMaxX)->bottom = ((Rect*) &d3_ViewportLeft_2)->bottom;
	d2_ClearScreen();
	d2_UpdateHudVisibility(1);
	d2_RestoreHudPanels();
	d2_MarkDialogFormControls(0);
	d2_ReleaseOverlaySprite(p);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 0xa);
}
#endif
