extern float d3_ViewportWidthF;
extern float d3_ViewportX;
extern float d3_ViewportHeightF;
extern float d3_ViewportY;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

#else
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

#endif

/* ADDRESS: GOLDTL 0x00537320 */
/* ADDRESS: GOLDDETL 0x0051ecd0 */
/* ADDRESS: GOLDDE 0x00530900 */
void d2_UpdateViewportCenter(int flags)
{
	if (flags & 0x40) {
		if (flags & 0x100) {
			d2_CenterX = (d3_ViewportWidthF * 0.5f + d3_ViewportX - d2_UiCenterScale * 6.0f);
			d2_DialogCenterY = (d3_ViewportHeightF * 0.5f + d2_UiCenterScale * 10.0f + d3_ViewportY);
		}
		else {
			d2_CenterX = (d3_ViewportWidthF * 0.5f + d3_ViewportX);
			d2_DialogCenterY = (d3_ViewportHeightF * 0.5f + d3_ViewportY);
		}
	}
	else {
#if defined(REBREW_GOLD)
		d2_CenterX = d2_ViewportWidth >> 1;
		d2_DialogCenterY = d2_ScreenHeight >> 1;
#else
		d2_CenterX = d2_ViewportWidth >> 1;
		d2_DialogCenterY = d2_ScreenHeight >> 1;
#endif
	}
}
