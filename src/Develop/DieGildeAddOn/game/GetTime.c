/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
/* clang-format on */

#ifdef REBREW_GOLD
/* shortcut: Gold excludes the shared tick declaration; remove after its header contract is reconciled. */
extern volatile int gm_GameTicks;
#endif

/* ADDRESS: GOLDDETL 0x0040b2d0 */
int GetTime(void)
{
	return gm_GameTicks * tb_TimerDelay;
}
