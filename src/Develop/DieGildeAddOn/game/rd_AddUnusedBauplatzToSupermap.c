/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

int d3_CollectUnusedSceneObjects(int, int*);

/* ADDRESS: GOLDTL 0x004bdd40 */
/* ADDRESS: GOLDDETL 0x004ab8c0 */
/* ADDRESS: GOLDDE 0x004bd4a0 */
void rd_AddUnusedBauplatzToSupermap(int ctx)
{
	int list[256];
	int n;
	int i;

	memset(list, 0, sizeof(list));
	n = d3_CollectUnusedSceneObjects(0, list);
	if (n != 0) {
		for (i = 0; i < n; i++) {
			if (list[i] != 0) {
				rd_AllBauplatzToSupermap((char**) ctx, (char*) list[i]);
			}
		}
	}
}
