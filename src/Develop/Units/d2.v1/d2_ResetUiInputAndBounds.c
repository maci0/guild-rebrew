#include "Develop/client_types.h"
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_1040494;
extern int d2_ScreenHeight;


void d2_SetOverlayAnimation(int, int);

void io_ClearInputState(void);
void d2_ShowStatusBanner(char*);
void d2_SetMouseTooltip(char*);

/* ADDRESS: GOLDDE 0x0050f1b0 */
void d2_ResetUiInputAndBounds(void)
{
	d2_SetOverlayAnimation(0, 0);
	ResetDisplayCounters();
	io_ClearInputState();
	d2_ShowStatusBanner(str_empty);
	d2_SetMouseTooltip(str_empty);
	g_6772c4 = 1;
	g_6b5c80 = 0;
	d2_MouseTopBoundary = 0;
	d2_MouseRightBoundary = g_1040494 - 8;
	d2_MouseBottomBoundary = d2_ScreenHeight;
}
