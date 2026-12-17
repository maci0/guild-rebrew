/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"


#include <string.h>

#include "Develop/DieGildeAddOn/game/client_timer.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0050f170 */
void main_InitFrameProfile(void)
{
	tb_OpenFunction(main_SampleFrameCounter, 0x47);
	memset(sv_EntityGreyTintFlags, 0, 0x300);
	memset(d3_ActiveBombs, 0, 0x100);
}
