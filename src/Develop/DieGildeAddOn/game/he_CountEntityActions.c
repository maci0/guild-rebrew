


#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);

/* ADDRESS: GOLDDE 0x005423e0 */
int __cdecl he_CountEntityActions(unsigned short* e, char* b, int* out)
{
	int n;
	HE_ACTION_RECORD* r;

	n = 0;
	r = he_StartHandlungSearch(2, 2, *e, n, 0x35);
	while (r != 0) {
		if (*(int*) (b + 4) == r->f_bc) {
			return 0;
		}
		r = he_fn_Handlung();
		n++;
	}
	if (out != 0) {
		*out = n;
	}
	return 1;
}
