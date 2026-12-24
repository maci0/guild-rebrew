/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0046bdc0 */
/* ADDRESS: GOLDTL 0x00468cd0 */
/* ADDRESS: GOLDDETL 0x0045c650 */
/* ADDRESS: GOLDDE 0x0046bdd0 */
void d2_SetValueGaugeFlags(int index, int flags)
{
	((D2_GUI_CONTROL*) d2_Controls)[index].payload.fields.value_098 = flags;
}
