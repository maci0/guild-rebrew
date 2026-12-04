#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_ActiveRain;
/* d3_DestroySceneRain — release the global handle when the status slot is clear. */
void __cdecl d3_DestroyRain(int);

/* ADDRESS: GOLDTL 0x004e4c60 */
/* ADDRESS: GOLDDE 0x004d15e0 */
void __cdecl d3_DestroySceneRain(void)
{
	if (*&cut_SkipMode == 0) {
		d3_DestroyRain(*&d3_ActiveRain);
		*&d3_ActiveRain = 0;
	}
}
