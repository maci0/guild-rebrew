#include "Develop/DieGildeAddOn/game/he_action_record.h"
int gm_StartFilteredEntitySearch(int, int, int);

/* ADDRESS: GOLDDETL 0x00563610 */
/* ADDRESS: GOLDDE 0x00574fe0 */
int he_FindNextTargetBuilding0a1(char* e)
{
	int idx;
	int n;
	int r;

	idx = ((HE_ACTION_RECORD*) e)->f_bc;
	r = 0;
	n = 3;
	do {
		if (n == 0) {
			break;
		}
		r = gm_StartFilteredEntitySearch(1, 5, *(unsigned short*) (e + idx * 2 + 0xc0));
		n--;
		idx = idx % 4 + 1;
	} while (r == 0);
	return r;
}
