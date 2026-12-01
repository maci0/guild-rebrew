

#include "Develop/Units/d3/d3_object.h"

#if defined(REBREW_GOLD)
/* Native Gold callback413634 calls color setter413550. */
void __cdecl d3_SetObjectColor(char*, char, char, char);
#define d3_SetObjectColorRgb d3_SetObjectColor
#endif


/* ADDRESS: GOLDDE 0x00413220 */
char __cdecl d3_SetObjectColorBytes(char* object, char* rgb)
{
	d3_SetObjectColorRgb(object, rgb[0], rgb[1], rgb[2]);
	return 1;
}
