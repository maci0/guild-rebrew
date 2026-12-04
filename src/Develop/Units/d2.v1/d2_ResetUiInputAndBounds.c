#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl d2_SetOverlayAnimation(int, int);

void __cdecl d2_ShowStatusBanner(char*);
void __cdecl d2_SetMouseTooltip(char*);

/* ADDRESS: GOLDDE 0x0050f1b0 */
void __cdecl d2_ResetUiInputAndBounds(void)
{
	d2_SetOverlayAnimation(0, 0);
	ResetDisplayCounters();
	io_ClearInputState();
	d2_ShowStatusBanner(str_empty);
	d2_SetMouseTooltip(str_empty);
	CursorOsBypass = 1;
	io_MouseLeftBound = 0;
	d2_MouseTopBoundary = 0;
	d2_MouseRightBoundary = d2_ViewportWidth - 8;
	d2_MouseBottomBoundary = d2_ScreenHeight;
}
