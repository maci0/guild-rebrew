/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
/* clang-format on */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00478860 */
/* ADDRESS: GOLDDE 0x00478870 */
void d2_SetMouseTooltip(char* text)
{
	strcpy(d2_HoverTextBuffer, text);
}
#else

/* ADDRESS: GOLDTL 0x00475220 */
/* ADDRESS: GOLDDETL 0x00467f20 */
void d2_SetMouseTooltip(char* text)
{
	strcpy(d2_HoverTextBuffer, text);
}
#endif
