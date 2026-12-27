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
#include "Units/units_storage.h"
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

#define INPUT_STATE_C_ADDR ((int) control_ButtonStore.io_ActiveInputState + 0x20)
#define IO_MIN(a, b) ((a) < (b) ? (a) : (b))
#define IO_MAX(a, b) ((a) > (b) ? (a) : (b))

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

#else
typedef struct {
	int dwOfs;
	int dwData;
	int dwTimeStamp;
	int dwSequence;
	int uAppData;
} DI_OBJDATA_411FE0;

#endif

#if !defined(REBREW_GOLD)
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

#if !defined(REBREW_GOLD)
extern short io_ActiveInputCursorX;
#endif

extern char IID_IDirectInput8A[];
HRESULT __stdcall DirectInput8Create(HINSTANCE hinst, DWORD version, const void* iid, void** out, void* outer);

#if defined(REBREW_GOLD)
extern int io_MouseAcquireFlags;
#endif
extern int io_LeftClickDownTick;
extern int io_ClickOriginX;
extern int io_ClickOriginY;
extern int io_LeftDoubleClickTick;
extern int io_RightClickDownTick;
extern int io_MiddleClickDownTick;

#if !defined(REBREW_GOLD)
extern volatile int tb_TimerTicks;
#endif

#if defined(REBREW_GOLD)
extern short io_CursorXGold;
extern short io_CursorYGold;
#define io_ActiveInputCursorX (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x00))
#define CursorY2 (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x02))
#define io_ActiveInputDeltaX (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x06))
#define io_ActiveInputDeltaY (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x08))
#define io_ActiveInputWheelDelta (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x0a))
#define io_ActiveInputLeftClicked (control_ButtonStore.io_ActiveInputState[3])
#define io_ActiveInputLeftHeld (control_ButtonStore.io_ActiveInputState[4])
#define io_ActiveInputLeftPressed (control_ButtonStore.io_ActiveInputState[6])
#define io_ActiveInputLeftDragLock (control_ButtonStore.io_ActiveInputState[7])
#define io_ActiveInputRightReleased (control_ButtonStore.io_ActiveInputState[8])
#define io_ActiveInputRightHeld (control_ButtonStore.io_ActiveInputState[9])
#define io_ActiveInputRightPressed (control_ButtonStore.io_ActiveInputState[11])
#define io_ActiveInputMiddleReleased (control_ButtonStore.io_ActiveInputState[12])
#define io_ActiveInputMiddleHeld (control_ButtonStore.io_ActiveInputState[13])
#define io_ActiveInputMiddlePressed (control_ButtonStore.io_ActiveInputState[15])
#define io_ActiveInputWheelUp (control_ButtonStore.io_ActiveInputState[16])
#define io_ActiveInputWheelDown (control_ButtonStore.io_ActiveInputState[17])
__declspec(dllimport) int __stdcall GetCursorPos(Pt410F20*);
__declspec(dllimport) int __stdcall ScreenToClient(void*, Pt410F20*);
__declspec(dllimport) int __stdcall ClientToScreen(void*, Pt410F20*);
__declspec(dllimport) int __stdcall SetCursorPos(int, int);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
__declspec(dllimport) BOOL __stdcall ClientToScreen(void*, POINT_io_PollDirectInputMouse*);
__declspec(dllimport) BOOL __stdcall SetCursorPos(int, int);
#endif
extern int io_RepeatKeyScancode;

#if defined(REBREW_GOLDDETL)
__declspec(dllimport) void __stdcall SetCursorPos(int, int);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int io_SavedMouseRightBound;
extern int io_SavedMouseBottomBound;
extern int io_SavedMouseTopBound;
extern int io_SavedMouseLeftBound;
extern int io_MouseLeftBound;
extern int io_MouseTopBound;
#endif

int io_MouseSensitivityLevel = 512;
int io_MouseRightBound = 790;
int io_MouseBottomBound = 599;
int CursorOsBypass = 1;

#if !defined(REBREW_GOLD)
int io_SavedMouseRightBound = 0;
#endif
int io_RepeatKeyTick = 0;

#if defined(REBREW_GOLD)
int io_MouseLeftBound = 0;
#endif

#if !defined(REBREW_GOLD)
int io_SavedMouseBottomBound = 0;
int io_SavedMouseTopBound = 0;
int io_SavedMouseLeftBound = 0;
#endif
/* 8 bytes no function names in any client; type, number and names are unknown. */
int io_Unused1 = 0;
int io_Unused2 = 0;

#if !defined(REBREW_GOLD)
int io_MouseLeftBound = 0;
#endif
int io_MouseTopBound = 0;

int io_MouseAcquireFlags = 0;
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

#if !defined(REBREW_GOLD)
HWND io_InputHwnd;
#endif
IO_MOUSETABLE io_MouseTable;
CONTROL_BUTTONSTORE control_ButtonStore;
CONTROL_QUEUEBUFFERS control_QueueBuffers;
unsigned char io_LastKeyCode;
#if !defined(REBREW_GOLD)
INPUT_SYSTEM* io_DInputApi;
#endif
IO_KEYUPBLOCK io_KeyUpBlock;

