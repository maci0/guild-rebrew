#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;


/* ADDRESS: GOLD 0x00552e80 */
/* ADDRESS: GOLDTL 0x0055afb0 */
/* ADDRESS: GOLDDE 0x00541260 */
void __cdecl he_InitTitleAward(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0xac) = gm_GameTime;
	*(int*) (o + 0x70) = 0;
}
