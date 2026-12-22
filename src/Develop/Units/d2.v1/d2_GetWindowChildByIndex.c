#include "Develop/client_types.h"
extern D2_FORM_RECORD d2_Forms[];
/* ADDRESS: GOLD 0x00475fe0 */
/* ADDRESS: GOLDDE 0x00475ff0 */
int d2_GetWindowChildByIndex(int form_id, int window_index)
{
	if (window_index > *(int*) (((int) d2_Forms + 0x184) + form_id * 171 * 4) || window_index < 0) {
		return -1;
	}
	return *(int*) (((int) d2_Forms + 0x4) + (window_index + form_id * 171) * 4);
}