#if defined(REBREW_GOLD)
short io_CursorXGold;
short io_CursorYGold;
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
char io_NetSyncStateShort0[2];
char io_NetSyncStateShort2[2];
char io_NetSyncStateShort4[2];
#endif

#if !defined(REBREW_GOLD)
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
char io_NetSyncMouseState0[4];
char io_NetSyncMouseState1[4];
char io_NetSyncMouseState2[4];
char io_NetSyncMouseState3[4];
#endif

#if defined(REBREW_GOLDDETL)
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#endif

#if !defined(REBREW_GOLD)
#endif

#if !defined(REBREW_GOLD)
#endif

#if defined(REBREW_GOLD)
short io_PolledCursorX;
#else
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#endif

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
			control_QueueBuffers.io_KeyTranslateTable[i] = (((MapVirtualKeyA(k & 0xff, 0) ^ k) & 0xff) ^ k);
		}
		else {
			control_QueueBuffers.io_KeyTranslateTable[i] = 0xffff;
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
		if (control_QueueBuffers.io_KeyTranslateTable[i] == k) {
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
	((int*) &io_MouseTable.io_ActiveCursorX)[6] = 0;
	control_QueueBuffers.io_PolledCursorState[6] = 0;
	control_ButtonStore.io_ActiveInputState[6] = 0;
	((int*) &io_MouseTable.io_ActiveCursorX)[4] = 0;
	control_QueueBuffers.io_PolledCursorState[4] = 0;
	control_ButtonStore.io_ActiveInputState[4] = 0;
	((int*) &io_MouseTable.io_ActiveCursorX)[5] = 0;
	control_QueueBuffers.io_PolledCursorState[5] = 0;
	control_ButtonStore.io_ActiveInputState[5] = 0;
	((int*) &io_MouseTable.io_ActiveCursorX)[11] = 0;
	control_QueueBuffers.io_PolledCursorState[11] = 0;
	control_ButtonStore.io_ActiveInputState[11] = 0;
	((int*) &io_MouseTable.io_ActiveCursorX)[8] = 0;
	control_QueueBuffers.io_PolledCursorState[8] = 0;
	control_ButtonStore.io_ActiveInputState[8] = 0;
	((int*) &io_MouseTable.io_ActiveCursorX)[9] = 0;
	control_QueueBuffers.io_PolledCursorState[9] = 0;
	control_ButtonStore.io_ActiveInputState[9] = 0;
	((int*) &io_MouseTable.io_ActiveCursorX)[10] = 0;
	control_QueueBuffers.io_PolledCursorState[10] = 0;
	control_ButtonStore.io_ActiveInputState[10] = 0;
}

/* ADDRESS: GOLD 0x00410690 */
/* ADDRESS: GOLDTL 0x00411740 */
/* ADDRESS: GOLDDETL 0x004103a0 */
/* ADDRESS: GOLDDE 0x00410690 */
void io_ClearMouseAndKeyState(void)
{
	*(int*) ((char*) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) + 12) = 0;
	*(int*) ((char*) &(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x20)) + 12) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 12) = 0;
	*(int*) ((char*) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) + 0) = 0;
	*(int*) ((char*) &(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x20)) + 0) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 0) = 0;
	*(int*) ((char*) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) + 4) = 0;
	*(int*) ((char*) &(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x20)) + 4) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 4) = 0;
	*(int*) ((char*) &(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) + 8) = 0;
	*(int*) ((char*) &(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x20)) + 8) = 0;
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
	obj = *(int**) &io_MouseTable.io_MouseDevice;
#elif defined(REBREW_GOLDDETL)
	obj = *(int**) &io_MouseTable.io_MouseDevice;
#else
	obj = *(int**) &io_MouseTable.io_MouseDevice;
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
	obj = io_MouseTable.io_KeyboardDevice;
#elif defined(REBREW_GOLDDETL)
	obj = io_MouseTable.io_KeyboardDevice;
