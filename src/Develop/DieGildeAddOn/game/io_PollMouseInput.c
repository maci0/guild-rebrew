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

typedef int (__stdcall *GetDeviceDataFn410F20)(void *, unsigned long, void *, unsigned long *, unsigned long);

typedef struct MouseVtbl410F20 {
    void *dummy[10];
    GetDeviceDataFn410F20 GetDeviceData;
} MouseVtbl410F20;

typedef struct MouseDevice410F20 {
    MouseVtbl410F20 *vtbl;
} MouseDevice410F20;

typedef int (__stdcall *GetCursorPosFn410F20)(Pt410F20 *);
typedef int (__stdcall *ScreenToClientFn410F20)(void *, Pt410F20 *);
typedef int (__stdcall *ClientToScreenFn410F20)(void *, Pt410F20 *);
typedef int (__stdcall *SetCursorPosFn410F20)(int, int);

extern MouseDevice410F20 *g_1467360;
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
extern int g_5f3234;
extern int g_5f3238;
extern int g_5f323c;
extern int g_5f3240;
extern int g_6310b0;
extern int g_6310b4;
extern int g_6310b8;

extern int (__stdcall *g_5eb1bc)(Pt410F20 *);
extern int (__stdcall *g_5eb1b0)(void *, Pt410F20 *);
extern int (__stdcall *g_5eb1c8)(void *, Pt410F20 *);
extern int (__stdcall *g_5eb1cc)(int, int);

void io_SwapMouseButtons(void);
void io_UpdateMouseClickState(void);

#define MIN410F20(a, b) ((a) < (b) ? (a) : (b))
#define MAX410F20(a, b) ((a) > (b) ? (a) : (b))
/* ADDRESS: GOLD 0x00410f20 */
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
            v = (int)(((float)g_5f3234 / 256.0f) * ev.dwData);
            g_14673e0 += (short)v;
            g_14673e6 = (short)v;
            break;
        case 4:
            v = (int)(((float)g_5f3234 / 256.0f) * ev.dwData);
            g_14673e2 += (short)v;
            g_14673e8 = (short)v;
            break;
        case 8:
            v = (g_5f3234 * ev.dwData) >> 8;
            if (v > 0) {
                g_1467424 = 1;
            } else if (v < 0) {
                g_1467420 = 1;
            }
            g_14673e4 += (short)v;
            g_14673ea = (short)v;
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
    if ((int)g_14673e0 < g_6310b0) {
        g_14673e0 = (short)g_6310b0;
    }
    if ((int)g_14673e0 > g_5f3238) {
        g_14673e0 = (short)g_5f3238;
    }
    if ((int)g_14673e2 < g_6310b4) {
        g_14673e2 = (short)g_6310b4;
    }
    if ((int)g_14673e2 > g_5f323c) {
        g_14673e2 = (short)g_5f323c;
    }
    if (g_6310b8 & 4) {
        Pt410F20 pt;

        g_5eb1bc(&pt);
        g_5eb1b0((void *)g_146735c, &pt);
        if (g_5f3240 == 0) {
            g_14673e0 = (short)(g_14673e0 + pt.x - *(int *)&g_1467380);
            g_14673e2 = (short)(g_14673e2 + (short)pt.y - g_1467382);
            pt.x = (short)*(int *)&g_1467380;
            pt.y = g_1467382;
            g_5eb1c8((void *)g_146735c, &pt);
            g_5eb1cc(pt.x, pt.y);
            io_UpdateMouseClickState();
            return;
        }
        g_14673e0 = (short)MAX410F20(g_6310b0, MIN410F20(pt.x, g_5f3238));
        g_14673e2 = (short)MAX410F20(g_6310b4, MIN410F20(pt.y, g_5f323c));
    }
    io_UpdateMouseClickState();
}
#else
#if defined(REBREW_GOLD)
typedef struct MouseEvent {
	int offset, data, timestamp, sequence;
} MouseEvent;

typedef struct Point {
	long x, y;
} Point;

typedef struct MouseDevice MouseDevice;
typedef struct MouseVtable {
	void* methods[10];
	long(__stdcall* GetDeviceData)(MouseDevice*, unsigned long, MouseEvent*, unsigned long*, unsigned long);
} MouseVtable;

struct MouseDevice {
	MouseVtable* vtbl;
};

