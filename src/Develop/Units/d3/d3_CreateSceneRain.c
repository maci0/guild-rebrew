#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_772f6c;

int d3_CreateRain(int);

/* ADDRESS: GOLDDE 0x004d15c0 */
void d3_CreateSceneRain(int a1)
{
	if (*&cut_SkipMode == 0) {
		*&g_772f6c = d3_CreateRain(a1);
	}
}
