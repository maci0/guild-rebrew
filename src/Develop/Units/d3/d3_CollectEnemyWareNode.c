

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_CollectedNodes[];
extern char str_WARE_[];

int __cdecl strncmp(char*, char*, int);

/* ADDRESS: GOLDDE 0x004c08a0 */
char __cdecl d3_CollectEnemyWareNode(char* node, char* entity)
{
	unsigned short* w;

	w = *(unsigned short**) (entity + 0x16c);
	if (strncmp(node, str_WARE_, 5) == 0 && *(int*) (*(char**) (node + 0x204) + 0xa) != *w) {
		d3_CollectedNodes[d3_CollectedNodeCount] = node;
		d3_CollectedNodeCount++;
	}
	return 1;
}