extern MouseDevice* g_1467360;
extern void* g_146735c;
extern short g_1467380;
extern short g_1467382;
extern int g_14673a8;
extern short g_14673e0, g_14673e2, g_14673e4;
extern short g_14673e6, g_14673e8, g_14673ea;
extern int g_14673ec, g_14673f0, g_14673f8, g_14673fc;
extern int g_1467400, g_1467404, g_146740c;
extern int g_1467410, g_1467414, g_146741c, g_1467420, g_1467424;
extern int io_GoldMouseSensitivityLevel, io_GoldMouseRightBound, io_GoldMouseBottomBound, io_GoldCursorOsBypass;
extern int io_GoldMouseLeftBound, io_GoldMouseTopBound, io_GoldMouseAcquireFlags;
extern float g_5eb910;

extern __declspec(dllimport) int __stdcall GetCursorPos(Point*);
extern __declspec(dllimport) int __stdcall ScreenToClient(void*, Point*);
extern __declspec(dllimport) int __stdcall ClientToScreen(void*, Point*);
extern __declspec(dllimport) int __stdcall SetCursorPos(int, int);
extern void io_SwapMouseButtons(void);
extern void io_UpdateMouseClickState(void);
#else
#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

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
#elif defined(REBREW_GOLDDETL)
#define IO_MOUSE_SCALE 0x622224
#else
#define IO_MOUSE_SCALE 0x6772b8
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/client_cursor.h"
#define io_ActiveInputState (*(int (*)[19]) & io_ActiveInputCursorX)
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
#endif

/* ADDRESS: GOLDTL 0x00411fe0 */
/* ADDRESS: GOLDDETL 0x00410c40 */
void io_PollMouseInput(void)
{
#if defined(REBREW_GOLD)
	unsigned long count;
	Point pt;
	MouseEvent ev;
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

		switch (ev.offset) {
		case 0:
			v = (int) ((io_GoldMouseSensitivityLevel * g_5eb910) * ev.data);
			g_14673e0 += (short) v;
			g_14673e6 = (short) v;
			break;
		case 4:
			v = (int) ((io_GoldMouseSensitivityLevel * g_5eb910) * ev.data);
			g_14673e2 += (short) v;
			g_14673e8 = (short) v;
			break;
		case 8:
			v = (io_GoldMouseSensitivityLevel * ev.data) >> 8;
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
			v = ev.data;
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
			v = ev.data;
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
			v = ev.data;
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

	if (g_14673e0 < io_GoldMouseLeftBound) {
		g_14673e0 = (short) io_GoldMouseLeftBound;
	}
	if (g_14673e0 > io_GoldMouseRightBound) {
		g_14673e0 = (short) io_GoldMouseRightBound;
	}
	if (g_14673e2 < io_GoldMouseTopBound) {
		g_14673e2 = (short) io_GoldMouseTopBound;
	}
	if (g_14673e2 > io_GoldMouseBottomBound) {
		g_14673e2 = (short) io_GoldMouseBottomBound;
	}

	if (io_GoldMouseAcquireFlags & 4) {
		GetCursorPos(&pt);
		ScreenToClient(g_146735c, &pt);
		if (io_GoldCursorOsBypass == 0) {
			g_14673e0 += (short) (pt.x - g_1467380);
			g_14673e2 += (short) pt.y - g_1467382;
			pt.x = (short) g_1467380;
			pt.y = g_1467382;
			ClientToScreen(g_146735c, &pt);
			SetCursorPos(pt.x, pt.y);
			io_UpdateMouseClickState();
			return;
		}
		v = pt.x < io_GoldMouseRightBound ? pt.x : io_GoldMouseRightBound;
		if (io_GoldMouseLeftBound > v) {
			g_14673e0 = (short) io_GoldMouseLeftBound;
		}
		else {
			g_14673e0 = (short) pt.x;
			if (pt.x >= io_GoldMouseRightBound) {
				g_14673e0 = (short) io_GoldMouseRightBound;
			}
		}
		v = pt.y < io_GoldMouseBottomBound ? pt.y : io_GoldMouseBottomBound;
		if (io_GoldMouseTopBound > v) {
			g_14673e2 = (short) io_GoldMouseTopBound;
			io_UpdateMouseClickState();
			return;
		}
		g_14673e2 = (short) pt.y;
		if (pt.y >= io_GoldMouseBottomBound) {
			g_14673e2 = (short) io_GoldMouseBottomBound;
		}
	}
	io_UpdateMouseClickState();
#else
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
#endif
}
#endif
