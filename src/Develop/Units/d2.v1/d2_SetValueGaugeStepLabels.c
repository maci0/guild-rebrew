/* clang-format off */
#include <stdarg.h>
#include <string.h>

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* Offset of the step labels of a value gauge. */
#ifdef REBREW_GOLD
#define GAUGE_STEP_LABELS 0xdc
#else
#define GAUGE_STEP_LABELS 0xe8
#endif

/* ADDRESS: GOLD 0x0046bc90 */
/* ADDRESS: GOLDTL 0x00468bb0 */
/* ADDRESS: GOLDDETL 0x0045c530 */
/* ADDRESS: GOLDDE 0x0046bca0 */
void d2_SetValueGaugeStepLabels(int index, int labelCount, ...)
{
	char* control;
	int i;
	va_list args;

	control = (char*) &((D2_GUI_CONTROL*) d2_Controls)[index];
	control[GAUGE_STEP_LABELS] = 0;
	va_start(args, labelCount);
	for (i = 0; i < labelCount; i++) {
		strcat(control + GAUGE_STEP_LABELS, va_arg(args, char*));
		strcat(control + GAUGE_STEP_LABELS, "|");
	}
	va_end(args);
}
