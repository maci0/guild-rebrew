#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLD 0x004790d0 */
/* ADDRESS: GOLDDE 0x004790e0 */
int d3_UnlockSurfaceHandle(void* obj)
{
	if (*(int*) ((char*) obj + 0x34) == 0) {
		return 0;
	}
	if (*(void**) ((char*) obj + 0x20) != 0) {
		d3_UnlockSurface(*(void**) ((char*) obj + 0x20));
		*(int*) ((char*) obj + 0x1c) = 0;
	}
	*(int*) ((char*) obj + 0x34) = 0;
	return 1;
}
