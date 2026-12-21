#include "Develop/DieGildeAddOn/game/client_timer.h"
/* ADDRESS: GOLD 0x0042e9d0 */
/* ADDRESS: GOLDTL 0x0042def0 */
/* ADDRESS: GOLDDETL 0x00427cc0 */
/* ADDRESS: GOLDDE 0x0042e9d0 */
int tb_CloseFunction(TIMER_CALLBACK callback)
{
	int i;
	TIMER_CALLBACK_SLOT* a;

	/* Native uses a signed address comparison; the cursor stays a pointer. */
	for (i = 0, a = tb_TimerCallbacks; (int) a < (int) (tb_TimerCallbacks + 32); a++, i++) {
		if (a->funktion == callback) {
			tb_TimerCallbacks[i].funktion = 0;
			return 1;
		}
	}
	return 0;
}
