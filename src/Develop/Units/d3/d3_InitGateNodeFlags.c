#include "Develop/Units/d3/d3_object.h"

#include <string.h>
/* Flag byte and flag that a gate clears. */
#ifdef REBREW_GOLD
#define OBJECT_GATE_FLAGS_OFF 0x211
#define OBJECT_GATE_FLAG 0x01
#else
#define OBJECT_GATE_FLAGS_OFF 0x214
#define OBJECT_GATE_FLAG 0x40
#endif

/* ADDRESS: GOLD 0x005127b0 */
/* ADDRESS: GOLDDETL 0x00500960 */
/* ADDRESS: GOLDDE 0x00512780 */
void d3_InitGateNodeFlags(char* e)
{
	if (strstr(e, "gate")) {
		e[OBJECT_GATE_FLAGS_OFF] &= ~OBJECT_GATE_FLAG;
		((D3_OBJECT*) e)->pick_mask = 1;
	}
	else {
		((D3_OBJECT*) e)->pick_mask = 0;
	}
}
