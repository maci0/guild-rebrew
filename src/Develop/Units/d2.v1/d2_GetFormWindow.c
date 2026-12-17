/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D2_FORM_RECORD d2_Forms[];

/* ADDRESS: GOLDTL 0x00472830 */
/* ADDRESS: GOLDDETL 0x004659f0 */
int d2_GetFormWindow(int formIndex, int windowIndex)
{
	if (windowIndex > *(int*) (((char*) d2_Forms) + formIndex * 0x2bc + 0x184) || windowIndex < 0) {
		return -1;
	}
	return ((int*) (((char*) d2_Forms) + formIndex * 0x2bc + 4))[windowIndex];
}
