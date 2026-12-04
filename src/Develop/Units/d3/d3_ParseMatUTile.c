#include "Develop/DieGildeAddOn/game/game_data.h"


int __cdecl strtok(int, void*);
float __cdecl atof(int);

/* ADDRESS: GOLDDE 0x00443000 */
/* ADDRESS: GOLD 0x0044e9e0 */
void __cdecl d3_ParseMatUTile(int unused, char* ctx)
{
	*(float*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xcc) = atof(strtok(0, (void*) &str_space));
}
