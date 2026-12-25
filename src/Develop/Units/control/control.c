/* clang-format off */

#if !defined(REBREW_GOLDDETL)
#define ClientToScreen ClientToScreen_in_header
#endif

#if defined(REBREW_GOLD)
#define GetCursorPos GetCursorPos_in_header
#define ScreenToClient ScreenToClient_in_header
#endif
#define SetCursorPos SetCursorPos_in_header
#include <windows.h>
#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/client_cursor.h"
#endif

#if !defined(REBREW_GOLDDETL)
#undef ClientToScreen
#endif

#if defined(REBREW_GOLD)
#undef GetCursorPos
#undef ScreenToClient
#endif
#undef SetCursorPos
/* clang-format on */

#if !defined(REBREW_GOLD)
#define INPUT_STATE_C_ADDR ((int) io_ActiveInputState + 0x20)
#endif

#if defined(REBREW_GOLD)
#define INPUT_STATE_C_ADDR ((int) &io_ActiveInputCursorX + 0x20)
#define io_DirectInputInstance g_1467364
#define g_6b7fb8 tb_TimerTicks
#define g_14ce980 g_1467440
#define g_14ce9c8 g_1467488
#define g_14cf2fc g_1467dbc
#define MIN410F20(a, b) ((a) < (b) ? (a) : (b))
#define MAX410F20(a, b) ((a) > (b) ? (a) : (b))
#endif

#if !defined(REBREW_GOLD)
#define MIN411FE0(a, b) ((a) < (b) ? (a) : (b))
#define MAX411FE0(a, b) ((a) > (b) ? (a) : (b))
#define IO_MOUSE_SCALE ((int) &io_MouseSensitivityLevel)
#endif
#define IO_KEY_DOWN_ADDRESS ((int) io_KeyDownTable)
#define IO_KEY_UP_ADDRESS ((int) io_KeyUpTable)

typedef int(__stdcall* INPUT_ACQUIRE_FN)(int*);

/* SIZE 0x14 */
typedef struct {
	DWORD dwSize;
	DWORD dwHeaderSize;
	DWORD dwObj;
	DWORD dwHow;
	DWORD dwData;
} PropDword;

typedef struct {
	int v[19];
} IoInputSlot;

/* SIZE 0x4c */
typedef struct {
	int f00;
	int f04;
	int f08;
	int f0c;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int f28;
	int f2c;
	int rest[7];
} T411f90;

#if defined(REBREW_GOLD)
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

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	int dwOfs;
	int dwData;
	int dwTimeStamp;
	int dwSequence;
	int uAppData;
} DI_OBJDATA_411FE0;

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct POINT_io_PollDirectInputMouse {
	long x;
	long y;
} POINT_io_PollDirectInputMouse;

typedef struct DIMOUSESTATE_io_PollDirectInputMouse {
	long lX;
	long lY;
	long lZ;
	unsigned char rgbButtons[4];
} DIMOUSESTATE_io_PollDirectInputMouse;

typedef struct INPUT_DEVICE_VTABLE_io_PollDirectInputMouse {
	char pad[0x24];
	int(__stdcall* GetDeviceState)(void* self, int size, void* data);
} INPUT_DEVICE_VTABLE_io_PollDirectInputMouse;

typedef struct INPUT_DEVICE_io_PollDirectInputMouse {
	INPUT_DEVICE_VTABLE_io_PollDirectInputMouse* vtbl;
} INPUT_DEVICE_io_PollDirectInputMouse;

#endif
typedef struct DevData DevData;

#if defined(REBREW_GOLD)
/* DirectInput 7 DIDEVICEOBJECTDATA, 0x10 bytes. */
/* SIZE 0x10 */
struct DevData {
	unsigned int ofs;
	unsigned int data;
	unsigned int time;
	unsigned int seq;
};

#endif

#if !defined(REBREW_GOLD)
/* DIDEVICEOBJECTDATA, 0x14 bytes. */
/* SIZE 0x14 */
struct DevData {
	unsigned int ofs;
	unsigned int data;
	unsigned int time;
	unsigned int seq;
	unsigned int app;
};

#endif
/* Mouse and network input of one frame. */
typedef struct {
	short cursor[3];
	short sync_position[3];
	int left_clicked;
	int left_held;
	int left_double_clicked;
	int left_pressed;
	int left_drag_lock;
	int right_released;
	int right_held;
	int middle_held;
	int right_pressed;
	int sync_state[4];
	int wheel_up;
	int wheel_down;
	int pending;
} IO_INPUT_STATE;

struct IO_CURSOR_STATE {
	int v[0x13];
};

extern int io_ActiveInputState[];
extern short io_ActiveInputCursorX;

