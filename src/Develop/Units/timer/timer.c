/* clang-format off */
#define timeBeginPeriod timeBeginPeriod_in_header
#define timeEndPeriod timeEndPeriod_in_header
#define timeGetDevCaps timeGetDevCaps_in_header
#define timeGetTime timeGetTime_in_header
#define timeKillEvent timeKillEvent_in_header
#define timeSetEvent timeSetEvent_in_header
#include <stdlib.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error_message.h"
#undef timeBeginPeriod
#undef timeEndPeriod
#undef timeGetDevCaps
#undef timeGetTime
#undef timeKillEvent
#undef timeSetEvent
/* clang-format on */

typedef void(__stdcall* MM_TIMER_CALLBACK)(unsigned int, unsigned int, unsigned long, unsigned long, unsigned long);

extern volatile int tb_TimerInCallback;
extern volatile int tb_AnimationTicks;
extern volatile int tb_HalfRateTicks;
extern volatile char tb_SlowMotionEnabled;
extern volatile int tb_SlowMotionSubTicks;
__declspec(dllimport) unsigned int __stdcall timeSetEvent(
	unsigned int,
	unsigned int,
	MM_TIMER_CALLBACK,
	unsigned long,
	unsigned int
);
__declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void*, unsigned int);
__declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int);
__declspec(dllimport) unsigned int __stdcall timeGetTime(void);
__declspec(dllimport) unsigned int __stdcall timeKillEvent(unsigned int);
__declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int);

int tb_TimerId = 0;

#if defined(REBREW_GOLD)
int g_6333cc = 0;
volatile int g_6333d0 = 0;
#endif

#if !defined(REBREW_GOLD)
volatile int gm_GameTicks = 0;
volatile int tb_AnimationTicks = 0;
#endif
volatile int tb_HalfRateTicks = 0;

#if defined(REBREW_GOLD)
volatile int tb_TimerTicks = 0;
#endif

#if !defined(REBREW_GOLD)
int g_6b7fb8 = 0;
#endif
volatile int tb_TimerInCallback = 0;
volatile int tb_TimerPaused = 0;
volatile int tb_TimerOneshot = 0;
volatile char tb_SlowMotionEnabled = 0;
volatile int tb_SlowMotionSubTicks = 0;
unsigned int tb_TimeCaps[2];
unsigned int tb_TimerDelay;
TIMER_CALLBACK_SLOT tb_TimerCallbacks[32];
int hst_CommandlineErrorFlag;

/* Multimedia timer tick: runs the periodic callbacks and re-arms the
 * one-shot timer. */
/* ADDRESS: GOLD 0x0042e7b0 */
/* ADDRESS: GOLDTL 0x0042dcd0 */
/* ADDRESS: GOLDDETL 0x00427aa0 */
/* ADDRESS: GOLDDE 0x0042e7b0 */
void __stdcall tb_TimerCallback(
	unsigned int id,
	unsigned int msg,
	unsigned long user,
	unsigned long dw1,
	unsigned long dw2
)
{
	int i;
	int tick;

	if (tb_TimerInCallback != 0) {
		return;
	}
	tick = tb_TimerTicks;
	tb_TimerInCallback = 1;
	tb_TimerTicks = tick + 1;
	if (tb_TimerPaused == 0) {
		for (i = 0; i < 32; i++) {
			if (tb_TimerCallbacks[i].funktion != 0 && (unsigned int) gm_GameTicks % tb_TimerCallbacks[i].periode == 0 &&
				tb_TimerCallbacks[i].pausiert == 0) {
				tb_TimerCallbacks[i].funktion();
			}
		}
		if ((unsigned int) gm_GameTicks % 3 == 0) {
			tb_AnimationTicks++;
		}
		if ((unsigned int) gm_GameTicks & 1) {
			tb_HalfRateTicks++;
		}
		if (tb_SlowMotionEnabled != 0) {
			tick = tb_SlowMotionSubTicks;
			tb_SlowMotionSubTicks = ++tick;
			if (tick % 20 == 0) {
				gm_GameTicks = (unsigned int) gm_GameTicks + 1;
			}
		}
		else {
			gm_GameTicks = (unsigned int) gm_GameTicks + 1;
		}
	}
	if (tb_TimerOneshot != 0) {
		(*(unsigned int*) &tb_TimerId) = timeSetEvent(tb_TimerDelay, (*tb_TimeCaps) + 5, tb_TimerCallback, 0, 0);
	}
	tb_TimerInCallback = 0;
}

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
		tb_TimerId = ((unsigned int(__stdcall*)(unsigned int, unsigned int, void*, unsigned long, unsigned int))
						  timeSetEvent)(delay, tb_TimeCaps[0] + 5, tb_TimerCallback, 0, 0);
	}
	else {
		tb_TimerId = ((unsigned int(__stdcall*)(unsigned int, unsigned int, void*, unsigned long, unsigned int))
						  timeSetEvent)(delay, tb_TimeCaps[0] + 5, tb_TimerCallback, 0, 1);
	}
	if (tb_TimerId == 0) {
		return 0;
	}
	srand(timeGetTime());
	return 1;
}

/* ADDRESS: GOLDTL 0x0042de60 */
/* ADDRESS: GOLDDETL 0x00427c30 */
/* ADDRESS: GOLDDE 0x0042e940 */
void tb_ShutdownTimer(void)
{
	int r;

	if (*(int*) &tb_TimerId != 0) {
		r = timeKillEvent(*(int*) &tb_TimerId);
		if (r == 0) {
			*(int*) &tb_TimerId = r;
		}
	}
	timeEndPeriod(*(int*) &tb_TimeCaps + 5);
}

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

/* ADDRESS: GOLDDETL 0x00427d00 */
/* ADDRESS: GOLDDE 0x0042ea10 */
int tb_SetCallbackPaused(TIMER_CALLBACK callback, int paused)
{
	int i;
	TIMER_CALLBACK_SLOT* a;

	/* Native uses a signed address comparison; the cursor stays a pointer. */
	for (i = 0, a = tb_TimerCallbacks; (int) a < (int) (tb_TimerCallbacks + 32); a++, i++) {
		if (a->funktion == callback) {
			tb_TimerCallbacks[i].pausiert = paused;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0042ea50 */
/* ADDRESS: GOLDTL 0x0042df70 */
/* ADDRESS: GOLDDETL 0x00427d40 */
/* ADDRESS: GOLDDE 0x0042ea50 */
int tb_IsCallbackPaused(TIMER_CALLBACK cb)
{
	int i;
	TIMER_CALLBACK_SLOT* a;

	/* Native uses a signed address comparison; the cursor stays a pointer. */
	for (i = 0, a = tb_TimerCallbacks; (int) a < (int) (tb_TimerCallbacks + 32); a++, i++) {
		if (a->funktion == cb) {
			return tb_TimerCallbacks[i].pausiert != 0;
		}
	}
	return 0;
}