#else
	obj = io_MouseTable.io_KeyboardDevice;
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
#define io_MouseY CursorY2
#endif
/* ADDRESS: GOLDDETL 0x00410480 */
/* ADDRESS: GOLD 0x00410770 */
/* ADDRESS: GOLDDE 0x00410770 */
int io_InitDirectInput(HWND hwnd, HINSTANCE hinst, int flags)
{
	HRESULT hr;
	PropDword dipdw;

	io_MouseTable.io_DirectInputInstance = hinst;
	io_MouseAcquireFlags = flags;
	io_InputHwnd = hwnd;
#if defined(REBREW_GOLD)
	hr = DirectInputCreateA(hinst, 0x700, (LPDIRECTINPUTA*) &io_DInputApi, 0);
#else
	hr = DirectInput8Create(hinst, 0x800, IID_IDirectInput8A, (void**) &io_DInputApi, 0);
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
	hr = io_DInputApi->vtbl->CreateDevice(io_DInputApi, &GUID_SysMouse, &io_MouseTable.io_MouseDevice, 0);
	if (hr < 0) {
		io_FormatInputError(0, hr, "CreateDevice(SysMouse)");
		return 0;
	}
	hr = io_MouseTable.io_MouseDevice->vtbl->SetDataFormat(io_MouseTable.io_MouseDevice, &c_dfDIMouse);
	if (hr < 0) {
		io_FormatInputError(0, hr, "SetDataFormat(SysMouse, dfDIMouse)");
		return 0;
	}
	if (flags & 2) {
		hr = io_MouseTable.io_MouseDevice->vtbl->SetCooperativeLevel(io_MouseTable.io_MouseDevice, hwnd, 0xa);
	}
	else {
		hr = io_MouseTable.io_MouseDevice->vtbl->SetCooperativeLevel(io_MouseTable.io_MouseDevice, hwnd, 5);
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
	hr = io_MouseTable.io_MouseDevice->vtbl->SetEventNotification(io_MouseTable.io_MouseDevice, 0);
	if (hr != 0) {
		io_FormatInputError(0, hr, "SetEventNotification(SysMouse)");
		return 0;
	}
	dipdw.dwSize = sizeof(PropDword);
	dipdw.dwHeaderSize = 0x10;
	dipdw.dwObj = 0;
	dipdw.dwHow = 0;
	dipdw.dwData = 0x80;
	hr = io_MouseTable.io_MouseDevice->vtbl
			 ->SetProperty(io_MouseTable.io_MouseDevice, (const void*) 1, (LPCDIPROPHEADER) &dipdw);
	if (hr < 0) {
		io_FormatInputError(0, hr, "Set buffer size(SysMouse)");
		return 0;
	}
	io_AcquireKeyboard(1);
	*(short*) control_ButtonStore.io_ActiveInputState = 200;
	(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) = 200;
	(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x4)) = 0;
	hr = io_DInputApi->vtbl->CreateDevice(io_DInputApi, &GUID_SysKeyboard, &io_MouseTable.io_KeyboardDevice, 0);
	if (hr < 0) {
		io_FormatInputError(0, hr, "CreateDevice(GUID_SysKeyboard)");
		return 0;
	}
	hr = io_MouseTable.io_KeyboardDevice->vtbl->SetDataFormat(io_MouseTable.io_KeyboardDevice, &c_dfDIKeyboard);
	if (hr < 0) {
		io_FormatInputError(0, hr, "SetDataFormat(&c_dfDIKeyboard)");
		return 0;
	}
	if (flags & 1) {
		hr = io_MouseTable.io_KeyboardDevice->vtbl->SetCooperativeLevel(io_MouseTable.io_KeyboardDevice, hwnd, 0x15);
	}
	else {
		hr = io_MouseTable.io_KeyboardDevice->vtbl->SetCooperativeLevel(io_MouseTable.io_KeyboardDevice, hwnd, 0xa);
	}
	if (hr != 0) {
		return 0;
	}
	dipdw.dwSize = sizeof(PropDword);
	dipdw.dwHeaderSize = 0x10;
	dipdw.dwObj = 0;
	dipdw.dwHow = 0;
	dipdw.dwData = 0x80;
	if (io_MouseTable.io_KeyboardDevice->vtbl
			->SetProperty(io_MouseTable.io_KeyboardDevice, (const void*) 1, (LPCDIPROPHEADER) &dipdw) < 0) {
		return 0;
	}
	io_AcquireMouse(1);
	io_BuildKeyTranslateTable();
	return 1;
}
#if defined(REBREW_GOLD)
#undef io_MouseY
#endif

