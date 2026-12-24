#if defined(REBREW_GOLD)
typedef unsigned long DWORD;

typedef struct Pt410F20 {
	long x;
	long y;
} Pt410F20;

typedef struct DI_OBJDATA_410F20 {
	int dwOfs;
	int dwData;
	int dwTimeStamp;
	int dwSequence;
} DI_OBJDATA_410F20;

typedef int(__stdcall* GetDeviceDataFn410F20)(void*, unsigned long, void*, unsigned long*, unsigned long);

typedef struct MouseVtbl410F20 {
	void* dummy[10];
	GetDeviceDataFn410F20 GetDeviceData;
} MouseVtbl410F20;

typedef struct MouseDevice410F20 {
	MouseVtbl410F20* vtbl;
} MouseDevice410F20;

extern MouseDevice410F20* g_1467360;
extern int g_146735c;
extern short g_1467380;
extern short g_1467382;
extern int g_14673a8;
extern int g_14673a8_as_int;
extern short g_14673e0;
extern short g_14673e2;
extern short g_14673e4;
extern short g_14673e6;
extern short g_14673e8;
extern short g_14673ea;
extern int g_14673ec;
extern int g_14673f0;
extern int g_14673f8;
extern int g_14673fc;
extern int g_1467400;
extern int g_1467404;
extern int g_146740c;
extern int g_1467410;
extern int g_1467414;
extern int g_146741c;
extern int g_1467420;
extern int g_1467424;
extern int io_MouseSensitivityLevel;
extern int io_MouseRightBound;
extern int io_MouseBottomBound;
extern int CursorOsBypass;
extern int io_MouseLeftBound;
extern int io_MouseTopBound;
extern int g_6310b8;

__declspec(dllimport) int __stdcall GetCursorPos(Pt410F20*);
__declspec(dllimport) int __stdcall ScreenToClient(void*, Pt410F20*);
__declspec(dllimport) int __stdcall ClientToScreen(void*, Pt410F20*);
__declspec(dllimport) int __stdcall SetCursorPos(int, int);

void io_SwapMouseButtons(void);
void io_UpdateMouseClickState(void);

