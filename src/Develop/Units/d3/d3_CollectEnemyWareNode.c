#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_CollectedNodes[];

int strncmp(char*, char*, int);

/* Entity of a scene object. */
#ifdef REBREW_GOLD
#define OBJECT_ENTITY_OFF 0x200
#else
#define OBJECT_ENTITY_OFF 0x204
#endif

/* ADDRESS: GOLD 0x004d2550 */
/* ADDRESS: GOLDDETL 0x004c08a0 */
/* ADDRESS: GOLDDE 0x004d2550 */
char d3_CollectEnemyWareNode(char* node, char* entity)
{
	unsigned short* w;

	w = *(unsigned short**) (entity + 0x16c);
	if (strncmp(node, "WARE_", 5) == 0 && *(int*) (*(char**) (node + OBJECT_ENTITY_OFF) + 0xa) != *w) {
		d3_CollectedNodes[d3_CollectedNodeCount] = node;
		d3_CollectedNodeCount++;
	}
	return 1;
}
