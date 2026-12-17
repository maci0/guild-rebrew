#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x14 */
typedef struct {
	DWORD dwSize;
	DWORD dwHeaderSize;
	DWORD dwObj;
	DWORD dwHow;
	DWORD dwData;
} PropDword;

extern HINSTANCE io_DirectInputInstance;
extern int io_MouseAcquireFlags;

extern int io_ActiveInputState[];
extern short io_MouseY;
extern short io_MouseWheelDelta;
extern char IID_IDirectInput8A[];
extern char str_DirectInputCreate_BetadiVersion[];
extern char str_DirectInputCreate_Invalidparam[];
extern char str_DirectInputCreate_OldVersion[];
extern char str_DirectInputCreate_OutOfMemory[];
extern char str_CreateDevice_SysMouse[];
extern char str_SetDataFormat_SysMouse_dfDIMouse[];
extern char str_SetCooperativeLevel_SysMouse_InvalidParam[];
extern char str_SetCooperativeLevel_SysMouse_DIERR_NOTINITIALIZE[];
extern char str_SetCooperativeLevel_SysMouse_Unknown_error[];
extern char str_SetEventNotification_SysMouse[];
extern char str_Set_buffer_size_SysMouse[];
extern char str_CreateDevice_GUID_SysKeyboard[];
extern char str_SetDataFormat_c_dfDIKeyboard[];

HRESULT __stdcall DirectInput8Create(HINSTANCE hinst, DWORD version, const void* iid, void** out, void* outer);

#if defined(REBREW_GOLD)
extern HINSTANCE g_1467364;
extern int io_GoldMouseAcquireFlags;
extern short g_14673e4;
extern char g_5eee60[];
extern char g_5eee50[];
extern char g_5eee38[];
extern char g_5eee20[];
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
#define io_DirectInputInstance g_1467364
#define io_MouseAcquireFlags io_GoldMouseAcquireFlags
#define io_MouseWheelDelta g_14673e4
#include "Develop/Units/d2.v1/client_cursor.h"
#define io_ActiveInputState (&io_ActiveInputCursorX)
#define io_MouseY CursorY2
#define DI_PTR_SYSMOUSE g_5eee60
#define DI_PTR_SYSKEYBOARD g_5eee50
#define DI_PTR_DFDIMOUSE g_5eee38
#define DI_PTR_DFDIKEYBOARD g_5eee20
#define str_DirectInputCreate_BetadiVersion g_5f33f8
#define str_DirectInputCreate_Invalidparam g_5f33d8
#define str_DirectInputCreate_OldVersion g_5f33b8
#define str_DirectInputCreate_OutOfMemory g_5f3398
#define str_CreateDevice_SysMouse g_5f3380
#define str_SetDataFormat_SysMouse_dfDIMouse g_5f335c
#define str_SetCooperativeLevel_SysMouse_InvalidParam g_5f3330
#define str_SetCooperativeLevel_SysMouse_DIERR_NOTINITIALIZE g_5f32fc
#define str_SetCooperativeLevel_SysMouse_Unknown_error g_5f32d0
#define str_SetEventNotification_SysMouse g_5f32b0
#define str_Set_buffer_size_SysMouse g_5f3294
#define str_CreateDevice_GUID_SysKeyboard g_5f3274
#define str_SetDataFormat_c_dfDIKeyboard g_5f3254
#else
#define DI_PTR_SYSMOUSE (&GUID_SysMouse)
#define DI_PTR_SYSKEYBOARD (&GUID_SysKeyboard)
#define DI_PTR_DFDIMOUSE (&c_dfDIMouse)
#define DI_PTR_DFDIKEYBOARD (&c_dfDIKeyboard)
#endif

/* ADDRESS: GOLDDETL 0x00410480 */
/* ADDRESS: GOLD 0x00410770 */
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
			io_FormatInputError(0, hr, str_DirectInputCreate_BetadiVersion);
			return 0;
		}
		if (hr == 0x80070057) {
			io_FormatInputError(0, hr, str_DirectInputCreate_Invalidparam);
			return 0;
		}
		if (hr == 0x8007047e) {
			io_FormatInputError(0, hr, str_DirectInputCreate_OldVersion);
			return 0;
		}
		if (hr == 0x8007000e) {
			io_FormatInputError(0, hr, str_DirectInputCreate_OutOfMemory);
		}
		return 0;
	}
	hr = io_DirectInput->vtbl->CreateDevice(io_DirectInput, DI_PTR_SYSMOUSE, &io_MouseDevice, 0);
	if (hr < 0) {
		io_FormatInputError(0, hr, str_CreateDevice_SysMouse);
		return 0;
	}
	hr = io_MouseDevice->vtbl->SetDataFormat(io_MouseDevice, DI_PTR_DFDIMOUSE);
	if (hr < 0) {
		io_FormatInputError(0, hr, str_SetDataFormat_SysMouse_dfDIMouse);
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
			io_FormatInputError(0, hr, str_SetCooperativeLevel_SysMouse_InvalidParam);
		}
		else if (hr == 0x80070015) {
			io_FormatInputError(0, hr, str_SetCooperativeLevel_SysMouse_DIERR_NOTINITIALIZE);
		}
		else {
			io_FormatInputError(0, hr, str_SetCooperativeLevel_SysMouse_Unknown_error);
		}
	}
	hr = io_MouseDevice->vtbl->SetEventNotification(io_MouseDevice, 0);
	if (hr != 0) {
		io_FormatInputError(0, hr, str_SetEventNotification_SysMouse);
		return 0;
	}
	dipdw.dwSize = sizeof(PropDword);
	dipdw.dwHeaderSize = 0x10;
	dipdw.dwObj = 0;
	dipdw.dwHow = 0;
	dipdw.dwData = 0x80;
	hr = io_MouseDevice->vtbl->SetProperty(io_MouseDevice, (const void*) 1, &dipdw);
	if (hr < 0) {
		io_FormatInputError(0, hr, str_Set_buffer_size_SysMouse);
		return 0;
	}
	io_AcquireKeyboard(1);
	*(short*) io_ActiveInputState = 200;
	io_MouseY = 200;
	io_MouseWheelDelta = 0;
	hr = io_DirectInput->vtbl->CreateDevice(io_DirectInput, DI_PTR_SYSKEYBOARD, &io_KeyboardDevice, 0);
	if (hr < 0) {
		io_FormatInputError(0, hr, str_CreateDevice_GUID_SysKeyboard);
		return 0;
	}
	hr = io_KeyboardDevice->vtbl->SetDataFormat(io_KeyboardDevice, DI_PTR_DFDIKEYBOARD);
	if (hr < 0) {
		io_FormatInputError(0, hr, str_SetDataFormat_c_dfDIKeyboard);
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
