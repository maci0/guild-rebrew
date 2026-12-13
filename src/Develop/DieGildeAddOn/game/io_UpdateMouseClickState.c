#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
extern int io_MessageBoxClickPending;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* Watch the cursor and the two button click latches, then publish the new
 * /selection state into the shared UI state block. */
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/client_cursor.h"
#define io_ActiveInputState (*(int (*)[19]) &io_ActiveInputCursorX)
#define io_PolledCursorState (*(int (*)[19]) &io_PolledCursorX)
#define io_MouseY CursorY2
#define io_MessageBoxClickPending (*(int*) 0x6310bc)
#define IO_CLICK_ADDRESS(tl, gold, de) gold
#elif defined(REBREW_GOLDDE)
#define IO_CLICK_ADDRESS(tl, gold, de) de
#else
#define IO_CLICK_ADDRESS(tl, gold, de) tl
#endif
/* ADDRESS: GOLDTL 0x00411b80 */
/* ADDRESS: GOLDDE 0x004107e0 */
/* ADDRESS: GOLD 0x00410ac0 */
void io_UpdateMouseClickState(void)
{
	int zero;
	int tmp;
	int t;
	int pressed;
	int other;
	int armed;
	int state;
	int timedout;

	zero = 0;
	tmp = -1;
	t = tb_TimerTicks;
	if (*(int*) IO_CLICK_ADDRESS(0x6b5c90, 0x6310c0, 0x65efb0)) {
		return;
	}
	pressed = *(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8);
	other = *(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4);
	if (pressed != zero) {
		if (t - pressed > 0xf) {
			goto check_bounds;
		}
		if ((int) *(short*) &io_ActiveInputState < other - 3) {
			goto check_bounds;
		}
		if ((int) *(short*) &io_ActiveInputState > other + 3) {
			goto check_bounds;
		}
		if ((int) *(short*) &io_MouseY > *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + 3) {
			goto check_bounds;
		}
		if ((int) *(short*) &io_MouseY < *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + -3) {
			goto check_bounds;
		}
		armed = *(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc);
		goto after_check;
	check_bounds:
		pressed = zero;
		armed = tmp;
		io_ActiveInputState[5] = 1;
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = pressed;
		*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = armed;
		goto after_check;
	}
	else {
		armed = *(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc);
	}
after_check:
	state = io_ActiveInputState[3];
	if (state && io_MessageBoxClickPending) {
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		io_MessageBoxClickPending = 0;
		io_ActiveInputState[4] = 0;
		io_ActiveInputState[3] = 0;
		*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = tmp;
		io_ActiveInputState[5] = 0;
	}
	else {
		if (io_ActiveInputState[4] && !pressed) {
			other = (int) *(short*) &io_ActiveInputState;
			pressed = (int) *(short*) &io_MouseY;
			*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = t;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = pressed;
		}
		if (armed != tmp && t - armed > 0x28) {
			armed = tmp;
			*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
			*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = armed;
		}
		if (state) {
			if (armed == tmp || 0x28 <= t - armed) {
				timedout = io_ActiveInputState[5];
				*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = zero;
				*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = t;
				if (timedout) {
					io_ActiveInputState[3] = 0;
					*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = tmp;
				}
				io_ActiveInputState[5] = 0;
			}
			else {
				io_ActiveInputState[7] = 1;
				io_ActiveInputState[3] = 0;
				*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = tmp;
				*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = zero;
			}
		}
	}
	state = io_ActiveInputState[9];
	armed = *(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc);
	if (state) {
		if (!armed) {
			other = (int) *(short*) &io_ActiveInputState;
			tmp = (int) *(short*) &io_MouseY;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
			*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = t;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = tmp;
			armed = t;
		}
		if (armed) {
			pressed = io_ActiveInputState[10];
			if (!pressed && state) {
				if (t - armed > 0xf) {
					pressed = 1;
					*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
					io_ActiveInputState[10] = pressed;
				}
				if ((int) *(short*) &io_ActiveInputState < other - 3 ||
					(int) *(short*) &io_ActiveInputState > other + 3 ||
					(int) *(short*) &io_MouseY > *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + 3 ||
					(int) *(short*) &io_MouseY < *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + -3) {
					pressed = 1;
					*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
					io_ActiveInputState[10] = pressed;
				}
			}
		}
		else {
			pressed = io_ActiveInputState[10];
		}
	}
	else {
		pressed = io_ActiveInputState[10];
	}
label_411f9:
	armed = io_ActiveInputState[8];
	if (armed) {
		if (pressed) {
			armed = 0;
			pressed = 0;
			io_ActiveInputState[8] = armed;
			io_ActiveInputState[10] = pressed;
			io_ActiveInputState[4] = 0;
			io_ActiveInputState[5] = 0;
		}
		*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
	}
	tmp = io_ActiveInputState[13];
	state = *(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0);
	if (tmp && !state) {
		other = (int) *(short*) &io_ActiveInputState;
		timedout = (int) *(short*) &io_MouseY;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = t;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = timedout;
		state = t;
	}
	if (state) {
		timedout = io_ActiveInputState[14];
		if (!timedout && tmp) {
			if (t - state > 0xf) {
				timedout = 1;
				*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
				io_ActiveInputState[14] = timedout;
			}
			if ((int) *(short*) &io_ActiveInputState < other - 3 || (int) *(short*) &io_ActiveInputState > other + 3 ||
				(int) *(short*) &io_MouseY > *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + 3 ||
				(int) *(short*) &io_MouseY < *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + -3) {
				timedout = 1;
				*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
				io_ActiveInputState[14] = timedout;
			}
		}
	}
	else {
		timedout = io_ActiveInputState[14];
	}
label_411e58:
	state = io_ActiveInputState[12];
	if (state) {
		state = 0;
		io_ActiveInputState[12] = state;
		if (timedout) {
			timedout = 0;
			io_ActiveInputState[14] = timedout;
		}
		*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
	}
	if ((io_ActiveInputState[3] != io_PolledCursorState[3] || io_ActiveInputState[4] != io_PolledCursorState[4] ||
		 io_ActiveInputState[5] != io_PolledCursorState[5] || io_ActiveInputState[7] != io_PolledCursorState[7] ||
		 armed != io_PolledCursorState[8] || io_ActiveInputState[9] != io_PolledCursorState[9] ||
		 pressed != io_PolledCursorState[10] || state != io_PolledCursorState[12] || tmp != io_PolledCursorState[13] ||
		 timedout != io_PolledCursorState[14] || io_ActiveInputState[17] != io_PolledCursorState[17] ||
		 io_ActiveInputState[16] != io_PolledCursorState[16]) &&
		!*(int*) IO_CLICK_ADDRESS(0x14cf2fc, 0x1467dbc, 0x14741fc)) {
		pressed = (int) IO_CLICK_ADDRESS(0x14cf2fc, 0x1467dbc, 0x14741fc);
		state = 0x1f;
		do {
			pressed -= 0x4c;
			state -= 1;
			if (pressed < IO_CLICK_ADDRESS(0x14ce9c8, 0x1467488, 0x14738c8)) {
				state = 0;
				goto label_411f42;
			}
		} while (!*(int*) pressed);
		if (state < 0x1f) {
		label_411f42:
			state += 1;
			memcpy(
				(void*) (state * 0x4c + IO_CLICK_ADDRESS(0x14ce980, 0x1467440, 0x1473880)),
				(void*) &io_ActiveInputState,
				0x4c
			);
			*(unsigned int*) (state * 0x4c + IO_CLICK_ADDRESS(0x14ce9c8, 0x1467488, 0x14738c8)) = 1;
		}
	}
	memcpy((void*) &io_PolledCursorState, (void*) &io_ActiveInputState, 0x4c);
}
