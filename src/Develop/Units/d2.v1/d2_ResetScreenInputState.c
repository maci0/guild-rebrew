#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_empty[];
/* ADDRESS: GOLD 0x005f3240 */
extern int CursorOsBypass;
extern int io_MouseLeftBound;
extern int io_MouseTopBound;
extern int io_MouseRightBound;
extern int io_MouseBottomBound;
/* ADDRESS: GOLD 0x00fb9072 */
extern D2_SCREEN_DIMENSION d2_ViewportWidth;
/* ADDRESS: GOLD 0x00fb9070 */
extern D2_SCREEN_DIMENSION d2_ScreenHeight;
void d2_SetOverlayAnimation(int a, int b);
void d2_SetMouseTooltip(char* text);
extern void d2_ShowStatusBanner(char *);
/* ADDRESS: GOLD 0x00520f50 */
void d2_ResetScreenInputState(void)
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
