#ifdef REBREW_GOLD
#include "Develop/client_types.h"
extern D2_FORM_RECORD d2_Forms[];
/* ADDRESS: GOLD 0x00475fe0 */
/* ADDRESS: GOLDDE 0x00475ff0 */
int d2_GetFormWindow(int form_id, int window_index)
{
	if (window_index > *(int*) (((int) d2_Forms + 0x184) + form_id * 171 * 4) || window_index < 0) {
		return -1;
	}
	return *(int*) (((int) d2_Forms + 0x4) + (window_index + form_id * 171) * 4);
}
#else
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
#endif
