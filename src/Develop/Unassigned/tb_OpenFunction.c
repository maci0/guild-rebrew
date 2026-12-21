#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/Error/error_message.h"
extern char str_tb_OpenFunction_Too_many_TimeBaseProcs[];

/* ADDRESS: GOLDDETL 0x00427c60 */
/* ADDRESS: GOLDDE 0x0042e970 */
int tb_OpenFunction(TIMER_CALLBACK a, unsigned int b)
{
	int i;

	i = 0;
	while (tb_TimerCallbacks[i++].funktion != 0 && i < 32) {
	}
	if (i > 32) {
		ReportClientMessage(str_tb_OpenFunction_Too_many_TimeBaseProcs);
		return 0;
	}
	i--;
	tb_TimerCallbacks[i].funktion = a;
	tb_TimerCallbacks[i].periode = b;
	tb_TimerCallbacks[i].pausiert = 0;
	return 1;
}
