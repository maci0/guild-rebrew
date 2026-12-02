#include "Develop/DieGildeAddOn/game/game_data.h"

void* __cdecl strtok(int, void*);
int __cdecl atoi(void*);

/* ADDRESS: GOLDDE 0x00443310 */
void __cdecl d3_ParseMeshTimeIndex(int unused, char* out)
{
	void* p;

	p = strtok(0, (void*) " ");
	*(int*) (out + 4) = atoi(p);
}
