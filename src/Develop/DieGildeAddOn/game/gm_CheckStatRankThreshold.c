/* gm_CheckStatRankThreshold -- gm_GetOppositeStatIndex(a[0x164]) >= b[0x14]. */

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004a29f0 */
/* ADDRESS: GOLDDE 0x004b4590 */
int gm_CheckStatRankThreshold(char* a, char* b, int u)
{
	(void) u;
	return gm_GetOppositeStatIndex((unsigned char) a[0x164]) >= *(int*) (b + 0x14);
}
