#include "Develop/Units/d3/d3_object.h"

#include <string.h>

/* ADDRESS: GOLD 0x005127b0 */
/* ADDRESS: GOLDDE 0x00512780 */
void d3_InitGateNodeFlags(char* e)
{
	if (strstr(e, "gate")) {
		e[0x211] &= 0xfe;
		((D3_OBJECT*) e)->pick_mask = 1;
	}
	else {
		((D3_OBJECT*) e)->pick_mask = 0;
	}
}