/* ADDRESS: GOLDDETL 0x00410770 */
/* ADDRESS: GOLDDE 0x00410a50 */
void io_ShutdownInput(void)
{
	io_InputHwnd = 0;
	io_AcquireMouse(0);
	io_AcquireKeyboard(0);
	if (io_MouseTable.io_KeyboardDevice != 0) {
		io_MouseTable.io_KeyboardDevice->vtbl->Release(io_MouseTable.io_KeyboardDevice);
		io_MouseTable.io_MouseDevice = 0;
	}
	else if (io_MouseTable.io_MouseDevice != 0) {
		io_MouseTable.io_MouseDevice->vtbl->Release(io_MouseTable.io_MouseDevice);
		io_MouseTable.io_MouseDevice = 0;
	}
	if (io_DInputApi != 0) {
		io_DInputApi->vtbl->Release(io_DInputApi);
		io_DInputApi = 0;
	}
	if (control_QueueBuffers.io_MouseEventHandle != 0) {
		CloseHandle(control_QueueBuffers.io_MouseEventHandle);
		control_QueueBuffers.io_MouseEventHandle = 0;
	}
}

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

	t = tb_TimerTicks;
	if (io_InputSuspended != 0) {
		return;
	}

	if (io_LeftClickDownTick != 0) {
		if (t - io_LeftClickDownTick > 0xf ||
			*(short*) &control_ButtonStore.io_ActiveInputState[0] < io_ClickOriginX - 3 ||
			*(short*) &control_ButtonStore.io_ActiveInputState[0] > io_ClickOriginX + 3 ||
			(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) > io_ClickOriginY + 3 ||
			(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) < io_ClickOriginY - 3) {
			control_ButtonStore.io_ActiveInputState[5] = 1;
			io_LeftClickDownTick = 0;
			io_LeftDoubleClickTick = -1;
		}
	}

	if (control_ButtonStore.io_ActiveInputState[3] != 0 && io_MessageBoxClickPending != 0) {
		io_LeftClickDownTick = 0;
		io_MessageBoxClickPending = 0;
		control_ButtonStore.io_ActiveInputState[4] = 0;
		control_ButtonStore.io_ActiveInputState[3] = 0;
		io_LeftDoubleClickTick = -1;
		control_ButtonStore.io_ActiveInputState[5] = 0;
	}
	else {
		if (control_ButtonStore.io_ActiveInputState[4] != 0 && io_LeftClickDownTick == 0) {
			io_LeftClickDownTick = t;
			io_ClickOriginX = *(short*) &control_ButtonStore.io_ActiveInputState[0];
			io_ClickOriginY = (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2));
		}
		if (io_LeftDoubleClickTick != -1 && t - io_LeftDoubleClickTick > 0x28) {
			io_LeftClickDownTick = 0;
			io_LeftDoubleClickTick = -1;
		}
		if (control_ButtonStore.io_ActiveInputState[3] != 0) {
			if (io_LeftDoubleClickTick == -1 || t - io_LeftDoubleClickTick >= 0x28) {
				io_LeftClickDownTick = 0;
				io_LeftDoubleClickTick = t;
				if (control_ButtonStore.io_ActiveInputState[5] != 0) {
					control_ButtonStore.io_ActiveInputState[3] = 0;
					io_LeftDoubleClickTick = -1;
				}
				control_ButtonStore.io_ActiveInputState[5] = 0;
			}
			else {
				control_ButtonStore.io_ActiveInputState[7] = 1;
				control_ButtonStore.io_ActiveInputState[3] = 0;
				io_LeftDoubleClickTick = -1;
				io_LeftClickDownTick = 0;
			}
		}
	}

	if (control_ButtonStore.io_ActiveInputState[9] != 0 && io_RightClickDownTick == 0) {
		io_ClickOriginX = *(short*) &control_ButtonStore.io_ActiveInputState[0];
		io_RightClickDownTick = t;
		io_ClickOriginY = (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2));
	}
	if (io_RightClickDownTick != 0) {
		if (control_ButtonStore.io_ActiveInputState[10] == 0 && control_ButtonStore.io_ActiveInputState[9] != 0) {
			if (t - io_RightClickDownTick > 0xf) {
				io_RightClickDownTick = 0;
				control_ButtonStore.io_ActiveInputState[10] = 1;
			}
			if (*(short*) &control_ButtonStore.io_ActiveInputState[0] < io_ClickOriginX - 3 ||
				*(short*) &control_ButtonStore.io_ActiveInputState[0] > io_ClickOriginX + 3 ||
				(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) > io_ClickOriginY + 3 ||
				(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) < io_ClickOriginY - 3) {
				io_RightClickDownTick = 0;
				control_ButtonStore.io_ActiveInputState[10] = 1;
			}
		}
	}
	if (control_ButtonStore.io_ActiveInputState[8] != 0) {
		if (control_ButtonStore.io_ActiveInputState[10] != 0) {
			control_ButtonStore.io_ActiveInputState[8] = 0;
			control_ButtonStore.io_ActiveInputState[10] = 0;
			control_ButtonStore.io_ActiveInputState[4] = 0;
			control_ButtonStore.io_ActiveInputState[5] = 0;
		}
		io_RightClickDownTick = 0;
	}

	if (control_ButtonStore.io_ActiveInputState[13] != 0 && io_MiddleClickDownTick == 0) {
		io_ClickOriginX = *(short*) &control_ButtonStore.io_ActiveInputState[0];
		io_MiddleClickDownTick = t;
		io_ClickOriginY = (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2));
	}
	if (io_MiddleClickDownTick != 0) {
		if (control_ButtonStore.io_ActiveInputState[14] == 0 && control_ButtonStore.io_ActiveInputState[13] != 0) {
			if (t - io_MiddleClickDownTick > 0xf) {
				control_ButtonStore.io_ActiveInputState[14] = 1;
				io_MiddleClickDownTick = 0;
			}
			if (*(short*) &control_ButtonStore.io_ActiveInputState[0] < io_ClickOriginX - 3 ||
				*(short*) &control_ButtonStore.io_ActiveInputState[0] > io_ClickOriginX + 3 ||
				(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) > io_ClickOriginY + 3 ||
				(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) < io_ClickOriginY - 3) {
				io_MiddleClickDownTick = 0;
				control_ButtonStore.io_ActiveInputState[14] = 1;
			}
		}
	}

	if (control_ButtonStore.io_ActiveInputState[12] != 0) {
		control_ButtonStore.io_ActiveInputState[12] = 0;
		if (control_ButtonStore.io_ActiveInputState[14] != 0) {
			control_ButtonStore.io_ActiveInputState[14] = 0;
		}
		io_MiddleClickDownTick = 0;
	}

	if (control_ButtonStore.io_ActiveInputState[3] !=
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0xc)) ||
		control_ButtonStore.io_ActiveInputState[4] !=
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x10)) ||
		control_ButtonStore.io_ActiveInputState[5] != control_QueueBuffers.io_PolledCursorState[5] ||
		control_ButtonStore.io_ActiveInputState[7] != control_QueueBuffers.io_PolledCursorState[7] ||
		control_ButtonStore.io_ActiveInputState[8] !=
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x20)) ||
		control_ButtonStore.io_ActiveInputState[9] !=
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x24)) ||
		control_ButtonStore.io_ActiveInputState[10] != control_QueueBuffers.io_PolledCursorState[10] ||
		control_ButtonStore.io_ActiveInputState[12] != control_QueueBuffers.io_PolledCursorState[12] ||
		control_ButtonStore.io_ActiveInputState[13] != control_QueueBuffers.io_PolledCursorState[13] ||
		control_ButtonStore.io_ActiveInputState[14] != control_QueueBuffers.io_PolledCursorState[14] ||
		control_ButtonStore.io_ActiveInputState[17] != control_QueueBuffers.io_PolledCursorState[17] ||
		control_ButtonStore.io_ActiveInputState[16] != control_QueueBuffers.io_PolledCursorState[16]) {
		int i;
		int* p;

		i = 0x1f;
		if ((*(int*) ((char*) control_QueueBuffers.io_QueuedInputStates + 0x97c)) == 0) {
			p = &(*(int*) ((char*) control_QueueBuffers.io_QueuedInputStates + 0x97c));
			do {
				p = (int*) ((char*) p - 0x4c);
				i--;
				if ((int) p < (int) &(*(int*) ((char*) control_QueueBuffers.io_QueuedInputStates + 0x48))) {
					i = 0;
					goto store_slot;
				}
			} while (*p == 0);
			if (i < 0x1f) {
			store_slot:
				i++;
				memcpy(
					(void*) &((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i],
					control_ButtonStore.io_ActiveInputState,
					0x4c
				);
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].pending = 1;
			}
		}
	}

	memcpy(
		(void*) control_QueueBuffers.io_PolledCursorState,
		(const void*) control_ButtonStore.io_ActiveInputState,
		0x4c
	);
}
#if defined(REBREW_GOLD)
#undef io_MouseY
#endif

