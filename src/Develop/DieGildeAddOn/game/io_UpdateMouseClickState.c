#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern int io_MessageBoxClickPending;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* Watch the cursor and the two button click latches, then publish the new
 * /selection state into the shared UI state block. */
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/client_cursor.h"
#define io_ActiveInputState (*(int (*)[19]) & io_ActiveInputCursorX)
#define io_PolledCursorState (*(int (*)[19]) & io_PolledCursorX)
#define io_MouseY CursorY2
#define io_MessageBoxClickPending (*(int*) 0x6310bc)
#define IO_CLICK_ADDRESS(tl, gold, de) gold
#elif defined(REBREW_GOLDDETL)
#define IO_CLICK_ADDRESS(tl, gold, de) de
#else
#define IO_CLICK_ADDRESS(tl, gold, de) tl
#endif
/* ADDRESS: GOLDTL 0x00411b80 */
/* ADDRESS: GOLDDETL 0x004107e0 */
/* ADDRESS: GOLD 0x00410ac0 */
void io_UpdateMouseClickState(void)
{
	int t;
	int pressed;
	int armed;
	int other;
	int state;
	int timedout;
	int flag;
	int* probe;

	t = tb_TimerTicks;
	if (*(int*) IO_CLICK_ADDRESS(0x6b5c90, 0x6310c0, 0x65efb0)) {
		return;
	}
	pressed = *(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8);
	armed = -1;
	other = *(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4);
	if (pressed != 0) {
		flag = *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8);
		if (t - pressed > 0xf) {
			goto click_fail;
		}
		if ((int) *(short*) &io_ActiveInputState < other - 3) {
			goto click_fail;
		}
		if ((int) *(short*) &io_ActiveInputState > other + 3) {
			goto click_fail;
		}
		if ((int) *(short*) &io_MouseY > flag + 3) {
			goto click_fail;
		}
		if ((int) *(short*) &io_MouseY < flag + -3) {
		click_fail:
			pressed = 0;
			armed = -1;
			io_ActiveInputState[5] = 1;
			*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = pressed;
			*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = armed;
			goto after_check;
		}
		armed = *(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc);
	}
after_check:
	state = io_ActiveInputState[3];
	if (state && io_MessageBoxClickPending) {
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		io_MessageBoxClickPending = 0;
		io_ActiveInputState[4] = 0;
		goto msg_clear;
	}
	if (io_ActiveInputState[4] && !pressed) {
		other = (int) *(short*) &io_ActiveInputState;
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = t;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = (int) *(short*) &io_MouseY;
	}
	if ((armed != -1) && (t - armed > 0x28)) {
		armed = -1;
		*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = -1;
	}
	if (state) {
		if (armed == -1 || t - armed >= 0x28) {
			timedout = io_ActiveInputState[5];
			*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
			*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = t;
			if (!timedout) {
				goto after_state;
			}
		msg_clear:
			io_ActiveInputState[3] = 0;
			*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = -1;
		after_state:
			io_ActiveInputState[5] = 0;
			goto after_state2;
		}
		else {
			io_ActiveInputState[7] = 1;
			io_ActiveInputState[3] = 0;
			*(int*) IO_CLICK_ADDRESS(0x6b5cac, 0x6310dc, 0x65efcc) = -1;
			*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
		}
	}
