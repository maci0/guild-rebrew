#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl d3_FreeSkyDome(void*);

/* ADDRESS: GOLDDE 0x0044f380 */
void __cdecl d3_DestroySkySystem(void)
{
	if (*&g_6b89c0 != 0) {
		d3_FreeSkyDome((void*) *&g_6b89c0);
		*&g_6b89c0 = 0;
	}
}
