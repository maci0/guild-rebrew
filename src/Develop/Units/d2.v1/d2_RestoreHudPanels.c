/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

void d2_ClearSurface(int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_PositionWindow(int, int);

/* ADDRESS: GOLDDETL 0x005121e0 */
void d2_RestoreHudPanels(void)
{
	d2_ClearSurface(d2_ScreenSurface);
	d2_RefreshTownView(1, 0);
	d2_UpdateViewportCenter(0x140);
	d2_PositionWindow(d2_HudTopBarWindowId, 1);
}
