/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* ADDRESS: GOLD 0x005d7090 */
/* ADDRESS: GOLDDETL 0x005c5060 */
/* ADDRESS: GOLDDE 0x005d6f40 */
int d2_AddMenuOptionButton(int option, int text, int window)
{
	int control;

	control = d2_AddWindowTextButton(0x20, option * 46 + 10, 0xbf, text, window);
	((D2_GUI_CONTROL*) d2_Controls)[control].value_06c = 1;
	d2_SetElementWidth(control, 300);
	return control;
}
