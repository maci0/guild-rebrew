/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00472770 */
/* ADDRESS: GOLDDETL 0x00465930 */
/* ADDRESS: GOLDDE 0x00475f40 */
void d2_SetBildArgument(int i, int v)
{
#ifdef REBREW_GOLD
	*(int*) (d2_BildArgument2 + d2_Controls[i].bild_offset * 0x160) = v;
#else
	*(int*) (d2_BildArgument2 + *(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[i].value_088)) * 0x160) = v;
#endif
}
