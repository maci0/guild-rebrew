#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_empty[];
void d2_SetOverlayAnimation(int a, int b);
void d2_SetMouseTooltip(char* text);
extern void d2_ShowStatusBanner(char*);
/* ADDRESS: GOLD 0x00520f50 */
/* ADDRESS: GOLDDE 0x00520f20 */
void d2_ResetUiInputAndBounds(void)
{
	d2_SetOverlayAnimation(0, 0);
	ResetDisplayCounters();
	io_ClearInputState();
	d2_ShowStatusBanner(str_empty);
	d2_SetMouseTooltip(str_empty);
	CursorOsBypass = 1;
	io_MouseLeftBound = 0;
	io_MouseTopBound = 0;
	io_MouseRightBound = d2_ViewportWidth - 8;
	io_MouseBottomBound = d2_ScreenHeight;
}
#else
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_empty[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_SetOverlayAnimation(int, int);

void d2_ShowStatusBanner(char*);
void d2_SetMouseTooltip(char*);

/* ADDRESS: GOLDDETL 0x0050f1b0 */
void d2_ResetUiInputAndBounds(void)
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
#endif
