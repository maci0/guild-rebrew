/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00475e30 */
/* ADDRESS: GOLDTL 0x00472640 */
/* ADDRESS: GOLDDETL 0x00465830 */
/* ADDRESS: GOLDDE 0x00475e40 */
void d2_SetElementEnabled(int elementId, int enabled)
{
	int disabled;

	if (elementId != -1) {
		disabled = enabled == 0;
		((D2_GUI_CONTROL*) d2_Controls)[elementId].disabled = disabled;
		((D2_GUI_CONTROL*) d2_Controls)[elementId].value_060 = disabled;
	}
}
