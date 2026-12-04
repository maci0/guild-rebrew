#include "Develop/DieGildeAddOn/game/game_data.h"


int __cdecl strtok(int, void*);
int __cdecl atoi(int);

/* ADDRESS: GOLDDE 0x00442f80 */
/* ADDRESS: GOLD 0x0044e960 */
void __cdecl d3_ParseMatNoMipMap(int unused, char* ctx)
{
	char v;

	v = atoi(strtok(0, (void*) &str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc4) = v;
}
