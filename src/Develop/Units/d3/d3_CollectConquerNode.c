#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_68b820[];
extern char* g_9b46c0[];
/* d3_CollectConquerNode — register the game in the pending table unless it exists. */

int __cdecl strncmp(int, int, int);

/* ADDRESS: GOLD 0x004d2650 */
/* ADDRESS: GOLDTL 0x004d36b0 */
/* ADDRESS: GOLDDE 0x004c09a0 */
char __cdecl d3_CollectConquerNode(int node)
{
	int index;

	if (strncmp(node, (int) &g_68b820, 0xa) == 0) {
		index = *&g_772f10;
		*(int*) ((int) &g_9b46c0 + index * 4) = node;
		*&g_772f10 = index + 1;
	}
	return 1;
}
