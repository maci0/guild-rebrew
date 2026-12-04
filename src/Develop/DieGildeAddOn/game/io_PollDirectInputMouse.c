#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDTL 0x004123a0 */
void __cdecl io_PollDirectInputMouse(void)
{
	DIMOUSESTATE state;
	POINT pt;
	INPUT_DEVICE* dev;
	INPUT_DEVICE_VTABLE* vtable;
	int err;
	short dx;
	short dy;
	HWND hwnd;

	dev = io_MouseDevice;
	vtable = dev->vtbl;
	err = vtable->GetDeviceState(dev, sizeof(state), &state);

	if (err != 0) {
		if (err == 0x8007001e)
			io_FormatInputError(0, err, "Access to Input Device Lost");
		else if (err == 0x80070057)
			io_FormatInputError(0, err, "Invalid Param");
		else if (err == 0x8007000c)
			io_FormatInputError(0, err, "Device not aquired");
		else if (err == 0x80070015)
			io_FormatInputError(0, err, "Device not initialized");
		else if (err == 0x8000000a)
			io_FormatInputError(0, err, "Data not available");
	}
	if (state.rgbButtons[0] & 0x80)
		io_LeftButtonHeld = 1;
	if ((state.rgbButtons[0] & 0x80) == 0) {
		io_LeftButtonPressed = 0;
		io_LeftButtonHeld = 0;
	}
	dx = (short) (*(short*) io_ActiveInputState + state.lX);
	dy = (short) (io_MouseY + state.lY);
	CursorOsBypass = 1;
	io_ActiveCursorX = dx;
	*(short*) io_PolledCursorState = dx;
	io_ActiveCursorY = dy;
	io_PolledCursorY = dy;
	*(short*) io_ActiveInputState = dx;
	io_MouseY = dy;
	pt.x = dx;
	pt.y = dy;
	hwnd = io_InputHwnd;
	ClientToScreen(hwnd, &pt);
	SetCursorPos(pt.x, pt.y);
}
