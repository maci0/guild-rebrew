/* clang-format off */
#include "gm_torture_multiplier.h"
/* clang-format on */

const GM_TORTURE_MULTIPLIER gm_TortureMultipliers[7] = {
	{0, 10, 20.0f, 40.0f},
	{1, 13, 40.0f, 60.0f},
	{2, 16, 60.0f, 80.0f},
	{3, 19, 80.0f, 100.0f},
	{4, 23, 100.0f, 120.0f},
	{5, 27, 120.0f, 140.0f},
	{6, 32, 140.0f, 160.0f},
};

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
