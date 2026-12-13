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
	int t;
	int pressed;
	int other;
	int armed;
	int state;
	int timedout;
	int* probe;
	int tmp;
	int zeroflag;

	t = tb_TimerTicks;
	if (*(int*) IO_CLICK_ADDRESS(0x6b5c90, 0x6310c0, 0x65efb0)) {
		return;
	}
	pressed = *(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8);
	armed = -1;
	other = *(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4);
	armed = -1;
	if (pressed != 0) {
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
		}
		else {
			goto load_armed;
		}
	check_bounds:
		pressed = 0;
		armed = -1;
		io_ActiveInputState[5] = 1;
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = armed;
		goto after_check;
	load_armed:
		armed = *(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc);
	}
after_check:
	state = io_ActiveInputState[3];
	if (state && io_MessageBoxClickPending) {
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		io_MessageBoxClickPending = 0;
		io_ActiveInputState[4] = 0;
		goto label_411cbe;
	}
	if (io_ActiveInputState[4] && !pressed) {
		other = (int) *(short*) &io_ActiveInputState;
		tmp = (int) *(short*) &io_MouseY;
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = t;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = tmp;
	}
	if ((t - armed > 0x28) && (armed != -1)) {
		armed = -1;
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = -1;
	}
	if (state) {
		if (armed == -1 || !(t - armed < 0x28)) {
			*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
			*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = t;
			if (io_ActiveInputState[5]) {
			label_411cbe:
				io_ActiveInputState[3] = 0;
				*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = -1;
			label_411cca:
				io_ActiveInputState[5] = 0;
				*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
			}
			else {
				goto label_411cca;
			}
		}
		else {
			io_ActiveInputState[7] = 1;
			io_ActiveInputState[3] = 0;
			*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = -1;
			*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		}
	}
	armed = *(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc);
	pressed = io_ActiveInputState[10];
	if (io_ActiveInputState[9]) {
		armed = *(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc);
		if (!armed) {
			other = (int) *(short*) &io_ActiveInputState;
			tmp = (int) *(short*) &io_MouseY;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
			armed = t;
			*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = armed;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = tmp;
			goto label_411d04;
		}
	label_411d08:
		if (!pressed && io_ActiveInputState[9]) {
			if (t - armed > 0xf) {
				pressed = 1;
				*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
				io_ActiveInputState[10] = 1;
			}
			if ((int) *(short*) &io_ActiveInputState < other - 3 || (int) *(short*) &io_ActiveInputState > other + 3 ||
				(int) *(short*) &io_MouseY > *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + 3 ||
				(int) *(short*) &io_MouseY < *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + -3) {
				*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
				io_ActiveInputState[10] = 1;
				pressed = 1;
			}
		}
	}
	else {
	label_411d04:
		if (armed) {
			goto label_411d08;
		}
	}
	armed = io_ActiveInputState[8];
	if (armed) {
		if (pressed) {
			armed = 0;
			pressed = 0;
			io_ActiveInputState[8] = 0;
			io_ActiveInputState[10] = 0;
			io_ActiveInputState[4] = 0;
			io_ActiveInputState[5] = 0;
		}
		*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
	}
	state = *(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0);
	timedout = io_ActiveInputState[14];
	if (io_ActiveInputState[13]) {
		state = *(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0);
		if (!state) {
			other = (int) *(short*) &io_ActiveInputState;
			tmp = (int) *(short*) &io_MouseY;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
			state = t;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = state;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = tmp;
			goto label_411ddd;
		}
	}
	else {
	label_411ddd:
		if (!state) {
			goto label_411e58;
		}
	}
	if (!timedout && io_ActiveInputState[13]) {
		if (t - state > 0xf) {
			timedout = 1;
			*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
			io_ActiveInputState[14] = 1;
		}
		if ((int) *(short*) &io_ActiveInputState < other - 3 || (int) *(short*) &io_ActiveInputState > other + 3 ||
			(int) *(short*) &io_MouseY > *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + 3 ||
			(int) *(short*) &io_MouseY < *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) + -3) {
			*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
			io_ActiveInputState[14] = 1;
			timedout = 1;
		}
	}
label_411e58:
	state = io_ActiveInputState[12];
	if (state) {
		state = 0;
		io_ActiveInputState[12] = 0;
		if (timedout) {
			timedout = 0;
			io_ActiveInputState[14] = 0;
		}
		*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
	}
	if ((io_ActiveInputState[3] != io_PolledCursorState[3] || io_ActiveInputState[4] != io_PolledCursorState[4] ||
		 io_ActiveInputState[5] != io_PolledCursorState[5] || io_ActiveInputState[7] != io_PolledCursorState[7] ||
		 armed != io_PolledCursorState[8] || io_ActiveInputState[9] != io_PolledCursorState[9] ||
		 pressed != io_PolledCursorState[10] || state != io_PolledCursorState[12] ||
		 io_ActiveInputState[13] != io_PolledCursorState[13] || timedout != io_PolledCursorState[14] ||
		 io_ActiveInputState[17] != io_PolledCursorState[17] || io_ActiveInputState[16] != io_PolledCursorState[16]) &&
		!*(int*) IO_CLICK_ADDRESS(0x14cf2fc, 0x1467dbc, 0x14741fc)) {
		probe = (int*) IO_CLICK_ADDRESS(0x14cf2fc, 0x1467dbc, 0x14741fc);
		armed = 0x1f;
	loop_start:
		probe = &probe[-0x13];
		armed -= 1;
		if ((int) probe < IO_CLICK_ADDRESS(0x14ce9c8, 0x1467488, 0x14738c8)) {
			armed = 0;
			goto label_411f42;
		}
		if (!*probe) {
			goto loop_start;
		}
		if (armed < 0x1f) {
		label_411f42:
			armed += 1;
			memcpy(
				(void*) (armed * 0x4c + IO_CLICK_ADDRESS(0x14ce980, 0x1467440, 0x1473880)),
				(void*) &io_ActiveInputState,
				0x4c
			);
			*(unsigned int*) (armed * 0x4c + IO_CLICK_ADDRESS(0x14ce9c8, 0x1467488, 0x14738c8)) = 1;
		}
	}
	memcpy((void*) &io_PolledCursorState, (void*) &io_ActiveInputState, 0x4c);
}
