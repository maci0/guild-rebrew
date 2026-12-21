/* clang-format off */
#include "Develop/DieGildeAddOn/game/cutscene_clock.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004e4a60 */
/* ADDRESS: GOLDDETL 0x004d1400 */
/* ADDRESS: GOLDDE 0x004e3210 */
void cut_UpdateClock(void)
{
	cut_ClockExpired = cut_CurrentTick > cut_ClockDeadline;
	cut_CurrentTick++;
}
