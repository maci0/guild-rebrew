#include "he_tables.h"

/* ADDRESS: GOLDDETL 0x0052d5d0 */
/* ADDRESS: GOLDDE 0x0053efb0 */
int he_SumEventCostsForSubject(int k)
{
	int sum;
	int i;

	sum = 0;
	for (i = 0; i < 0x100; i++) {
		if (he_ApEvents[i].currency_delta != 0 && he_ApEvents[i].subject_slot_index == k) {
			sum += he_ApEvents[i].currency_delta;
		}
	}
	return sum;
}
