#include <stdarg.h>
#include <string.h>

typedef struct Slot {
	char pad[0xe8];
	char text[0x2f4 - 0xe8];
} Slot;
/* SIZE 0x2f4 */

#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDTL 0x00468bb0 */
/* ADDRESS: GOLDDETL 0x0045c530 */
void d2_SetValueGaugeStepLabels(int slot, int labelCount, ...)
{
	Slot* control;
	int labelIndex;
	va_list ap;

	control = (Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	*((char*) ((D2_CONTROL_TL*) control) + 0xe8) = 0;
	va_start(ap, labelCount);
	for (labelIndex = 0; labelIndex < labelCount; labelIndex++) {
		strcat(((char*) ((D2_CONTROL_TL*) control) + 0xe8), va_arg(ap, char*));
		strcat(((char*) ((D2_CONTROL_TL*) control) + 0xe8), "|");
	}
	va_end(ap);
}
