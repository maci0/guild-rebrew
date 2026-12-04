#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl d3_FreeSkyDome(void*);

/* ADDRESS: GOLDDE 0x0044f380 */
void __cdecl d3_DestroySkySystem(void)
{
	if (*&d3_ActiveSky != 0) {
		d3_FreeSkyDome((void*) *&d3_ActiveSky);
		*&d3_ActiveSky = 0;
	}
}
