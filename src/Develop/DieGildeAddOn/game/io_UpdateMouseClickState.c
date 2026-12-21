#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

extern int io_LeftClickDownTick;
extern int io_ClickOriginX;
extern int io_ClickOriginY;
extern int io_LeftDoubleClickTick;
extern int io_RightClickDownTick;
extern int io_MiddleClickDownTick;
extern int io_PolledLeftButtonClicked;
extern int io_PolledLeftButtonHeld;
extern int io_PolledRightButtonHeld;
extern int g_6b7fb8;
typedef struct {
	int v[19];
} IoInputSlot;
extern IoInputSlot g_14ce980[];
extern int g_14ce9c8;
extern int g_14cf2fc;
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/client_cursor.h"
#define io_ActiveInputState (*(int (*)[19]) & io_ActiveInputCursorX)
#define io_PolledCursorState (*(int (*)[19]) & io_PolledCursorX)
#define io_MouseY CursorY2
#define g_6b7fb8 tb_TimerTicks
#define g_14ce980 g_1467440
#define g_14ce9c8 g_1467488
#define g_14cf2fc g_1467dbc
extern IoInputSlot g_1467440[];
extern int g_1467488;
extern int g_1467dbc;
#endif
/* ADDRESS: GOLD 0x00410ac0 */
/* ADDRESS: GOLDTL 0x00411b80 */
/* ADDRESS: GOLDDETL 0x004107e0 */
/* ADDRESS: GOLDDE 0x00410ac0 */
void io_UpdateMouseClickState(void)
{
	int t;

	t = g_6b7fb8;
	if (io_InputSuspended != 0) {
		return;
	}

	if (io_LeftClickDownTick != 0) {
		if (t - io_LeftClickDownTick > 0xf || *(short*) &io_ActiveInputState[0] < io_ClickOriginX - 3 ||
			*(short*) &io_ActiveInputState[0] > io_ClickOriginX + 3 || io_MouseY > io_ClickOriginY + 3 ||
			io_MouseY < io_ClickOriginY - 3) {
			io_ActiveInputState[5] = 1;
			io_LeftClickDownTick = 0;
			io_LeftDoubleClickTick = -1;
		}
	}

	if (io_ActiveInputState[3] != 0 && io_MessageBoxClickPending != 0) {
		io_LeftClickDownTick = 0;
		io_MessageBoxClickPending = 0;
		io_ActiveInputState[4] = 0;
		io_ActiveInputState[3] = 0;
		io_LeftDoubleClickTick = -1;
		io_ActiveInputState[5] = 0;
	}
	else {
		if (io_ActiveInputState[4] != 0 && io_LeftClickDownTick == 0) {
			io_LeftClickDownTick = t;
			io_ClickOriginX = *(short*) &io_ActiveInputState[0];
			io_ClickOriginY = io_MouseY;
		}
		if (io_LeftDoubleClickTick != -1 && t - io_LeftDoubleClickTick > 0x28) {
			io_LeftClickDownTick = 0;
			io_LeftDoubleClickTick = -1;
		}
		if (io_ActiveInputState[3] != 0) {
			if (io_LeftDoubleClickTick == -1 || t - io_LeftDoubleClickTick >= 0x28) {
				io_LeftClickDownTick = 0;
				io_LeftDoubleClickTick = t;
				if (io_ActiveInputState[5] != 0) {
					io_ActiveInputState[3] = 0;
					io_LeftDoubleClickTick = -1;
				}
				io_ActiveInputState[5] = 0;
			}
			else {
				io_ActiveInputState[7] = 1;
				io_ActiveInputState[3] = 0;
				io_LeftDoubleClickTick = -1;
				io_LeftClickDownTick = 0;
			}
		}
	}

	if (io_ActiveInputState[9] != 0 && io_RightClickDownTick == 0) {
		io_ClickOriginX = *(short*) &io_ActiveInputState[0];
		io_RightClickDownTick = t;
		io_ClickOriginY = io_MouseY;
	}
	if (io_RightClickDownTick != 0) {
		if (io_ActiveInputState[10] == 0 && io_ActiveInputState[9] != 0) {
			if (t - io_RightClickDownTick > 0xf) {
				io_RightClickDownTick = 0;
				io_ActiveInputState[10] = 1;
			}
			if (*(short*) &io_ActiveInputState[0] < io_ClickOriginX - 3 ||
				*(short*) &io_ActiveInputState[0] > io_ClickOriginX + 3 || io_MouseY > io_ClickOriginY + 3 ||
				io_MouseY < io_ClickOriginY - 3) {
				io_RightClickDownTick = 0;
				io_ActiveInputState[10] = 1;
			}
		}
	}
	if (io_ActiveInputState[8] != 0) {
		if (io_ActiveInputState[10] != 0) {
			io_ActiveInputState[8] = 0;
			io_ActiveInputState[10] = 0;
			io_ActiveInputState[4] = 0;
			io_ActiveInputState[5] = 0;
		}
		io_RightClickDownTick = 0;
	}

	if (io_ActiveInputState[13] != 0 && io_MiddleClickDownTick == 0) {
		io_ClickOriginX = *(short*) &io_ActiveInputState[0];
		io_MiddleClickDownTick = t;
		io_ClickOriginY = io_MouseY;
	}
	if (io_MiddleClickDownTick != 0) {
		if (io_ActiveInputState[14] == 0 && io_ActiveInputState[13] != 0) {
			if (t - io_MiddleClickDownTick > 0xf) {
				io_ActiveInputState[14] = 1;
				io_MiddleClickDownTick = 0;
			}
			if (*(short*) &io_ActiveInputState[0] < io_ClickOriginX - 3 ||
				*(short*) &io_ActiveInputState[0] > io_ClickOriginX + 3 || io_MouseY > io_ClickOriginY + 3 ||
				io_MouseY < io_ClickOriginY - 3) {
				io_MiddleClickDownTick = 0;
				io_ActiveInputState[14] = 1;
			}
		}
	}

	if (io_ActiveInputState[12] != 0) {
		io_ActiveInputState[12] = 0;
		if (io_ActiveInputState[14] != 0) {
			io_ActiveInputState[14] = 0;
		}
		io_MiddleClickDownTick = 0;
	}

	if (io_ActiveInputState[3] != io_PolledLeftButtonClicked || io_ActiveInputState[4] != io_PolledLeftButtonHeld ||
		io_ActiveInputState[5] != io_PolledCursorState[5] || io_ActiveInputState[7] != io_PolledCursorState[7] ||
		io_ActiveInputState[8] != io_PolledRightButtonReleased || io_ActiveInputState[9] != io_PolledRightButtonHeld ||
		io_ActiveInputState[10] != io_PolledCursorState[10] || io_ActiveInputState[12] != io_PolledCursorState[12] ||
		io_ActiveInputState[13] != io_PolledCursorState[13] || io_ActiveInputState[14] != io_PolledCursorState[14] ||
		io_ActiveInputState[17] != io_PolledCursorState[17] || io_ActiveInputState[16] != io_PolledCursorState[16]) {
		int i;
		int* p;

		i = 0x1f;
		if (g_14cf2fc == 0) {
			p = &g_14cf2fc;
			do {
				p = (int*) ((char*) p - 0x4c);
				i--;
				if ((int) p < (int) &g_14ce9c8) {
					i = 0;
					goto store_slot;
				}
			} while (*p == 0);
			if (i < 0x1f) {
			store_slot:
				i++;
				memcpy((void*) &g_14ce980[i], (void*) io_ActiveInputState, 0x4c);
				g_14ce980[i].v[18] = 1;
			}
		}
	}

	memcpy((void*) io_PolledCursorState, (void*) io_ActiveInputState, 0x4c);
}
