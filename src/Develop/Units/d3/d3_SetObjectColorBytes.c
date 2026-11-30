

#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDE 0x00413220 */
char __cdecl d3_SetObjectColorBytes(char* object, char* rgb)
{
	d3_SetObjectColorRgb(object, rgb[0], rgb[1], rgb[2]);
	return 1;
}
