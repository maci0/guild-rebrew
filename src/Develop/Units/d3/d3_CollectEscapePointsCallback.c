#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sp_ESCAPE[];

int strcmpi(char*, char*);

/* ADDRESS: GOLDDETL 0x004c07a0 */
/* ADDRESS: GOLDDE 0x004d2450 */
char d3_CollectEscapePointsCallback(char* name, char** arr)
{
	if (strcmpi(name, str_sp_ESCAPE) == 0) {
		arr[d3_CollectedNodeCount] = name;
		d3_CollectedNodeCount++;
	}
	return 1;
}
