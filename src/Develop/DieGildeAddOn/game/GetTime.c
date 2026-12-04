#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"

#ifdef REBREW_GOLD
/* shortcut: Gold excludes the shared tick declaration; remove after its header contract is reconciled. */
extern volatile int gm_GameTicks;
#endif

/* ADDRESS: GOLDDE 0x0040b2d0 */
int GetTime(void)
{
    return gm_GameTicks * tb_TimerDelay;
}