#if defined(REBREW_GOLD)
extern HINSTANCE g_1467364;
#endif

#if !defined(REBREW_GOLD)
extern HINSTANCE io_DirectInputInstance;
#endif
extern char IID_IDirectInput8A[];
HRESULT __stdcall DirectInput8Create(HINSTANCE hinst, DWORD version, const void* iid, void** out, void* outer);

#if defined(REBREW_GOLD)
extern int io_GoldMouseAcquireFlags;
extern short g_14673e4;
extern char g_5f33f8[];
extern char g_5f33d8[];
extern char g_5f33b8[];
extern char g_5f3398[];
extern char g_5f3380[];
extern char g_5f335c[];
extern char g_5f3330[];
extern char g_5f32fc[];
extern char g_5f32d0[];
extern char g_5f32b0[];
extern char g_5f3294[];
extern char g_5f3274[];
extern char g_5f3254[];
#endif
extern int io_LeftClickDownTick;
extern int io_ClickOriginX;
extern int io_ClickOriginY;
extern int io_LeftDoubleClickTick;
extern int io_RightClickDownTick;
extern int io_MiddleClickDownTick;

#if !defined(REBREW_GOLD)
extern int g_6b7fb8;
#endif

#if defined(REBREW_GOLD)
extern IoInputSlot g_1467440[];
#endif

#if !defined(REBREW_GOLD)
extern IoInputSlot g_14ce980[];
#endif

#if defined(REBREW_GOLD)
extern int g_1467488;
#endif

#if !defined(REBREW_GOLD)
extern int g_14ce9c8;
#endif

#if defined(REBREW_GOLD)
extern int g_1467dbc;
#endif

#if !defined(REBREW_GOLD)
extern int g_14cf2fc;
#endif

#if defined(REBREW_GOLD)
extern MouseDevice410F20* g_1467360;
extern int g_146735c;
extern short g_1467380;
extern short g_1467382;
extern int g_14673a8;
extern int g_14673a8_as_int;
extern short g_14673e0;
extern short g_14673e2;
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
extern int g_6310b8;
__declspec(dllimport) int __stdcall GetCursorPos(Pt410F20*);
__declspec(dllimport) int __stdcall ScreenToClient(void*, Pt410F20*);
__declspec(dllimport) int __stdcall ClientToScreen(void*, Pt410F20*);
__declspec(dllimport) int __stdcall SetCursorPos(int, int);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern INPUT_DEVICE_io_PollDirectInputMouse* g_14ce8a0;
extern void* g_14ce89c;
extern int g_14ce8d0;
extern int g_14ce8d8;
extern int g_14ce920;
extern short g_14ce922;
extern short g_14ce8c0;
extern short g_14ce8c2;
extern short g_14cf900;
extern short g_14cf902;
__declspec(dllimport) BOOL __stdcall ClientToScreen(void*, POINT_io_PollDirectInputMouse*);
__declspec(dllimport) BOOL __stdcall SetCursorPos(int, int);
#endif
extern int io_RepeatKeyScancode;
extern char io_LastKeyScancode;
extern unsigned char io_KeyDownTable[256];
extern unsigned char io_KeyUpTable[256];

#if defined(REBREW_GOLDDETL)
__declspec(dllimport) void __stdcall SetCursorPos(int, int);
#endif
extern IO_INPUT_STATE io_QueuedInputStates[32];

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int g_6b5c64;
extern int g_6b5c6c;
extern int g_6b5c70;
extern int g_6b5c74;
extern int g_6b5c80;
extern int g_6b5c84;
#endif
extern int io_PolledLeftButtonPressed;
extern int io_PolledRightButtonPressed;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern short g_14cf900;
extern short g_14ce8c0;
#endif
int io_MouseSensitivityLevel = 512;
int io_MouseRightBound = 790;
int io_MouseBottomBound = 599;
int CursorOsBypass = 1;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int g_6b5c64 = 0;
#endif
int io_RepeatKeyTick = 0;

#if defined(REBREW_GOLD)
int io_MouseLeftBound = 0;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int g_6b5c6c = 0;
int g_6b5c70 = 0;
int g_6b5c74 = 0;
#endif

#if !defined(REBREW_GOLD)
int g_6b5c80 = 0;
#endif
int io_MouseTopBound = 0;

#if defined(REBREW_GOLD)
int g_6310b8 = 0;
#endif

#if !defined(REBREW_GOLD)
int io_MouseAcquireFlags = 0;
#endif
int io_MessageBoxClickPending = 0;
int io_InputSuspended = 0;
int io_SwapMouseButtonsFlag = 0;
int io_LeftClickDownTick = 0;
int io_RightClickDownTick = 0;
int io_MiddleClickDownTick = 0;
int io_ClickOriginX = 0;
int io_ClickOriginY = 0;
int io_LeftDoubleClickTick = 0;
int io_RepeatKeyScancode = 0;

