/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLD 0x00552e80 */
/* ADDRESS: GOLDTL 0x0055afb0 */
/* ADDRESS: GOLDDETL 0x00541260 */
/* ADDRESS: GOLDDE 0x00552c30 */
void he_InitTitleAward(char* o)
{
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0xac) = gm_GameTime;
	*(int*) (o + 0x70) = 0;
}
