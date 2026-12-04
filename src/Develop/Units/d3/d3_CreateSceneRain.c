#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_ActiveRain;

int __cdecl d3_CreateRain(int);

/* ADDRESS: GOLDDE 0x004d15c0 */
void __cdecl d3_CreateSceneRain(int a1)
{
	if (*&cut_SkipMode == 0) {
		*&d3_ActiveRain = d3_CreateRain(a1);
	}
}
