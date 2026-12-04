#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>


#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00478860 */
void __cdecl d2_SetMouseTooltip(char* text)
{
	strcpy(d2_HoverTextBuffer, text);
}
#else
extern char d2_HoverTextBuffer[];

/* ADDRESS: GOLDTL 0x00475220 */
/* ADDRESS: GOLDDE 0x00467f20 */
void __cdecl d2_SetMouseTooltip(char* text)
{
	strcpy(d2_HoverTextBuffer, text);
}
#endif
