/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_placement.h"
/* clang-format on */

/* SIZE 0x50 */
typedef struct {
	char name[0x20];
	int ids[12];
} Entry;

extern Entry lc_BauplatzPrefixes[15];

/* ADDRESS: GOLDDETL 0x0057d7a0 */
/* ADDRESS: GOLDDE 0x0058f640 */
int lc_GetBauplatzPrefix(int key, char* out)
{
	int i;
	int j;
	int* p;

	for (i = 0; i < 15; i++) {
		for (j = 0, p = lc_BauplatzPrefixes[i].ids; j < 12; j++, p++) {
			if (*p == key) {
				strcpy(out, lc_BauplatzPrefixes[i].name);
				return 1;
			}
		}
	}
	return 0;
}
