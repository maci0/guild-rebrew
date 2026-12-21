#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);

/* ADDRESS: GOLDDETL 0x00561830 */
/* ADDRESS: GOLDDE 0x00573200 */
int he_HasActiveGrabpflege(char* p, int a, int b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(2, 3, *(int*) (p + 1), 0, 0x8d); r != 0; r = he_fn_Handlung()) {
		if (r->f_b0 == a && r->f_b4.u8 == b) {
			return 1;
		}
	}
	return 0;
}
