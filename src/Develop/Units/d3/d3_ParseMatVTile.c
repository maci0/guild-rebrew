#include "Develop/DieGildeAddOn/game/game_data.h"
/* d3_ParseMatVTile — store the current value into the record's 0xd0 slot. */

void* __cdecl strtok(int, int);
float __cdecl atof(void*);

/* ADDRESS: GOLD 0x0044ea20 */
/* ADDRESS: GOLDTL 0x0044d290 */
/* ADDRESS: GOLDDE 0x00443040 */
void __cdecl d3_ParseMatVTile(int unused, int ctx)
{
	char* base;
	float value;

	value = atof(strtok(0, (int) &str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd0) = value;
}
