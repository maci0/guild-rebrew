extern int d2_ScreenSurface;
extern int d2_HudTopBarWindowId;


void __cdecl d2_ClearSurface(int);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_UpdateViewportCenter(int);
void __cdecl d2_PositionWindow(int, int);

/* ADDRESS: GOLDDE 0x005121e0 */
void __cdecl d2_RestoreHudPanels(void)
{
	d2_ClearSurface(d2_ScreenSurface);
	d2_RefreshTownView(1, 0);
	d2_UpdateViewportCenter(0x140);
	d2_PositionWindow(d2_HudTopBarWindowId, 1);
}
