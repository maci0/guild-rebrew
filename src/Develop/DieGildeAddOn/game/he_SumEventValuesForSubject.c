#include "he_tables.h"

/* ADDRESS: GOLDDETL 0x0052d5a0 */
/* ADDRESS: GOLDDE 0x0053ef80 */
int he_SumEventValuesForSubject(int k)
{
	int sum;
	int i;

	sum = 0;
	for (i = 0; i < 0x100; i++) {
		if (he_ApEvents[i].health_delta != 0 && he_ApEvents[i].subject_slot_index == k) {
			sum += he_ApEvents[i].health_delta;
		}
	}
	return sum;
}