#define MIN410F20(a, b) ((a) < (b) ? (a) : (b))
#define MAX410F20(a, b) ((a) > (b) ? (a) : (b))
/* ADDRESS: GOLD 0x00410f20 */
/* ADDRESS: GOLDDE 0x00410f20 */
void io_PollMouseInput(void)
{
	DWORD count;
	DI_OBJDATA_410F20 ev;
	int v;

	count = 1;
	g_14673e6 = 0;
	g_14673e8 = 0;
	g_14673ea = 0;
	if (g_1467360 == 0) {
		return;
	}
	while (1) {
		g_14673f8 = 0;
		g_14673ec = 0;
		g_14673fc = 0;
		g_146740c = 0;
		g_1467400 = 0;
		g_146741c = 0;
		g_1467410 = 0;
		g_1467420 = 0;
		g_1467424 = 0;
		if (g_1467360->vtbl->GetDeviceData(g_1467360, sizeof(ev), &ev, &count, 0) < 0 || count == 0) {
			break;
		}
		switch (ev.dwOfs) {
		case 0:
			v = (int) (((float) io_MouseSensitivityLevel / 256.0f) * ev.dwData);
			g_14673e0 += (short) v;
			g_14673e6 = (short) v;
			break;
		case 4:
			v = (int) (((float) io_MouseSensitivityLevel / 256.0f) * ev.dwData);
			g_14673e2 += (short) v;
			g_14673e8 = (short) v;
			break;
		case 8:
			v = (io_MouseSensitivityLevel * ev.dwData) >> 8;
			if (v > 0) {
				g_1467424 = 1;
			}
			else if (v < 0) {
				g_1467420 = 1;
			}
			g_14673e4 += (short) v;
			g_14673ea = (short) v;
			io_UpdateMouseClickState();
			break;
		case 12:
			v = ev.dwData;
			if (v & 0x80) {
				g_14673f0 = 1;
				g_14673ec = 0;
				if (g_14673a8 == 0) {
					g_14673f8 = 1;
				}
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				g_14673ec = 1;
				g_14673f0 = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 13:
			v = ev.dwData;
			if (v & 0x80) {
				g_1467404 = 1;
				g_1467400 = 0;
				g_146740c = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				g_1467400 = 1;
				g_1467404 = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 14:
			v = ev.dwData;
			if (v & 0x80) {
				g_1467414 = 1;
				g_1467410 = 0;
				g_146741c = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				g_1467410 = 1;
				g_1467414 = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		}
	}
	if ((int) g_14673e0 < io_MouseLeftBound) {
		g_14673e0 = (short) io_MouseLeftBound;
	}
	if ((int) g_14673e0 > io_MouseRightBound) {
		g_14673e0 = (short) io_MouseRightBound;
	}
	if ((int) g_14673e2 < io_MouseTopBound) {
		g_14673e2 = (short) io_MouseTopBound;
	}
	if ((int) g_14673e2 > io_MouseBottomBound) {
		g_14673e2 = (short) io_MouseBottomBound;
	}
	if (g_6310b8 & 4) {
		Pt410F20 pt;

		GetCursorPos(&pt);
		ScreenToClient((void*) g_146735c, &pt);
		if (CursorOsBypass == 0) {
			g_14673e0 = (short) (g_14673e0 + pt.x - *(int*) &g_1467380);
			g_14673e2 = (short) (g_14673e2 + (short) pt.y - g_1467382);
			pt.x = (short) *(int*) &g_1467380;
			pt.y = g_1467382;
			ClientToScreen((void*) g_146735c, &pt);
			SetCursorPos(pt.x, pt.y);
			io_UpdateMouseClickState();
			return;
		}
		g_14673e0 = (short) MAX410F20(io_MouseLeftBound, MIN410F20(pt.x, io_MouseRightBound));
		g_14673e2 = (short) MAX410F20(io_MouseTopBound, MIN410F20(pt.y, io_MouseBottomBound));
	}
	io_UpdateMouseClickState();
}
#else
#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

typedef struct {
	int dwOfs;
	int dwData;
	int dwTimeStamp;
	int dwSequence;
	int uAppData;
} DI_OBJDATA_411FE0;

#define MIN411FE0(a, b) ((a) < (b) ? (a) : (b))
#define MAX411FE0(a, b) ((a) > (b) ? (a) : (b))
#if defined(REBREW_GOLDDETL)
#define IO_MOUSE_SCALE ((int) &io_MouseSensitivityLevel)
#else
#define IO_MOUSE_SCALE ((int) &io_MouseSensitivityLevel)
#endif

/* ADDRESS: GOLDTL 0x00411fe0 */
/* ADDRESS: GOLDDETL 0x00410c40 */
void io_PollMouseInput(void)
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
		if (io_MouseDevice->vtbl
					->GetDeviceData(io_MouseDevice, sizeof(DI_OBJDATA_411FE0), (LPDIDEVICEOBJECTDATA) &ev, &count, 0) <
				0 ||
			count == 0) {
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
			}
			else if (v < 0) {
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
	if ((int) *(short*) io_ActiveInputState > io_MouseRightBound) {
		*(short*) io_ActiveInputState = (short) io_MouseRightBound;
	}
	if ((int) io_MouseY < io_MouseTopBound) {
		io_MouseY = (short) io_MouseTopBound;
	}
	if ((int) io_MouseY > io_MouseBottomBound) {
		io_MouseY = (short) io_MouseBottomBound;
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
		*(short*) io_ActiveInputState = (short) MAX411FE0(io_MouseLeftBound, MIN411FE0(pt.x, io_MouseRightBound));
		io_MouseY = (short) MAX411FE0(io_MouseTopBound, MIN411FE0(pt.y, io_MouseBottomBound));
	}
	io_UpdateMouseClickState();
}
#endif
