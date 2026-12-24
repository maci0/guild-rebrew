/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

extern D2_FORM_RECORD d2_Forms[];

/* ADDRESS: GOLD 0x00475fe0 */
/* ADDRESS: GOLDTL 0x00472830 */
/* ADDRESS: GOLDDETL 0x004659f0 */
/* ADDRESS: GOLDDE 0x00475ff0 */
int d2_GetFormWindow(int formIndex, int windowIndex)
{
	if (windowIndex > *(int*) ((char*) d2_Forms + formIndex * D2_FORM_SIZE + 0x184) || windowIndex < 0) {
		return -1;
	}
	return ((int*) ((char*) d2_Forms + formIndex * D2_FORM_SIZE + 4))[windowIndex];
}
