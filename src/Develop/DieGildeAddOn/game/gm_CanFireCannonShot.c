/* clang-format off */
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int gm_SumQueryEntryValues(int, unsigned char);

/* ADDRESS: GOLD 0x004ef090 */
/* ADDRESS: GOLDTL 0x004f0ff0 */
/* ADDRESS: GOLDDETL 0x004dd260 */
/* ADDRESS: GOLDDE 0x004ef090 */
int gm_CanFireCannonShot(char* obj, int a1, int a2, int a3, int* out1, int* out2)
{
	int c1;
	int c2;
	int c3;

	c1 = __max(__min(a1, 4), 0);
	c2 = __max(__min(a2, 0x64), 0);
	c3 = __max(__min(a3, 3), 1);
	*out1 = c1 + 2;
	*out2 = (((float) c2 * 2.0f + 500.0f) * ((float) c1 * 0.25f + 1.0f) * c3 * 32.0f);
	if (*(int*) (obj + 0x194) >= *out1 && gm_SumQueryEntryValues(*(int*) (obj + 0x178), gm_ActiveTownIndex) >= *out2) {
		return 1;
	}
	return 0;
}
