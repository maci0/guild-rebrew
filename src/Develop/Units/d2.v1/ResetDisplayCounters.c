/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004664c0 */
/* ADDRESS: GOLDDE 0x00476c70 */
void ResetDisplayCounters(void)
{
	int i;
	for (i = 0; i < 6; i++) {
		d2_DisplayCounters[i].val = 0;
		d2_DisplayCounters[i].key = -1;
	}
}
