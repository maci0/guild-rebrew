#include "Develop/DieGildeAddOn/game/client_straftat.h"

/* ADDRESS: GOLDTL 0x004f5bf0 */
int gm_FindStraftatIndex(unsigned int key, int start)
{
	int r;
	int i;

	r = -1;
	if (start < 0 || start >= 0x200) {
		return -2;
	}
	if (key < 2) {
		return -3;
	}
	for (i = start; i < 0x200; i++) {
		if (cm_CrimeRecords[i].state == key) {
			r = i;
			break;
		}
	}
	return r;
}
