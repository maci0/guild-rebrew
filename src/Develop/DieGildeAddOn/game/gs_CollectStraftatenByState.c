#include "Develop/DieGildeAddOn/game/client_straftat.h"

/* ADDRESS: GOLDDETL 0x004e17e0 */
/* ADDRESS: GOLDDE 0x004f3610 */
int gs_CollectStraftatenByState(int state, int* out)
{
	int count;
	int i;
	int p;

	count = 0;
	i = 0;
	for (p = (int) &cm_CrimeRecords[0].state; p < (int) &cm_CrimeRecords[0x200].state; p += sizeof(STRAFTAT_RECORD)) {
		if (count >= 0x20) {
			break;
		}
		if (*(int*) p == state) {
			out[count] = i;
			count++;
		}
		i++;
	}
	return count;
}
