#include "Develop/DieGildeAddOn/game/client_timer.h"
typedef unsigned int (__stdcall* TIME_GET_DEV_CAPS_FN)(void*, unsigned int);
typedef unsigned int (__stdcall* TIME_BEGIN_PERIOD_FN)(unsigned int);
typedef int (__stdcall* TIME_SET_EVENT_FN)(unsigned int, unsigned int, void*, unsigned long, unsigned int);
extern unsigned int tb_TimeCaps[2];
extern TIME_GET_DEV_CAPS_FN imp_timeGetDevCaps;
extern TIME_BEGIN_PERIOD_FN imp_timeBeginPeriod;
extern TIME_SET_EVENT_FN imp_timeSetEvent;
extern unsigned int (__stdcall *imp_timeGetTime)(void);


void srand(unsigned int);

/* ADDRESS: GOLDDE 0x00427bb0 */
int tb_StartTimer(unsigned int delay, int oneshot)
{
	imp_timeGetDevCaps(tb_TimeCaps, 8);
	imp_timeBeginPeriod(tb_TimeCaps[0] + 5);
	if (delay < tb_TimeCaps[0]) {
		return 0;
	}
	tb_TimerDelay = delay;
	tb_TimerOneshot = oneshot;
	if (oneshot) {
		tb_TimerId = imp_timeSetEvent(delay, tb_TimeCaps[0] + 5, tb_TimerCallback, 0, 0);
	} else {
		tb_TimerId = imp_timeSetEvent(delay, tb_TimeCaps[0] + 5, tb_TimerCallback, 0, 1);
	}
	if (tb_TimerId == 0) {
		return 0;
	}
	srand(imp_timeGetTime());
	return 1;
}
unsigned char _dpad_1052bd0[120];
