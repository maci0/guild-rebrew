/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_FreeSkyDome(void*);

/* ADDRESS: GOLDDETL 0x0044f380 */
void d3_DestroySkySystem(void)
{
	if (*&d3_ActiveSky != 0) {
		d3_FreeSkyDome((void*) *&d3_ActiveSky);
		*&d3_ActiveSky = 0;
	}
}
