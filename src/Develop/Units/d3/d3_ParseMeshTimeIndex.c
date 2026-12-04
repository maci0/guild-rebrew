#include "Develop/DieGildeAddOn/game/game_data.h"

void* strtok(int, void*);
int atoi(void*);

/* ADDRESS: GOLDDE 0x00443310 */
void d3_ParseMeshTimeIndex(int unused, char* out)
{
	void* p;

	p = strtok(0, " ");
	*(int*) (out + 4) = atoi(p);
}
