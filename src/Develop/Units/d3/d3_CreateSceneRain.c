#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_ActiveRain;

int d3_CreateRain(int);

/* ADDRESS: GOLDDETL 0x004d15c0 */
void d3_CreateSceneRain(int count)
{
	if (*&cut_SkipMode == 0) {
		*&d3_ActiveRain = d3_CreateRain(count);
	}
}
