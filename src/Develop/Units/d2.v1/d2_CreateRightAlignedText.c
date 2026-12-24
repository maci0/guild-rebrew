/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* ADDRESS: GOLD 0x005bd2e0 */
/* ADDRESS: GOLDDETL 0x005aafc0 */
/* ADDRESS: GOLDDE 0x005bd190 */
void d2_CreateRightAlignedText(int text, int right, int y, int width, int font)
{
	int control;

	control = d2_ShowTxt(right - width, y, (char*) text, d2_CurrentWindowId);
	((D2_GUI_CONTROL*) d2_Controls)[control].value_070 = 1;
	((D2_GUI_CONTROL*) d2_Controls)[control].width = (D2_COORD) width;
	d2_SetElementFont(control, font);
}