#if defined(REBREW_GOLDDETL)
HWND io_InputHwnd;
INPUT_DEVICE* io_MouseDevice;
#endif

#if defined(REBREW_GOLD)
int g_146735c;
MouseDevice410F20* g_1467360;
HINSTANCE g_1467364;
short g_1467380;
short g_1467382;
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
char io_NetSyncStateShort0[2];
char io_NetSyncStateShort2[2];
char io_NetSyncStateShort4[2];
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void* g_14ce89c;
INPUT_DEVICE_io_PollDirectInputMouse* g_14ce8a0;
#endif

#if !defined(REBREW_GOLD)
HINSTANCE io_DirectInputInstance;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
short g_14ce8c0;
#endif

#if defined(REBREW_GOLDDETL)
int g_14ce8c0[19];
#endif

#if !defined(REBREW_GOLD)
short g_14ce8c2;
#endif
int io_LeftButtonClicked;

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int io_LeftButtonHeld;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int g_14ce8d0;
#endif
int io_LeftButtonDoubleClicked;

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int io_LeftButtonPressed;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int g_14ce8d8;
#endif
int io_LeftButtonDragLock;
int dword_14ce8e0;
int io_RightButtonHeld;

#if defined(REBREW_GOLD)
int g_14673a8;
#endif

#if !defined(REBREW_GOLD)
int g_14ce8e8;
#endif
int io_RightButtonPressed;

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
char io_NetSyncMouseState0[4];
char io_NetSyncMouseState1[4];
char io_NetSyncMouseState2[4];
char io_NetSyncMouseState3[4];
#endif
int io_MouseWheelUp;
int io_MouseWheelDown;
INPUT_DEVICE* io_KeyboardDevice;

#if defined(REBREW_GOLDDETL)
int io_ActiveInputState[19];
short io_MouseY;
#endif

#if defined(REBREW_GOLD)
short g_14673e0;
short CursorY2;
short g_14673e4;
short g_14673e6;
short g_14673e8;
short g_14673ea;
int g_14673ec;
int g_14673f0;
int g_14673f8;
int g_14673fc;
int g_1467400;
int g_1467404;
int g_146740c;
int g_1467410;
int g_1467414;
int g_146741c;
int g_1467420;
int g_1467424;
int g_1467488;
int g_1467dbc;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int g_14ce920;
short g_14ce922;
#endif

#if !defined(REBREW_GOLD)
short io_MouseWheelDelta;
int g_14ce9c8;
int g_14cf2fc;
#endif
unsigned short io_KeyTranslateTable[256];
unsigned char io_KeyDownTable[256];

#if !defined(REBREW_GOLD)
char io_RightShiftKeyDown;
#endif
char main_DemoRecordTriggerFlag;
char io_UpKeyDown;
char io_LeftKeyDown;
char io_RightKeyDown;
char io_DownKeyDown;

#if defined(REBREW_GOLD)
int g_14683c0[19];
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
short g_14cf900;
#endif

#if defined(REBREW_GOLDDETL)
int g_14cf900[19];
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
short g_14cf902;
#endif
int io_PolledLeftButtonClicked;
int io_PolledLeftButtonHeld;
int io_PolledLeftButtonPressed;
int io_PolledRightButtonReleased;
int io_PolledRightButtonHeld;
int io_PolledRightButtonPressed;
HANDLE io_MouseEventHandle;
char io_LastKeyScancode;
INPUT_SYSTEM* io_DirectInput;
unsigned char io_KeyUpTable[256];

