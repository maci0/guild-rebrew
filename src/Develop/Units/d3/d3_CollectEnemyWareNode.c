#ifdef REBREW_GOLD
int strncmp(const char*, const char*, unsigned int);

extern int d3_CollectedNodeCount;
extern char* d3_CollectedNodes[];

/* ADDRESS: GOLD 0x004d2550 */
/* ADDRESS: GOLDDE 0x004d2550 */
char d3_CollectEnemyWareNode(char* s, int b)
{
	unsigned short w;
	int slot;
	char* rec;
	int inner;

	inner = *(int*) (b + 0x16c);
	if (strncmp(s, "WARE_", 5) == 0) {
		rec = *(char**) (s + 0x200);
		w = *(unsigned short*) inner;
		if (*(int*) (rec + 0xa) != w) {
			slot = d3_CollectedNodeCount;
			d3_CollectedNodes[slot] = s;
			d3_CollectedNodeCount = slot + 1;
		}
	}
	return 1;
}
#else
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
#endif
