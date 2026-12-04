#include "Develop/DieGildeAddOn/game/game_data.h"
/* d3_ParseMatVOffset — store the current value into the record's 0xd8 slot. */

void* __cdecl strtok(int, int);
float __cdecl atof(void*);

/* ADDRESS: GOLD 0x0044eaa0 */
/* ADDRESS: GOLDTL 0x0044d310 */
/* ADDRESS: GOLDDE 0x004430c0 */
void __cdecl d3_ParseMatVOffset(int unused, int ctx)
{
	char* base;
	float value;

	value = atof(strtok(0, (int) &str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd8) = value;
}
