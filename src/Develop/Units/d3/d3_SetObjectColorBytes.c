/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* Native Gold callback413634 calls color setter413550. */
void d3_SetObjectColor(char*, char, char, char);
#define d3_SetObjectColorRgb d3_SetObjectColor
#endif

/* ADDRESS: GOLDDETL 0x00413220 */
char d3_SetObjectColorBytes(char* object, char* rgb)
{
	d3_SetObjectColorRgb(object, rgb[0], rgb[1], rgb[2]);
	return 1;
}
