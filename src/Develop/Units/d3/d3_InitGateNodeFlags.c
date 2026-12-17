#include "Develop/Units/d3/d3_object.h"

#include <string.h>
/* ADDRESS: GOLDDETL 0x00500960 */
void d3_InitGateNodeFlags(char* e)
{
	if (strstr(e, "gate")) {
		e[0x214] &= 0xbf;
		((D3_OBJECT*) e)->pick_mask = 1;
	}
	else {
		((D3_OBJECT*) e)->pick_mask = 0;
	}
}
