#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int io_ActiveInputState[];
extern short io_MouseY;
extern short io_MouseWheelDelta;
extern short io_ActiveCursorY;
extern int io_MiddleButtonHeld;
extern int io_MouseAcquireFlags;

typedef struct {
	int dwOfs;
	int dwData;
	int dwTimeStamp;
	int dwSequence;
#if !defined(REBREW_GOLD)
	int uAppData;
#endif
} DI_OBJDATA_411FE0;

#define MIN411FE0(a, b) ((a) < (b) ? (a) : (b))
#define MAX411FE0(a, b) ((a) > (b) ? (a) : (b))
#if defined(REBREW_GOLD)
#define IO_MOUSE_SCALE 0x5f3234
#elif defined(REBREW_GOLDDE)
#define IO_MOUSE_SCALE 0x622224
#else
#define IO_MOUSE_SCALE 0x6772b8
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/client_cursor.h"
#define io_ActiveInputState (*(int (*)[19]) &io_ActiveInputCursorX)
#define io_MouseY CursorY2
#define io_MouseWheelDelta (*(short*) 0x14673e4)
#define io_MiddleButtonHeld (*(int*) 0x14673a8)
#define io_MouseAcquireFlags (*(int*) 0x6310b8)
#define io_MouseLeftBound (*(int*) 0x6310b0)
#define d2_MouseRightBoundary (*(int*) 0x5f3238)
#define d2_MouseTopBoundary (*(int*) 0x6310b4)
#define d2_MouseBottomBoundary (*(int*) 0x5f323c)
#define io_ActiveCursorX io_CursorXGold
#define io_ActiveCursorY io_CursorYGold
#endif

/* Reads buffered UI event records of the active input object and applies
 * them to the cursor position and the three button latches. Cases 0/4 scale the
 * event value into the cursor delta, case 8 accumulates the wheel step, cases
 * 12/13/14 latch the three buttons. The cursor is clamped to the screen rect
 * and the whole state is published afterwards. */
/* ADDRESS: GOLDTL 0x00411fe0 */
/* ADDRESS: GOLDDE 0x00410c40 */
/* ADDRESS: GOLD 0x00410f20 */
void __cdecl io_PollMouseInput(void)
{
	DWORD count;
	DI_OBJDATA_411FE0 ev;
	int v;

	count = 1;
	((short*) io_ActiveInputState)[3] = 0;
	((short*) io_ActiveInputState)[4] = 0;
	((short*) io_ActiveInputState)[5] = 0;
	if (io_MouseDevice == 0) {
		return;
	}
	while (1) {
		io_ActiveInputState[6] = 0;
		io_ActiveInputState[3] = 0;
		io_ActiveInputState[7] = 0;
		io_ActiveInputState[11] = 0;
		io_ActiveInputState[8] = 0;
		io_ActiveInputState[15] = 0;
		io_ActiveInputState[12] = 0;
		io_ActiveInputState[16] = 0;
		io_ActiveInputState[17] = 0;
		if (io_MouseDevice->vtbl->GetDeviceData(io_MouseDevice, sizeof(DI_OBJDATA_411FE0), (LPDIDEVICEOBJECTDATA) &ev, &count, 0) < 0 || count == 0) {
			break;
		}
		switch (ev.dwOfs) {
		case 0:
			v = ((*(int*) IO_MOUSE_SCALE / 256.0f) * ev.dwData);
			*(short*) io_ActiveInputState += (short) v;
			((short*) io_ActiveInputState)[3] = v;
			break;
		case 4:
			v = ((*(int*) IO_MOUSE_SCALE / 256.0f) * ev.dwData);
			io_MouseY += (short) v;
			((short*) io_ActiveInputState)[4] = v;
			break;
		case 8:
			v = *(int*) IO_MOUSE_SCALE * ev.dwData;
			v >>= 8;
			if (v > 0) {
				io_ActiveInputState[17] = 1;
			} else if (v < 0) {
				io_ActiveInputState[16] = 1;
			}
			io_MouseWheelDelta += (short) v;
			((short*) io_ActiveInputState)[5] = v;
			io_UpdateMouseClickState();
			break;
		case 12:
			v = ev.dwData;
			if (v & 0x80) {
				io_ActiveInputState[4] = 1;
				io_ActiveInputState[3] = 0;
				if (io_MiddleButtonHeld == 0) {
					io_ActiveInputState[6] = 1;
				}
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				io_ActiveInputState[3] = 1;
				io_ActiveInputState[4] = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 13:
			v = ev.dwData;
			if (v & 0x80) {
				io_ActiveInputState[9] = 1;
				io_ActiveInputState[8] = 0;
				io_ActiveInputState[11] = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				io_ActiveInputState[8] = 1;
				io_ActiveInputState[9] = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 14:
			v = ev.dwData;
			if (v & 0x80) {
				io_ActiveInputState[13] = 1;
				io_ActiveInputState[12] = 0;
				io_ActiveInputState[15] = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				io_ActiveInputState[12] = 1;
				io_ActiveInputState[13] = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		}
	}
	if ((int) *(short*) io_ActiveInputState < io_MouseLeftBound) {
		*(short*) io_ActiveInputState = (short) io_MouseLeftBound;
	}
	if ((int) *(short*) io_ActiveInputState > d2_MouseRightBoundary) {
		*(short*) io_ActiveInputState = (short) d2_MouseRightBoundary;
	}
	if ((int) io_MouseY < d2_MouseTopBoundary) {
		io_MouseY = (short) d2_MouseTopBoundary;
	}
	if ((int) io_MouseY > d2_MouseBottomBoundary) {
		io_MouseY = (short) d2_MouseBottomBoundary;
	}
	if (io_MouseAcquireFlags & 4) {
		POINT pt;
		GetCursorPos(&pt);
		ScreenToClient(io_InputHwnd, &pt);
		if (CursorOsBypass == 0) {
			*(short*) io_ActiveInputState = (short) (*(short*) io_ActiveInputState + pt.x - *(int*) &io_ActiveCursorX);
			io_MouseY = (short) (io_MouseY + (short) pt.y - io_ActiveCursorY);
			pt.x = (short) *(int*) &io_ActiveCursorX;
			pt.y = io_ActiveCursorY;
			ClientToScreen(io_InputHwnd, &pt);
			SetCursorPos(pt.x, pt.y);
			io_UpdateMouseClickState();
			return;
		}
		*(short*) io_ActiveInputState = (short) MAX411FE0(io_MouseLeftBound, MIN411FE0(pt.x, d2_MouseRightBoundary));
		io_MouseY = (short) MAX411FE0(d2_MouseTopBoundary, MIN411FE0(pt.y, d2_MouseBottomBoundary));
	}
	io_UpdateMouseClickState();
}
