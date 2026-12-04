#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_empty[];
/* ADDRESS: GOLD 0x005f3240 */
extern int g_5f3240;
extern int g_6310b0;
extern int g_6310b4;
extern int g_5f3238;
extern int g_5f323c;
/* ADDRESS: GOLD 0x00fb9072 */
extern short g_fb9072;
/* ADDRESS: GOLD 0x00fb9070 */
extern short g_fb9070;
void __cdecl d2_SetOverlayAnimation(int a, int b);
void __cdecl d2_SetMouseTooltip(char* text);
extern void __cdecl d2_ShowStatusBanner(char *);
/* ADDRESS: GOLD 0x00520f50 */
void __cdecl d2_ResetScreenInputState(void)
{
    d2_SetOverlayAnimation(0, 0);
    ResetDisplayCounters();
    io_ClearInputState();
    d2_ShowStatusBanner(str_empty);
    d2_SetMouseTooltip(str_empty);
    g_5f3240 = 1;
    g_6310b0 = 0;
    g_6310b4 = 0;
    g_5f3238 = g_fb9072 - 8;
    g_5f323c = g_fb9070;
}
