#include "Develop/DieGildeAddOn/game/game_data.h"
/* d3_ParseMatUOffset — store the current value into the record's 0xd4 slot. */

void* __cdecl strtok(int, int);
float __cdecl atof(void*);

/* ADDRESS: GOLD 0x0044ea60 */
/* ADDRESS: GOLDTL 0x0044d2d0 */
/* ADDRESS: GOLDDE 0x00443080 */
void __cdecl d3_ParseMatUOffset(int unused, int ctx)
{
	char* base;
	float value;

	value = atof(strtok(0, (int) &str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd4) = value;
}
