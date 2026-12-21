#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sp_CONQUER[];
extern char* d3_CollectedNodes[];
/* d3_CollectConquerNode -- register the game in the pending table unless it exists. */

int strncmp(int, int, int);

/* ADDRESS: GOLD 0x004d2650 */
/* ADDRESS: GOLDTL 0x004d36b0 */
/* ADDRESS: GOLDDETL 0x004c09a0 */
/* ADDRESS: GOLDDE 0x004d2650 */
char d3_CollectConquerNode(int node)
{
	int index;

	if (strncmp(node, (int) &str_sp_CONQUER, 0xa) == 0) {
		index = *&d3_CollectedNodeCount;
		*(int*) ((int) &d3_CollectedNodes + index * 4) = node;
		*&d3_CollectedNodeCount = index + 1;
	}
	return 1;
}
