#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/Error/error_message.h"

/* ADDRESS: GOLDDETL 0x00427c60 */
/* ADDRESS: GOLDDE 0x0042e970 */
int tb_OpenFunction(TIMER_CALLBACK a, unsigned int b)
{
	int i;

	i = 0;
	while (tb_TimerCallbacks[i++].funktion != 0 && i < 32) {
	}
	if (i > 32) {
		ReportMessage("tb_OpenFunction: Too many TimeBaseProcs!");
		return 0;
	}
	i--;
	tb_TimerCallbacks[i].funktion = a;
	tb_TimerCallbacks[i].periode = b;
	tb_TimerCallbacks[i].pausiert = 0;
	return 1;
}