/* ADDRESS: GOLDDETL 0x004101f0 */
/* ADDRESS: GOLDDE 0x004104e0 */
int io_BuildKeyTranslateTable(void)
{
	int i;
	int k;

	for (i = 0; i < 0x100; i++) {
		k = VkKeyScanA((CHAR) i);
		if (k != -1) {
			if ((k & 0xff00) == 0x600) {
				k = (k & 0xff) | 0x400;
			}
			io_KeyTranslateTable[i] = (((MapVirtualKeyA(k & 0xff, 0) ^ k) & 0xff) ^ k);
		}
		else {
			io_KeyTranslateTable[i] = 0xffff;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00410270 */
/* ADDRESS: GOLDDE 0x00410560 */
char io_TranslateKeyCode(int shift, int ctrl, int alt, char key)
{
	int k;
	int i;

	k = key;
	if (k == 'R') {
		return '0';
	}
	if (k == 'O') {
		return '1';
	}
	if (k == 'P') {
		return '2';
	}
	if (k == 'Q') {
		return '3';
	}
	if (k == 'K') {
		return '4';
	}
	if (k == 'L') {
		return '5';
	}
	if (k == 'M') {
		return '6';
	}
	if (k == 'G') {
		return '7';
	}
	if (k == 'H') {
		return '8';
	}
	if (k == 'I') {
		return '9';
	}
	if (k == 'J') {
		return '-';
	}
	if (k == 'N') {
		return '+';
	}
	if (shift != 0) {
		k |= 0x100;
	}
	if (ctrl != 0) {
		k |= 0x200;
	}
	if (alt != 0) {
		k |= 0x400;
	}
	for (i = 0; i < 0x100; i++) {
		if (io_KeyTranslateTable[i] == k) {
			return i;
		}
	}
	return 0;
}

/* 0x005f3234 */
/* ADDRESS: GOLDDETL 0x00410320 */
/* ADDRESS: GOLDDE 0x00410610 */
void io_SetMouseSensitivity(int value)
{
	io_MouseSensitivityLevel = value + 0x100;
}

/* ADDRESS: GOLDDETL 0x00410330 */
/* ADDRESS: GOLDDE 0x00410620 */
void io_ClearInputState(void)
{
	((int*) &io_ActiveCursorX)[6] = 0;
	io_PolledCursorState[6] = 0;
	io_ActiveInputState[6] = 0;
	((int*) &io_ActiveCursorX)[4] = 0;
	io_PolledCursorState[4] = 0;
	io_ActiveInputState[4] = 0;
	((int*) &io_ActiveCursorX)[5] = 0;
	io_PolledCursorState[5] = 0;
	io_ActiveInputState[5] = 0;
	((int*) &io_ActiveCursorX)[11] = 0;
	io_PolledCursorState[11] = 0;
	io_ActiveInputState[11] = 0;
	((int*) &io_ActiveCursorX)[8] = 0;
	io_PolledCursorState[8] = 0;
	io_ActiveInputState[8] = 0;
	((int*) &io_ActiveCursorX)[9] = 0;
	io_PolledCursorState[9] = 0;
	io_ActiveInputState[9] = 0;
	((int*) &io_ActiveCursorX)[10] = 0;
	io_PolledCursorState[10] = 0;
	io_ActiveInputState[10] = 0;
}

/* ADDRESS: GOLD 0x00410690 */
/* ADDRESS: GOLDTL 0x00411740 */
/* ADDRESS: GOLDDETL 0x004103a0 */
/* ADDRESS: GOLDDE 0x00410690 */
void io_ClearMouseAndKeyState(void)
{
	*(int*) ((char*) &io_RightButtonReleased + 12) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 12) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 12) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 0) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 0) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 0) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 4) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 4) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 4) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 8) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 8) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 8) = 0;
}

/* ADDRESS: GOLDDETL 0x004103e0 */
/* ADDRESS: GOLDDE 0x004106d0 */
void io_FormatInputError(int unused, int hr, char* fmt, ...)
{
	char buf[0x400];
	char* s;
	va_list va;

	va_start(va, fmt);
	s = buf;
	s += wsprintfA(s, fmt, va);
	wsprintfA(s, "\n\nError = %08x", hr);
}

