/* clang-format off */
#include "gm_torture_multiplier.h"
/* clang-format on */

extern GM_TORTURE_MULTIPLIER gm_TortureMultipliers[7];

/* ADDRESS: GOLDTL 0x00493f50 */
/* ADDRESS: GOLDDETL 0x00482d30 */
/* ADDRESS: GOLDDE 0x004948c0 */
GM_TORTURE_MULTIPLIER* gm_LookupTortureRecord(int key)
{
	int i;

	for (i = 0; i < 7; i++) {
		if (gm_TortureMultipliers[i].key == key) {
			return &gm_TortureMultipliers[i];
		}
	}
	return 0;
}
