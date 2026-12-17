extern int tp_d2_SelectedControl;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int g_67d8e8;
extern int d2_SavedMouseBottomBound;
extern int d2_SavedMouseTopBound;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00473fe0 */
/* ADDRESS: GOLDDETL 0x00466ce0 */
void d2_ClearSelectedControl(void)
{
	if ((*(char**) &tp_d2_SelectedControl) != 0) {
		((D2_CONTROL_TL*) d2_Controls)[*(int*) ((*(char**) &tp_d2_SelectedControl) + 0x134)].value_03c = 0;
		(*(char**) &tp_d2_SelectedControl) = 0;
		if (g_67d8e8 != -1) {
			g_67d8e8 = -1;
			d2_MouseBottomBoundary = d2_SavedMouseBottomBound;
			d2_MouseTopBoundary = d2_SavedMouseTopBound;
		}
	}
}
