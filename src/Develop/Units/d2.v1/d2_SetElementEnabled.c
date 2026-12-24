#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00475e30 */
/* ADDRESS: GOLDDE 0x00475e40 */
void d2_SetElementEnabled(int idx, int flag)
{
	if (idx != -1) {
		d2_Controls[idx].hidden = (flag == 0);
		*(int*) ((char*) (d2_Controls + idx) + 0x50) = (flag == 0);
	}
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x00472640 */
/* ADDRESS: GOLDDETL 0x00465830 */
void d2_SetElementEnabled(int elementId, int enabled)
{
	int disabled;

	if (elementId != -1) {
		disabled = enabled == 0;
		((D2_CONTROL_TL*) (d2_Controls))[elementId].disabled = disabled;
		((D2_CONTROL_TL*) (d2_Controls))[elementId].value_060 = disabled;
	}
}
#endif
