/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0040b2d0 */
/* ADDRESS: GOLDDE 0x0040b5a0 */
int GetTime(void)
{
	return gm_GameTicks * tb_TimerDelay;
}