/* ADDRESS: GOLDDETL 0x00410bf0 */
/* ADDRESS: GOLDDE 0x00410ed0 */
void io_SwapMouseButtons(void)
{
	T411f90 t;

	if (io_SwapMouseButtonsFlag != 0) {
		t = (*(T411f90*) control_ButtonStore.io_ActiveInputState);
		(*(T411f90*) control_ButtonStore.io_ActiveInputState).f0c =
			(*(T411f90*) control_ButtonStore.io_ActiveInputState).f20;
		(*(T411f90*) control_ButtonStore.io_ActiveInputState).f18 =
			(*(T411f90*) control_ButtonStore.io_ActiveInputState).f2c;
		(*(T411f90*) control_ButtonStore.io_ActiveInputState).f2c = t.f18;
		(*(T411f90*) control_ButtonStore.io_ActiveInputState).f20 = t.f0c;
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
	io_ActiveInputDeltaX = 0;
	io_ActiveInputDeltaY = 0;
	io_ActiveInputWheelDelta = 0;
	if (io_MouseTable.io_MouseDevice == 0) {
		return;
	}
	while (1) {
		io_ActiveInputLeftPressed = 0;
		io_ActiveInputLeftClicked = 0;
		io_ActiveInputLeftDragLock = 0;
		io_ActiveInputRightPressed = 0;
		io_ActiveInputRightReleased = 0;
		io_ActiveInputMiddlePressed = 0;
		io_ActiveInputMiddleReleased = 0;
		io_ActiveInputWheelUp = 0;
		io_ActiveInputWheelDown = 0;
		if (io_MouseTable.io_MouseDevice->vtbl
					->GetDeviceData(io_MouseTable.io_MouseDevice, sizeof(ev), (LPDIDEVICEOBJECTDATA) &ev, &count, 0) <
				0 ||
			count == 0) {
			break;
		}
		switch (ev.dwOfs) {
		case 0:
			v = (int) (((float) io_MouseSensitivityLevel / 256.0f) * ev.dwData);
			io_ActiveInputCursorX += (short) v;
			io_ActiveInputDeltaX = (short) v;
			break;
		case 4:
			v = (int) (((float) io_MouseSensitivityLevel / 256.0f) * ev.dwData);
			CursorY2 += (short) v;
			io_ActiveInputDeltaY = (short) v;
			break;
		case 8:
			v = (io_MouseSensitivityLevel * ev.dwData) >> 8;
			if (v > 0) {
				io_ActiveInputWheelDown = 1;
			}
			else if (v < 0) {
				io_ActiveInputWheelUp = 1;
			}
			(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x4)) += (short) v;
			io_ActiveInputWheelDelta = (short) v;
			io_UpdateMouseClickState();
			break;
		case 12:
			v = ev.dwData;
			if (v & 0x80) {
				io_ActiveInputLeftHeld = 1;
				io_ActiveInputLeftClicked = 0;
				if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28)) == 0) {
					io_ActiveInputLeftPressed = 1;
				}
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				io_ActiveInputLeftClicked = 1;
				io_ActiveInputLeftHeld = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 13:
			v = ev.dwData;
			if (v & 0x80) {
				io_ActiveInputRightHeld = 1;
				io_ActiveInputRightReleased = 0;
				io_ActiveInputRightPressed = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				io_ActiveInputRightReleased = 1;
				io_ActiveInputRightHeld = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 14:
			v = ev.dwData;
			if (v & 0x80) {
				io_ActiveInputMiddleHeld = 1;
				io_ActiveInputMiddleReleased = 0;
				io_ActiveInputMiddlePressed = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				io_ActiveInputMiddleReleased = 1;
				io_ActiveInputMiddleHeld = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		}
	}
	if ((int) io_ActiveInputCursorX < io_MouseLeftBound) {
		io_ActiveInputCursorX = (short) io_MouseLeftBound;
	}
	if ((int) io_ActiveInputCursorX > io_MouseRightBound) {
		io_ActiveInputCursorX = (short) io_MouseRightBound;
	}
	if ((int) CursorY2 < io_MouseTopBound) {
		CursorY2 = (short) io_MouseTopBound;
	}
	if ((int) CursorY2 > io_MouseBottomBound) {
		CursorY2 = (short) io_MouseBottomBound;
	}
	if (io_MouseAcquireFlags & 4) {
		Pt410F20 pt;

		GetCursorPos(&pt);
		ScreenToClient((void*) io_InputHwnd, &pt);
		if (CursorOsBypass == 0) {
			io_ActiveInputCursorX = (short) (io_ActiveInputCursorX + pt.x - *(int*) &io_CursorXGold);
			CursorY2 = (short) (CursorY2 + (short) pt.y - io_CursorYGold);
			pt.x = (short) *(int*) &io_CursorXGold;
			pt.y = io_CursorYGold;
			ClientToScreen((void*) io_InputHwnd, &pt);
			SetCursorPos(pt.x, pt.y);
			io_UpdateMouseClickState();
			return;
		}
		io_ActiveInputCursorX = (short) IO_MAX(io_MouseLeftBound, IO_MIN(pt.x, io_MouseRightBound));
		CursorY2 = (short) IO_MAX(io_MouseTopBound, IO_MIN(pt.y, io_MouseBottomBound));
	}
	io_UpdateMouseClickState();
}

