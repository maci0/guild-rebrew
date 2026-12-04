


#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sp_ESCAPE[];

int __cdecl strcmpi(char*, char*);

/* ADDRESS: GOLDDE 0x004c07a0 */
char __cdecl d3_CollectEscapePointsCallback(char* name, char** arr)
{
	if (strcmpi(name, str_sp_ESCAPE) == 0) {
		arr[d3_CollectedNodeCount] = name;
		d3_CollectedNodeCount++;
	}
	return 1;
}
