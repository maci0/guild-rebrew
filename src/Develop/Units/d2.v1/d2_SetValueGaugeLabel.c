/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* Offset of the label of a value gauge. */
#ifdef REBREW_GOLD
#define GAUGE_LABEL 0x9c
#else
#define GAUGE_LABEL 0xa8
#endif

/* ADDRESS: GOLD 0x0046bc60 */
/* ADDRESS: GOLDDETL 0x0045c500 */
/* ADDRESS: GOLDDE 0x0046bc70 */
void d2_SetValueGaugeLabel(int index, char* label)
{
	strncpy((char*) &((D2_GUI_CONTROL*) d2_Controls)[index] + GAUGE_LABEL, label, 0x3f);
}