#else
/* ADDRESS: GOLDTL 0x00411fe0 */
/* ADDRESS: GOLDDETL 0x00410c40 */
void io_PollMouseInput(void)
{
	DWORD count;
	DI_OBJDATA_411FE0 ev;
	int v;

	count = 1;
	((short*) control_ButtonStore.io_ActiveInputState)[3] = 0;
	((short*) control_ButtonStore.io_ActiveInputState)[4] = 0;
	((short*) control_ButtonStore.io_ActiveInputState)[5] = 0;
	if (io_MouseTable.io_MouseDevice == 0) {
		return;
	}
	while (1) {
		control_ButtonStore.io_ActiveInputState[6] = 0;
		control_ButtonStore.io_ActiveInputState[3] = 0;
		control_ButtonStore.io_ActiveInputState[7] = 0;
		control_ButtonStore.io_ActiveInputState[11] = 0;
		control_ButtonStore.io_ActiveInputState[8] = 0;
		control_ButtonStore.io_ActiveInputState[15] = 0;
		control_ButtonStore.io_ActiveInputState[12] = 0;
		control_ButtonStore.io_ActiveInputState[16] = 0;
		control_ButtonStore.io_ActiveInputState[17] = 0;
		if (io_MouseTable.io_MouseDevice->vtbl->GetDeviceData(
				io_MouseTable.io_MouseDevice,
				sizeof(DI_OBJDATA_411FE0),
				(LPDIDEVICEOBJECTDATA) &ev,
				&count,
				0
			) < 0 ||
			count == 0) {
			break;
		}
		switch (ev.dwOfs) {
		case 0:
			v = ((*(int*) ((int) &io_MouseSensitivityLevel) / 256.0f) * ev.dwData);
			*(short*) control_ButtonStore.io_ActiveInputState += (short) v;
			((short*) control_ButtonStore.io_ActiveInputState)[3] = v;
			break;
		case 4:
			v = ((*(int*) ((int) &io_MouseSensitivityLevel) / 256.0f) * ev.dwData);
			(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) += (short) v;
			((short*) control_ButtonStore.io_ActiveInputState)[4] = v;
			break;
		case 8:
			v = *(int*) ((int) &io_MouseSensitivityLevel) * ev.dwData;
			v >>= 8;
			if (v > 0) {
				control_ButtonStore.io_ActiveInputState[17] = 1;
			}
			else if (v < 0) {
				control_ButtonStore.io_ActiveInputState[16] = 1;
			}
			(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x4)) += (short) v;
			((short*) control_ButtonStore.io_ActiveInputState)[5] = v;
			io_UpdateMouseClickState();
			break;
		case 12:
			v = ev.dwData;
			if (v & 0x80) {
				control_ButtonStore.io_ActiveInputState[4] = 1;
				control_ButtonStore.io_ActiveInputState[3] = 0;
				if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28)) == 0) {
					control_ButtonStore.io_ActiveInputState[6] = 1;
				}
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				control_ButtonStore.io_ActiveInputState[3] = 1;
				control_ButtonStore.io_ActiveInputState[4] = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 13:
			v = ev.dwData;
			if (v & 0x80) {
				control_ButtonStore.io_ActiveInputState[9] = 1;
				control_ButtonStore.io_ActiveInputState[8] = 0;
				control_ButtonStore.io_ActiveInputState[11] = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				control_ButtonStore.io_ActiveInputState[8] = 1;
				control_ButtonStore.io_ActiveInputState[9] = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		case 14:
			v = ev.dwData;
			if (v & 0x80) {
				control_ButtonStore.io_ActiveInputState[13] = 1;
				control_ButtonStore.io_ActiveInputState[12] = 0;
				control_ButtonStore.io_ActiveInputState[15] = 1;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			if (!(v & 0x80)) {
				control_ButtonStore.io_ActiveInputState[12] = 1;
				control_ButtonStore.io_ActiveInputState[13] = 0;
				io_SwapMouseButtons();
				io_UpdateMouseClickState();
			}
			break;
		}
	}
	if ((int) *(short*) control_ButtonStore.io_ActiveInputState < io_MouseLeftBound) {
		*(short*) control_ButtonStore.io_ActiveInputState = (short) io_MouseLeftBound;
	}
	if ((int) *(short*) control_ButtonStore.io_ActiveInputState > io_MouseRightBound) {
		*(short*) control_ButtonStore.io_ActiveInputState = (short) io_MouseRightBound;
	}
	if ((int) (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) < io_MouseTopBound) {
		(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) = (short) io_MouseTopBound;
	}
	if ((int) (*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) > io_MouseBottomBound) {
		(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) = (short) io_MouseBottomBound;
	}
	if (io_MouseAcquireFlags & 4) {
		POINT pt;
		GetCursorPos(&pt);
		ScreenToClient(io_InputHwnd, &pt);
		if (CursorOsBypass == 0) {
			*(short*) control_ButtonStore.io_ActiveInputState =
				(short) (*(short*) control_ButtonStore.io_ActiveInputState + pt.x -
						 *(int*) &io_MouseTable.io_ActiveCursorX);
			(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) =
				(short) ((*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) + (short) pt.y -
						 (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)));
			pt.x = (short) *(int*) &io_MouseTable.io_ActiveCursorX;
			pt.y = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
			ClientToScreen(io_InputHwnd, (void*) &pt);
			SetCursorPos(pt.x, pt.y);
			io_UpdateMouseClickState();
			return;
		}
		*(short*) control_ButtonStore.io_ActiveInputState =
			(short) IO_MAX(io_MouseLeftBound, IO_MIN(pt.x, io_MouseRightBound));
		(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) =
			(short) IO_MAX(io_MouseTopBound, IO_MIN(pt.y, io_MouseBottomBound));
	}
	io_UpdateMouseClickState();
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004123a0 */
void io_PollDirectInputMouse(void)
{
	DIMOUSESTATE_io_PollDirectInputMouse state;
	POINT_io_PollDirectInputMouse pt;
	INPUT_DEVICE* dev;
	int err;
	short dx;
	short dy;

	dev = io_MouseTable.io_MouseDevice;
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
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) = 1;
	}
	if ((state.rgbButtons[0] & 0x80) == 0) {
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) = 0;
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) = 0;
	}
	dx = (short) (control_ButtonStore.io_ActiveInputState[0] + state.lX);
	dy = (short) ((*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) + state.lY);
	CursorOsBypass = 1;
	io_MouseTable.io_ActiveCursorX = dx;
	*(short*) &control_QueueBuffers.io_PolledCursorState[0] = dx;
	(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) = dy;
	(*(short*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x2)) = dy;
	*(short*) &control_ButtonStore.io_ActiveInputState[0] = dx;
	(*(short*) ((char*) control_ButtonStore.io_ActiveInputState + 0x2)) = dy;
	pt.x = dx;
	pt.y = dy;