after_state2:
	*(int*) IO_CLICK_ADDRESS(0x6b5c98, 0x6310c8, 0x65efb8) = 0;
	armed = *(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc);
	timedout = io_ActiveInputState[9];
	if (timedout && !armed) {
		other = (int) *(short*) &io_ActiveInputState;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
		armed = t;
		*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = armed;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = (int) *(short*) &io_MouseY;
	}
	if (armed) {
		pressed = io_ActiveInputState[10];
		if (!pressed && timedout) {
			if (t - armed > 0xf) {
				pressed = 1;
				*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
				io_ActiveInputState[10] = pressed;
			}
			state = *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8);
			if ((int) *(short*) &io_ActiveInputState < other - 3) {
				goto right_out;
			}
			if ((int) *(short*) &io_ActiveInputState > other + 3) {
				goto right_out;
			}
			if ((int) *(short*) &io_MouseY > state + 3) {
				goto right_out;
			}
			if ((int) *(short*) &io_MouseY < state + -3) {
			right_out:
				pressed = 1;
				*(int*) IO_CLICK_ADDRESS(0x6b5c9c, 0x6310cc, 0x65efbc) = 0;
				io_ActiveInputState[10] = pressed;
			}
		}
	}
	else {
		pressed = io_ActiveInputState[10];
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
	flag = io_ActiveInputState[13];
	if (flag && !state) {
		other = (int) *(short*) &io_ActiveInputState;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca4, 0x6310d4, 0x65efc4) = other;
		state = t;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = state;
		*(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8) = (int) *(short*) &io_MouseY;
	}
	if (state) {
		timedout = io_ActiveInputState[14];
		if (!timedout && flag) {
			if (t - state > 0xf) {
				timedout = 1;
				*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
				io_ActiveInputState[14] = timedout;
			}
			armed = *(int*) IO_CLICK_ADDRESS(0x6b5ca8, 0x6310d8, 0x65efc8);
			if ((int) *(short*) &io_ActiveInputState < other - 3) {
				goto middle_out;
			}
			if ((int) *(short*) &io_ActiveInputState > other + 3) {
				goto middle_out;
			}
			if ((int) *(short*) &io_MouseY > armed + 3) {
				goto middle_out;
			}
			if ((int) *(short*) &io_MouseY < armed + -3) {
			middle_out:
				timedout = 1;
				*(int*) IO_CLICK_ADDRESS(0x6b5ca0, 0x6310d0, 0x65efc0) = 0;
				io_ActiveInputState[14] = timedout;
			}
		}
	}
	else {
		timedout = io_ActiveInputState[14];
	}
consume_pending_click_state:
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
	if (io_ActiveInputState[3] == io_PolledCursorState[3] && io_ActiveInputState[4] == io_PolledCursorState[4] &&
		io_ActiveInputState[5] == io_PolledCursorState[5] && io_ActiveInputState[7] == io_PolledCursorState[7] &&
		armed == io_PolledCursorState[8] && io_ActiveInputState[9] == io_PolledCursorState[9] &&
		pressed == io_PolledCursorState[10] && state == io_PolledCursorState[12] && flag == io_PolledCursorState[13] &&
		timedout == io_PolledCursorState[14] && io_ActiveInputState[17] == io_PolledCursorState[17] &&
		io_ActiveInputState[16] == io_PolledCursorState[16]) {
	}
	else {
		probe = (int*) IO_CLICK_ADDRESS(0x14cf2fc, 0x1467dbc, 0x14741fc);
		armed = 0x1f;
		if (*probe) {
			goto final_copy;
		}
		do {
			probe = &probe[-0x13];
			armed -= 1;
			if ((int) probe < IO_CLICK_ADDRESS(0x14ce9c8, 0x1467488, 0x14738c8)) {
				armed = 0;
				goto found_slot;
			}
		} while (!*probe);
		if (armed >= 0x1f) {
			goto final_copy;
		}
	found_slot:
		armed += 1;
		memcpy(
			(void*) (armed * 0x4c + IO_CLICK_ADDRESS(0x14ce980, 0x1467440, 0x1473880)),
			(void*) &io_ActiveInputState,
			0x4c
		);
		*(unsigned int*) (armed * 0x4c + IO_CLICK_ADDRESS(0x14ce9c8, 0x1467488, 0x14738c8)) = 1;
	}
final_copy:
	memcpy((void*) &io_PolledCursorState, (void*) &io_ActiveInputState, 0x4c);
}
