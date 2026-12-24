/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_GroundplanElements[15];
extern char* d2_GroundplanMaskSurface;
extern int tp_d2_GroundplanSurface;
extern int d2_HudRightBarSurface;
extern int d2_HudBottomRightSurface;
extern int d2_HudTopBarSurface;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern int d2_HudClockRectSlot;
int d2_HudTopBarWindowId = 0xffffffff;
extern int d2_SelectionPanelDirty;

void d2_ReleaseSurface(int h);
void d2_CloseWindow(int h);

/* ADDRESS: GOLD 0x00522400 */
/* ADDRESS: GOLDTL 0x00527420 */
/* ADDRESS: GOLDDETL 0x00510630 */
/* ADDRESS: GOLDDE 0x005223c0 */
void d2_DestroyAllHudPanels(void)
{
	int i;

	for (i = 0; i < 15; i++) {
		if (d2_GroundplanElements[i] != -1) {
			d2_DestroyElement(d2_GroundplanElements[i]);
			d2_GroundplanElements[i] = -1;
		}
	}
	if (d2_GroundplanMaskSurface != 0) {
		d2_ReleaseSurface((int) d2_GroundplanMaskSurface);
		d2_GroundplanMaskSurface = 0;
	}
	if (tp_d2_GroundplanSurface != 0) {
		d2_ReleaseSurface(tp_d2_GroundplanSurface);
		tp_d2_GroundplanSurface = 0;
	}
#if defined(REBREW_GOLD)
	if (d2_HudRightBarSurface != 0) {
		m_FreeTracked((void*) d2_HudRightBarSurface);
		d2_HudRightBarSurface = 0;
	}
#else
	if (d2_HudRightBarSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_HudRightBarSurface, 0);
		d2_HudRightBarSurface = 0;
	}
	if (d2_HudBottomRightSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_HudBottomRightSurface, 0);
		d2_HudBottomRightSurface = 0;
	}
	if (d2_HudTopBarSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_HudTopBarSurface, 0);
		d2_HudTopBarSurface = 0;
	}
#endif
	if (d2_EventBarToggleButtonId != -1) {
		d2_DestroyElement(d2_EventBarToggleButtonId);
		d2_EventBarToggleButtonId = -1;
	}
	if (d2_HudClockRectSlot != -1) {
		d2_FreeHudRectSlot(d2_HudClockRectSlot);
	}
	d2_DestroyHudOverlay();
	d2_HudThemeResourceId = -1;
	if (d2_HudTopBarWindowId != -1) {
		d2_CloseWindow(d2_HudTopBarWindowId);
		d2_HudTopBarWindowId = -1;
	}
	d2_DestroySelectionPanel();
	d2_SelectionPanelDirty = 1;
}