#if defined(REBREW_GOLDDETL)
	ClientToScreen(io_InputHwnd, (LPPOINT) &pt);
#else
	ClientToScreen(io_InputHwnd, &pt);
#endif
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

	io_LastKeyCode = 0;
	one = 1;
	do {
		dev = io_MouseTable.io_KeyboardDevice;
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
				io_LastKeyCode = ofs;
				((unsigned char*) ((int) control_QueueBuffers.io_KeyDownTable))[(unsigned char) ofs] = one;
			}
		}
		else if (io_InputSuspended == 0) {
			ofs = ev.ofs;
			((unsigned char*) ((int) control_QueueBuffers.io_KeyDownTable))[ofs] = 0;
			((unsigned char*) ((int) io_KeyUpBlock.io_KeyUpTable))[ofs] = one;
		}
	} while (hr >= 0);
	if (io_LastKeyCode != 0) {
		stamp = tb_TimerTicks;
		key = io_LastKeyCode;
		stamp = stamp + 9;
		*(unsigned char*) &io_RepeatKeyScancode = key;
		io_RepeatKeyTick = stamp;
	}
	else {
		stamp = io_RepeatKeyTick;
		key = *(unsigned char*) &io_RepeatKeyScancode;
	}
	if (key != 0) {
		if (io_LastKeyCode == 0 &&
			((unsigned char*) ((int) control_QueueBuffers.io_KeyDownTable))[io_RepeatKeyScancode & 0xff] != 0 &&
			(unsigned int) tb_TimerTicks > (unsigned int) stamp + 5) {
			io_LastKeyCode = key;
			io_RepeatKeyTick = tb_TimerTicks;
		}
		if (((unsigned char*) ((int) control_QueueBuffers.io_KeyDownTable))[io_RepeatKeyScancode & 0xff] == 0) {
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
	((short*) control_QueueBuffers.io_PolledCursorState)[0] = x;
	((short*) control_QueueBuffers.io_PolledCursorState)[1] = y;
	((short*) control_ButtonStore.io_ActiveInputState)[0] = x;
	((short*) control_ButtonStore.io_ActiveInputState)[1] = y;
	(&io_MouseTable.io_ActiveCursorX)[0] = x;
	(&io_MouseTable.io_ActiveCursorX)[1] = y;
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
	(*(struct IO_CURSOR_STATE*) &io_MouseTable.io_ActiveCursorX) =
		(*(struct IO_CURSOR_STATE*) control_QueueBuffers.io_PolledCursorState);
	io_PollKeyboardInput();
}

/* ADDRESS: GOLDTL 0x00412630 */
/* ADDRESS: GOLDDETL 0x00411160 */
/* ADDRESS: GOLDDE 0x00411440 */
void io_PopQueuedInputState(void)
{
	int i;

	if (CursorOsBypass != 0) {
		((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->cursor[0] =
			((short*) control_QueueBuffers.io_PolledCursorState)[0];
		((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->cursor[1] =
			((short*) control_QueueBuffers.io_PolledCursorState)[1];
		((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->cursor[2] =
			((short*) control_QueueBuffers.io_PolledCursorState)[2];
	}
	i = 0;
	((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->left_clicked = 0;
	((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->left_pressed = 0;
	((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->right_released = 0;
	((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->right_pressed = 0;
	((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_state[0] = 0;
	((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_state[3] = 0;
	for (; i < 32; i++) {
		if (((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].pending != 0) {
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->left_clicked =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].left_clicked;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->left_held =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].left_held;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->left_double_clicked =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].left_double_clicked;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->left_pressed =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].left_pressed;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->left_drag_lock =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].left_drag_lock;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->right_released =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].right_released;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->right_held =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].right_held;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->middle_held =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].middle_held;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->right_pressed =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].right_pressed;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_state[0] =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].sync_state[0];
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_state[1] =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].sync_state[1];
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_state[2] =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].sync_state[2];
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_state[3] =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].sync_state[3];
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->wheel_down =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].wheel_down;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->wheel_up =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].wheel_up;
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_position[0] =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].sync_position[0];
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_position[1] =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].sync_position[1];
			((IO_INPUT_STATE*) &io_MouseTable.io_ActiveCursorX)->sync_position[2] =
				((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].sync_position[2];
			((IO_INPUT_STATE*) control_QueueBuffers.io_QueuedInputStates)[i].pending = 0;
			io_PollKeyboardInput();
			return;
		}
	}
	io_PollKeyboardInput();
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004127a0 */
void d2_ToggleMouseClipBounds(int save)
{
	if (save == 0) {
		io_SavedMouseRightBound = io_MouseRightBound;
		io_SavedMouseBottomBound = io_MouseBottomBound;
		io_SavedMouseLeftBound = io_MouseLeftBound;
		io_SavedMouseTopBound = io_MouseTopBound;
		io_MouseRightBound = 32000;
		io_MouseBottomBound = 32000;
		io_MouseLeftBound = -32000;
		io_MouseTopBound = -32000;
	}
	else {
		io_MouseRightBound = io_SavedMouseRightBound;
		io_MouseBottomBound = io_SavedMouseBottomBound;
		io_MouseLeftBound = io_SavedMouseLeftBound;
		io_MouseTopBound = io_SavedMouseTopBound;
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
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2c)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x2c)) = 0;
		}
		if (flags & 2) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x20)) = 0;
		}
		if (flags & 4) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x24)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x24)) = 0;
		}
		if (flags & 8) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x18)) = 0;
		}
		if (flags & 16) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0xc)) = 0;
		}
		if (flags & 32) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x10)) = 0;
		}
	}
	else {
		if (flags & 1) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x18)) = 0;
		}
		if (flags & 2) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0xc)) = 0;
		}
		if (flags & 4) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x10)) = 0;
		}
		if (flags & 8) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2c)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x2c)) = 0;
		}
		if (flags & 16) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x20)) = 0;
		}
		if (flags & 32) {
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x24)) = 0;
			(*(int*) ((char*) control_QueueBuffers.io_PolledCursorState + 0x24)) = 0;
		}
	}
}
