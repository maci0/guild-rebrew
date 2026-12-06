#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern volatile int tb_TimerInCallback;

#include "Develop/DieGildeAddOn/game/client_timer.h"

#ifdef REBREW_GOLD
#define VA_42DCD0 0x42e7b0
#else
#define VA_42DCD0 0x42dcd0
#endif


extern volatile int gm_GameTicks;
extern volatile int tb_AnimationTicks;
extern volatile int tb_HalfRateTicks;
extern volatile char tb_SlowMotionEnabled;
extern volatile int tb_SlowMotionSubTicks;
extern unsigned int tb_TimeCaps[2];

typedef void (__stdcall* MM_TIMER_CALLBACK)(unsigned int, unsigned int, unsigned long, unsigned long, unsigned long);

__declspec(dllimport) unsigned int __stdcall timeSetEvent(unsigned int, unsigned int, MM_TIMER_CALLBACK, unsigned long, unsigned int);


/* Multimedia timer tick: runs the periodic callbacks and re-arms the
 * one-shot timer. */
/* ADDRESS: GOLD 0x0042e7b0 */
/* ADDRESS: GOLDTL 0x0042dcd0 */
/* ADDRESS: GOLDDE 0x00427aa0 */
void __stdcall tb_TimerCallback(unsigned int id, unsigned int msg, unsigned long user, unsigned long dw1, unsigned long dw2)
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
			if (tb_TimerCallbacks[i].funktion != 0 && (unsigned int) gm_GameTicks % tb_TimerCallbacks[i].periode == 0
			    && tb_TimerCallbacks[i].pausiert == 0) {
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
		} else {
			gm_GameTicks = (unsigned int) gm_GameTicks + 1;
		}
	}
	if (tb_TimerOneshot != 0) {
		(*(unsigned int*)&tb_TimerId) = timeSetEvent(tb_TimerDelay, (*tb_TimeCaps) + 5, tb_TimerCallback, 0, 0);
	}
	tb_TimerInCallback = 0;
}
unsigned char _dpad_fe7a20[128] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_fe7aa0[122240];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_1005764[4];
unsigned char _dpad_100576c[20];
unsigned char _dpad_1005784[152];
#endif
