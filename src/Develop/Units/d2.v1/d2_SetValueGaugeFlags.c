#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDTL 0x00468cd0 */
/* ADDRESS: GOLDDETL 0x0045c650 */
void d2_SetValueGaugeFlags(int slot, int flags)
{
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[slot].payload.fields.value_098)) = flags;
}
