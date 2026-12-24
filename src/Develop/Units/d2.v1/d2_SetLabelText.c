/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

#ifdef REBREW_GOLD
unsigned short d2_MeasureTextWidth(char* text, int font);
#else
int d2_MeasureTextWidth(const char* text, int font);
#endif

/* ADDRESS: GOLD 0x004734c0 */
/* ADDRESS: GOLDTL 0x0046f940 */
/* ADDRESS: GOLDDETL 0x00462ea0 */
/* ADDRESS: GOLDDE 0x004734d0 */
void d2_SetLabelText(int index, char* text)
{
	const char* source;
	char* destination;
	char c;

	source = text;
	destination = (char*) ((D2_GUI_CONTROL*) d2_Controls)[index].value_088;
	do {
		c = *source++;
		*destination++ = c;
	} while (c != 0);
	if (((D2_GUI_CONTROL*) d2_Controls)[index].value_06c == 0 &&
		((D2_GUI_CONTROL*) d2_Controls)[index].value_070 == 0) {
		((D2_GUI_CONTROL*) d2_Controls)[index].width =
			d2_MeasureTextWidth(text, ((D2_GUI_CONTROL*) d2_Controls)[index].font);
	}
}
