/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

#ifdef REBREW_GOLD
#define CREATE_ELEMENT d2_CreateGuiElement
#else
#define CREATE_ELEMENT d2_CreateElementCore
#endif
int CREATE_ELEMENT(D2_COORD x, D2_COORD y, int resourceId);

/* ADDRESS: GOLDTL 0x00469c30 */
/* ADDRESS: GOLDDETL 0x0045d550 */
/* ADDRESS: GOLDDE 0x0046cd80 */
int d2_CreateElement(D2_COORD x, D2_COORD y, int resourceId)
{
	return CREATE_ELEMENT(x, y, resourceId);
}
