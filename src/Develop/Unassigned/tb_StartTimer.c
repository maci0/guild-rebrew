/* clang-format off */
#include <stdlib.h>

#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
__declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void*, unsigned int);
__declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int);
__declspec(dllimport) unsigned int __stdcall timeSetEvent(
	unsigned int,
	unsigned int,
	void*,
	unsigned long,
	unsigned int
);
__declspec(dllimport) unsigned int __stdcall timeGetTime(void);

/* ADDRESS: GOLDDETL 0x00427bb0 */
/* ADDRESS: GOLDDE 0x0042e8c0 */
int tb_StartTimer(unsigned int delay, int oneshot)
{
	timeGetDevCaps(tb_TimeCaps, 8);
	timeBeginPeriod(tb_TimeCaps[0] + 5);
	if (delay < tb_TimeCaps[0]) {
		return 0;
	}
	tb_TimerDelay = delay;
	tb_TimerOneshot = oneshot;
	if (oneshot) {
		tb_TimerId = timeSetEvent(delay, tb_TimeCaps[0] + 5, tb_TimerCallback, 0, 0);
	}
	else {
		tb_TimerId = timeSetEvent(delay, tb_TimeCaps[0] + 5, tb_TimerCallback, 0, 1);
	}
	if (tb_TimerId == 0) {
		return 0;
	}
	srand(timeGetTime());
	return 1;
}
unsigned char _dpad_1052bd0[120];
