/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00475e30 */
/* ADDRESS: GOLDDE 0x00475e40 */
void d2_SetElementEnabledVisibility(int idx, int flag)
{
	if (idx != -1) {
		d2_Controls[idx].hidden = (flag == 0);
		*(int*) ((char*) (d2_Controls + idx) + 0x50) = (flag == 0);
	}
}
