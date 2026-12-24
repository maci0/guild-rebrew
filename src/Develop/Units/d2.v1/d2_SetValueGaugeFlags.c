#ifdef REBREW_GOLD
extern struct GuiEnt* d2_Controls;
/* ADDRESS: GOLD 0x0046bdc0 */
/* d2_SetValueGaugeFlags: [0xf8f080 + a*0x2ec + 0x88] = b. */

/* ADDRESS: GOLDDE 0x0046bdd0 */
void d2_SetValueGaugeFlags(int a, volatile int b)
{
	*(int*) (*(char**) &d2_Controls + a * 0x2ec + 0x88) = b;
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDTL 0x00468cd0 */
/* ADDRESS: GOLDDETL 0x0045c650 */
void d2_SetValueGaugeFlags(int slot, int flags)
{
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[slot].payload.fields.value_098)) = flags;
}
#endif
