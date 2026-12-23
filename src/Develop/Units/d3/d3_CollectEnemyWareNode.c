#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_CollectedNodes[];

int strncmp(char*, char*, int);

/* ADDRESS: GOLDDETL 0x004c08a0 */
char d3_CollectEnemyWareNode(char* node, char* entity)
{
	unsigned short* w;

	w = *(unsigned short**) (entity + 0x16c);
	if (strncmp(node, "WARE_", 5) == 0 && *(int*) (*(char**) (node + 0x204) + 0xa) != *w) {
		d3_CollectedNodes[d3_CollectedNodeCount] = node;
		d3_CollectedNodeCount++;
	}
	return 1;
}