/* ADDRESS: GOLDDETL 0x00410420 */
/* ADDRESS: GOLDDE 0x00410710 */
int io_AcquireKeyboard(int acquire)
{
	int* obj;

#ifdef REBREW_GOLD
	obj = *(int**) &io_MouseDevice;
#elif defined(REBREW_GOLDDETL)
	obj = *(int**) &io_MouseDevice;
#else
	obj = *(int**) &io_MouseDevice;
#endif
	if (obj == 0) {
		return 0;
	}
	if (acquire != 0) {
		if (((INPUT_ACQUIRE_FN) ((int*) *obj)[7])(obj) < 0) {
			return 0;
		}
	}
	else {
		((INPUT_ACQUIRE_FN) ((int*) *obj)[8])(obj);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00410450 */
/* ADDRESS: GOLDDE 0x00410740 */
int io_AcquireMouse(int enable)
{
	INPUT_DEVICE* obj;

#ifdef REBREW_GOLD
	obj = io_KeyboardDevice;
#elif defined(REBREW_GOLDDETL)
	obj = io_KeyboardDevice;
#else
	obj = io_KeyboardDevice;
#endif
	if (obj == 0) {
		return 0;
	}
	if (enable != 0) {
		if (obj->vtbl->Acquire(obj) < 0) {
			return 0;
		}
	}
	else {
		obj->vtbl->Unacquire(obj);
	}
	return 1;
}

#if defined(REBREW_GOLD)
#define io_MouseAcquireFlags io_GoldMouseAcquireFlags
#endif
#if defined(REBREW_GOLD)
#define io_MouseWheelDelta g_14673e4
#endif
#if defined(REBREW_GOLD)
#define io_ActiveInputState (&io_ActiveInputCursorX)
#endif
#if defined(REBREW_GOLD)
#define io_MouseY CursorY2
#endif
/* ADDRESS: GOLDDETL 0x00410480 */
/* ADDRESS: GOLD 0x00410770 */
/* ADDRESS: GOLDDE 0x00410770 */
int io_InitDirectInputMouse(HWND hwnd, HINSTANCE hinst, int flags)
{
	HRESULT hr;
	PropDword dipdw;

	io_DirectInputInstance = hinst;
	io_MouseAcquireFlags = flags;
	io_InputHwnd = hwnd;
#if defined(REBREW_GOLD)
	hr = DirectInputCreateA(hinst, 0x700, (LPDIRECTINPUTA*) &io_DirectInput, 0);
#else
	hr = DirectInput8Create(hinst, 0x800, IID_IDirectInput8A, (void**) &io_DirectInput, 0);
#endif
	if (hr < 0) {
		if (hr == 0x80070481) {
			io_FormatInputError(0, hr, "DirectInputCreate-BetadiVersion");
			return 0;
		}
		if (hr == 0x80070057) {
			io_FormatInputError(0, hr, "DirectInputCreate-Invalidparam");
			return 0;
		}
		if (hr == 0x8007047e) {
			io_FormatInputError(0, hr, "DirectInputCreate-OldVersion");
			return 0;
		}
		if (hr == 0x8007000e) {
			io_FormatInputError(0, hr, "DirectInputCreate-OutOfMemory");
		}
		return 0;
	}
	hr = io_DirectInput->vtbl->CreateDevice(io_DirectInput, &GUID_SysMouse, &io_MouseDevice, 0);
	if (hr < 0) {
		io_FormatInputError(0, hr, "CreateDevice(SysMouse)");
		return 0;
	}
	hr = io_MouseDevice->vtbl->SetDataFormat(io_MouseDevice, &c_dfDIMouse);
	if (hr < 0) {
		io_FormatInputError(0, hr, "SetDataFormat(SysMouse, dfDIMouse)");
		return 0;
	}
	if (flags & 2) {
		hr = io_MouseDevice->vtbl->SetCooperativeLevel(io_MouseDevice, hwnd, 0xa);
	}
	else {
		hr = io_MouseDevice->vtbl->SetCooperativeLevel(io_MouseDevice, hwnd, 5);
	}
	if (hr != 0) {
		if (hr == 0x80070057) {
			io_FormatInputError(0, hr, "SetCooperativeLevel(SysMouse):InvalidParam");
		}
		else if (hr == 0x80070015) {
			io_FormatInputError(0, hr, "SetCooperativeLevel(SysMouse):DIERR_NOTINITIALIZED ");
		}
		else {
			io_FormatInputError(0, hr, "SetCooperativeLevel(SysMouse):Unknown-error");
		}
	}
	hr = io_MouseDevice->vtbl->SetEventNotification(io_MouseDevice, 0);
	if (hr != 0) {
		io_FormatInputError(0, hr, "SetEventNotification(SysMouse)");
		return 0;
	}
	dipdw.dwSize = sizeof(PropDword);
	dipdw.dwHeaderSize = 0x10;
	dipdw.dwObj = 0;
	dipdw.dwHow = 0;
	dipdw.dwData = 0x80;
	hr = io_MouseDevice->vtbl->SetProperty(io_MouseDevice, (const void*) 1, &dipdw);
	if (hr < 0) {
		io_FormatInputError(0, hr, "Set buffer size(SysMouse)");
		return 0;
	}
	io_AcquireKeyboard(1);
	*(short*) io_ActiveInputState = 200;
	io_MouseY = 200;
	io_MouseWheelDelta = 0;
	hr = io_DirectInput->vtbl->CreateDevice(io_DirectInput, &GUID_SysKeyboard, &io_KeyboardDevice, 0);
	if (hr < 0) {
		io_FormatInputError(0, hr, "CreateDevice(GUID_SysKeyboard)");
		return 0;
	}
	hr = io_KeyboardDevice->vtbl->SetDataFormat(io_KeyboardDevice, &c_dfDIKeyboard);
	if (hr < 0) {
		io_FormatInputError(0, hr, "SetDataFormat(&c_dfDIKeyboard)");
		return 0;
	}
	if (flags & 1) {
		hr = io_KeyboardDevice->vtbl->SetCooperativeLevel(io_KeyboardDevice, hwnd, 0x15);
	}
	else {
		hr = io_KeyboardDevice->vtbl->SetCooperativeLevel(io_KeyboardDevice, hwnd, 0xa);
	}
	if (hr != 0) {
		return 0;
	}
	dipdw.dwSize = sizeof(PropDword);
	dipdw.dwHeaderSize = 0x10;
	dipdw.dwObj = 0;
	dipdw.dwHow = 0;
	dipdw.dwData = 0x80;
	if (io_KeyboardDevice->vtbl->SetProperty(io_KeyboardDevice, (const void*) 1, &dipdw) < 0) {
		return 0;
	}
	io_AcquireMouse(1);
	io_BuildKeyTranslateTable();
	return 1;
}
#if defined(REBREW_GOLD)
#undef io_MouseY
#endif
#if defined(REBREW_GOLD)
#undef io_ActiveInputState
#endif
#if defined(REBREW_GOLD)
#undef io_MouseWheelDelta
#endif
#if defined(REBREW_GOLD)
#undef io_MouseAcquireFlags
#endif

/* ADDRESS: GOLDDETL 0x00410770 */
/* ADDRESS: GOLDDE 0x00410a50 */
void io_ShutdownInput(void)
{
	io_InputHwnd = 0;
	io_AcquireMouse(0);
	io_AcquireKeyboard(0);
	if (io_KeyboardDevice != 0) {
		io_KeyboardDevice->vtbl->Release(io_KeyboardDevice);
		io_MouseDevice = 0;
	}
	else if (io_MouseDevice != 0) {
		io_MouseDevice->vtbl->Release(io_MouseDevice);
		io_MouseDevice = 0;
	}
	if (io_DirectInput != 0) {
		io_DirectInput->vtbl->Release(io_DirectInput);
		io_DirectInput = 0;
	}
	if (io_MouseEventHandle != 0) {
		CloseHandle(io_MouseEventHandle);
		io_MouseEventHandle = 0;
	}
}

#if defined(REBREW_GOLD)
#define io_ActiveInputState (*(int (*)[19]) & io_ActiveInputCursorX)
#endif
#if defined(REBREW_GOLD)
#define io_PolledCursorState (*(int (*)[19]) & io_PolledCursorX)
#endif
#if defined(REBREW_GOLD)
#define io_MouseY CursorY2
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
#if defined(REBREW_GOLD)
#undef io_MouseY
#endif
#if defined(REBREW_GOLD)
#undef io_PolledCursorState
#endif
#if defined(REBREW_GOLD)
#undef io_ActiveInputState
#endif

/* ADDRESS: GOLDDETL 0x00410bf0 */
/* ADDRESS: GOLDDE 0x00410ed0 */
void io_SwapMouseButtons(void)
{
	T411f90 t;

	if (io_SwapMouseButtonsFlag != 0) {
		t = (*(T411f90*) io_ActiveInputState);
		(*(T411f90*) io_ActiveInputState).f0c = (*(T411f90*) io_ActiveInputState).f20;
		(*(T411f90*) io_ActiveInputState).f18 = (*(T411f90*) io_ActiveInputState).f2c;
		(*(T411f90*) io_ActiveInputState).f2c = t.f18;
		(*(T411f90*) io_ActiveInputState).f20 = t.f0c;
	}
}

#if defined(REBREW_GOLD)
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

#endif

#if !defined(REBREW_GOLD)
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004123a0 */
void io_PollDirectInputMouse(void)
{
	DIMOUSESTATE_io_PollDirectInputMouse state;
	POINT_io_PollDirectInputMouse pt;
	INPUT_DEVICE_io_PollDirectInputMouse* dev;
	int err;
	short dx;
	short dy;

	dev = g_14ce8a0;
	err = dev->vtbl->GetDeviceState(dev, sizeof(state), &state);
	if (err != 0) {
		if (err == 0x8007001e) {
			io_FormatInputError(0, err, "Access to Input Device Lost");
		}
		else if (err == 0x80070057) {
			io_FormatInputError(0, err, "Invalid Param");
		}
		else if (err == 0x8007000c) {
			io_FormatInputError(0, err, "Device not aquired");
		}
		else if (err == 0x80070015) {
			io_FormatInputError(0, err, "Device not initialized");
		}
		else if (err == 0x8000000a) {
			io_FormatInputError(0, err, "Data not available");
		}
	}
	if (state.rgbButtons[0] & 0x80) {
		g_14ce8d0 = 1;
	}
	if ((state.rgbButtons[0] & 0x80) == 0) {
		g_14ce8d8 = 0;
		g_14ce8d0 = 0;
	}
	dx = (short) (g_14ce920 + state.lX);
	dy = (short) (g_14ce922 + state.lY);
	CursorOsBypass = 1;
	g_14ce8c0 = dx;
	g_14cf900 = dx;
	g_14ce8c2 = dy;
	g_14cf902 = dy;
	*(short*) &g_14ce920 = dx;
	g_14ce922 = dy;
	pt.x = dx;
	pt.y = dy;
	ClientToScreen(g_14ce89c, &pt);
	SetCursorPos(pt.x, pt.y);
}

#endif
/* Drain the keyboard device. The loop is a do/while on the HRESULT so
 * the failure path is a jl to the tail and GetDeviceData is emitted
 * once. */
/* ADDRESS: GOLD 0x004112e0 */
/* ADDRESS: GOLDTL 0x004124b0 */
/* ADDRESS: GOLDDETL 0x00411000 */
/* ADDRESS: GOLDDE 0x004112e0 */
void io_PollKeyboardInput(void)
{
	DevData ev;
	unsigned int n;
	int one;
	INPUT_DEVICE* dev;
	int hr;
	unsigned int ofs;
	unsigned char key;
	int stamp;

	io_LastKeyScancode = 0;
	one = 1;
	do {
		dev = io_KeyboardDevice;
		n = one;
		hr = dev->vtbl->GetDeviceData(dev, sizeof(DevData), (LPDIDEVICEOBJECTDATA) &ev, (LPDWORD) &n, 0);
		if (hr < 0) {
			break;
		}
		if (n == 0) {
			break;
		}
		if (ev.data & 0x80) {
			if (io_InputSuspended == 0) {
				ofs = ev.ofs;
				io_LastKeyScancode = ofs;
				((unsigned char*) IO_KEY_DOWN_ADDRESS)[(unsigned char) ofs] = one;
			}
		}
		else if (io_InputSuspended == 0) {
			ofs = ev.ofs;
			((unsigned char*) IO_KEY_DOWN_ADDRESS)[ofs] = 0;
			((unsigned char*) IO_KEY_UP_ADDRESS)[ofs] = one;
		}
	} while (hr >= 0);
	if (io_LastKeyScancode != 0) {
		stamp = tb_TimerTicks;
		key = io_LastKeyScancode;
		stamp = stamp + 9;
		*(unsigned char*) &io_RepeatKeyScancode = key;
		io_RepeatKeyTick = stamp;
	}
	else {
		stamp = io_RepeatKeyTick;
		key = *(unsigned char*) &io_RepeatKeyScancode;
	}
	if (key != 0) {
		if (io_LastKeyScancode == 0 && ((unsigned char*) IO_KEY_DOWN_ADDRESS)[io_RepeatKeyScancode & 0xff] != 0 &&
			(unsigned int) tb_TimerTicks > (unsigned int) stamp + 5) {
			io_LastKeyScancode = key;
			io_RepeatKeyTick = tb_TimerTicks;
		}
		if (((unsigned char*) IO_KEY_DOWN_ADDRESS)[io_RepeatKeyScancode & 0xff] == 0) {
			*(unsigned char*) &io_RepeatKeyScancode = 0;
			io_RepeatKeyTick = 0x4e729fff;
		}
	}
}

#if !defined(REBREW_GOLDDETL)
#define SetCursorPos ((void(__stdcall*)(int, int)) SetCursorPos)
#endif
/* ADDRESS: GOLD 0x004113f0 */
/* ADDRESS: GOLDTL 0x004125c0 */
/* ADDRESS: GOLDDETL 0x00411110 */
/* ADDRESS: GOLDDE 0x004113f0 */
void io_SetMouseCursorPos(int x, int y)
{
	((short*) io_PolledCursorState)[0] = x;
	((short*) io_PolledCursorState)[1] = y;
	((short*) io_ActiveInputState)[0] = x;
	((short*) io_ActiveInputState)[1] = y;
	(&io_ActiveCursorX)[0] = x;
	(&io_ActiveCursorX)[1] = y;
	if (CursorOsBypass == 0) {
		SetCursorPos(x, y);
	}
}
#if !defined(REBREW_GOLDDETL)
#undef SetCursorPos
#endif

/* Resets the camera to its saved start state and reapplies it. */
/* ADDRESS: GOLDTL 0x00412610 */
void io_ResetInputToCursor(void)
{
	io_PollMouseInput();
	(*(struct IO_CURSOR_STATE*) &io_ActiveCursorX) = (*(struct IO_CURSOR_STATE*) io_PolledCursorState);
	io_PollKeyboardInput();
}

/* ADDRESS: GOLDTL 0x00412630 */
/* ADDRESS: GOLDDETL 0x00411160 */
/* ADDRESS: GOLDDE 0x00411440 */
void io_PopQueuedInputState(void)
{
	int i;

	if (CursorOsBypass != 0) {
		((IO_INPUT_STATE*) &io_ActiveCursorX)->cursor[0] = ((short*) io_PolledCursorState)[0];
		((IO_INPUT_STATE*) &io_ActiveCursorX)->cursor[1] = ((short*) io_PolledCursorState)[1];
		((IO_INPUT_STATE*) &io_ActiveCursorX)->cursor[2] = ((short*) io_PolledCursorState)[2];
	}
	i = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->left_clicked = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->left_pressed = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->right_released = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->right_pressed = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[0] = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[3] = 0;
	for (; i < 32; i++) {
		if (io_QueuedInputStates[i].pending != 0) {
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_clicked = io_QueuedInputStates[i].left_clicked;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_held = io_QueuedInputStates[i].left_held;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_double_clicked = io_QueuedInputStates[i].left_double_clicked;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_pressed = io_QueuedInputStates[i].left_pressed;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_drag_lock = io_QueuedInputStates[i].left_drag_lock;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->right_released = io_QueuedInputStates[i].right_released;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->right_held = io_QueuedInputStates[i].right_held;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->middle_held = io_QueuedInputStates[i].middle_held;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->right_pressed = io_QueuedInputStates[i].right_pressed;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[0] = io_QueuedInputStates[i].sync_state[0];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[1] = io_QueuedInputStates[i].sync_state[1];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[2] = io_QueuedInputStates[i].sync_state[2];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[3] = io_QueuedInputStates[i].sync_state[3];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->wheel_down = io_QueuedInputStates[i].wheel_down;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->wheel_up = io_QueuedInputStates[i].wheel_up;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_position[0] = io_QueuedInputStates[i].sync_position[0];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_position[1] = io_QueuedInputStates[i].sync_position[1];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_position[2] = io_QueuedInputStates[i].sync_position[2];
			io_QueuedInputStates[i].pending = 0;
			io_PollKeyboardInput();
			return;
		}
	}
	io_PollKeyboardInput();
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004127a0 */
void d2_ToggleMouseClipBounds(int save)
{
	if (save == 0) {
		g_6b5c64 = io_MouseRightBound;
		g_6b5c6c = io_MouseBottomBound;
		g_6b5c74 = g_6b5c80;
		g_6b5c70 = g_6b5c84;
		io_MouseRightBound = 32000;
		io_MouseBottomBound = 32000;
		g_6b5c80 = -32000;
		g_6b5c84 = -32000;
	}
	else {
		io_MouseRightBound = g_6b5c64;
		io_MouseBottomBound = g_6b5c6c;
		g_6b5c80 = g_6b5c74;
		g_6b5c84 = g_6b5c70;
	}
}

#endif
/* ADDRESS: GOLD 0x004115b0 */
/* ADDRESS: GOLDTL 0x00412830 */
/* ADDRESS: GOLDDE 0x004115b0 */
/* ADDRESS: GOLDDETL 0x004112d0 */
void io_ClearInputButtonFlags(unsigned char flags)
{
	if (io_SwapMouseButtonsFlag) {
		if (flags & 1) {
			io_RightButtonPressed = 0;
			io_PolledRightButtonPressed = 0;
		}
		if (flags & 2) {
			io_RightButtonReleased = 0;
			io_PolledRightButtonReleased = 0;
		}
		if (flags & 4) {
			io_RightButtonHeld = 0;
			io_PolledRightButtonHeld = 0;
		}
		if (flags & 8) {
			io_LeftButtonPressed = 0;
			io_PolledLeftButtonPressed = 0;
		}
		if (flags & 16) {
			io_LeftButtonClicked = 0;
			io_PolledLeftButtonClicked = 0;
		}
		if (flags & 32) {
			io_LeftButtonHeld = 0;
			io_PolledLeftButtonHeld = 0;
		}
	}
	else {
		if (flags & 1) {
			io_LeftButtonPressed = 0;
			io_PolledLeftButtonPressed = 0;
		}
		if (flags & 2) {
			io_LeftButtonClicked = 0;
			io_PolledLeftButtonClicked = 0;
		}
		if (flags & 4) {
			io_LeftButtonHeld = 0;
			io_PolledLeftButtonHeld = 0;
		}
		if (flags & 8) {
			io_RightButtonPressed = 0;
			io_PolledRightButtonPressed = 0;
		}
		if (flags & 16) {
			io_RightButtonReleased = 0;
			io_PolledRightButtonReleased = 0;
		}
		if (flags & 32) {
			io_RightButtonHeld = 0;
			io_PolledRightButtonHeld = 0;
		}
	}
}
