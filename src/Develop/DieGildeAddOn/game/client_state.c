__declspec(dllimport) void __stdcall SetCursorPos(int, int);
extern int CursorOsBypass;
extern int io_LeftButtonClicked;
extern int io_LeftButtonHeld;
extern int io_LeftButtonDoubleClicked;
extern int io_LeftButtonPressed;
extern int io_LeftButtonDragLock;
extern int io_RightButtonReleased;
extern int io_RightButtonHeld;
extern int io_MiddleButtonHeld;
extern int io_RightButtonPressed;
extern char io_NetSyncMouseState0[];
extern char io_NetSyncMouseState1[];
extern char io_NetSyncMouseState2[];
extern char io_NetSyncMouseState3[];
extern int io_MouseWheelDown;
extern int io_MouseWheelUp;
extern char io_NetSyncStateShort0[];
extern char io_NetSyncStateShort2[];
extern char io_NetSyncStateShort4[];
extern int io_PolledCursorState[];
extern int io_ActiveInputState[];
extern short io_ActiveCursorX;
#include "Develop/DieGildeAddOn/game/game_data.h"

struct IO_CURSOR_STATE {
	int v[0x13];
};


/* ADDRESS: GOLD 0x004113f0 */
/* ADDRESS: GOLDTL 0x004125c0 */
/* ADDRESS: GOLDDE 0x00411110 */
void __cdecl io_SetMouseCursorPos(int x, int y)
{
	((short*)io_PolledCursorState)[0] = x;
	((short*)io_PolledCursorState)[1] = y;
	((short*)io_ActiveInputState)[0] = x;
	((short*)io_ActiveInputState)[1] = y;
	(&io_ActiveCursorX)[0] = x;
	(&io_ActiveCursorX)[1] = y;
	if (CursorOsBypass == 0) {
		SetCursorPos(x, y);
	}
}

/* Resets the camera to its saved start state and reapplies it. */
/* ADDRESS: GOLDTL 0x00412610 */
void __cdecl io_ResetInputToCursor(void)
{
	io_PollMouseInput();
	(*(struct IO_CURSOR_STATE*)&io_ActiveCursorX) = (*(struct IO_CURSOR_STATE*)io_PolledCursorState);
	io_PollKeyboardInput();
}

#if defined(REBREW_GOLD)
#define IO_QUEUED_PENDING_BASE 0x1467488
#define IO_QUEUED_COORD_BASE 0x1467446
#elif defined(REBREW_GOLDDE)
#define IO_QUEUED_PENDING_BASE 0x14738c8
#define IO_QUEUED_COORD_BASE 0x1473886
#else
#define IO_QUEUED_PENDING_BASE 0x14ce9c8
#define IO_QUEUED_COORD_BASE 0x14ce986
#endif

/* ADDRESS: GOLDTL 0x00412630 */
/* ADDRESS: GOLDDE 0x00411160 */
void __cdecl io_PopQueuedInputState(void)
{
	int i;
	unsigned char* rec;

	if (*&CursorOsBypass != 0) {
		(&io_ActiveCursorX)[0] = ((short*) io_PolledCursorState)[0];
		(&io_ActiveCursorX)[1] = ((short*) io_PolledCursorState)[1];
		(&io_ActiveCursorX)[2] = ((short*) io_PolledCursorState)[2];
	}
	i = 0;
	((int*) &io_ActiveCursorX)[3] = 0;
	((int*) &io_ActiveCursorX)[6] = 0;
	((int*) &io_ActiveCursorX)[8] = 0;
	((int*) &io_ActiveCursorX)[11] = 0;
	((int*) &io_ActiveCursorX)[12] = 0;
	((int*) &io_ActiveCursorX)[15] = 0;
	for (; i < 32; i++) {
		if (*(int*) (IO_QUEUED_PENDING_BASE + i * 0x4c) != 0) {
			rec = (unsigned char*) (IO_QUEUED_COORD_BASE + i * 0x4c);
			*&io_LeftButtonClicked = *(int*) (rec + 6);
			*&io_LeftButtonHeld = *(int*) (rec + 0xa);
			*&io_LeftButtonDoubleClicked = *(int*) (rec + 0xe);
			*&io_LeftButtonPressed = *(int*) (rec + 0x12);
			*&io_LeftButtonDragLock = *(int*) (rec + 0x16);
			*&io_RightButtonReleased = *(int*) (rec + 0x1a);
			*&io_RightButtonHeld = *(int*) (rec + 0x1e);
			*&io_MiddleButtonHeld = *(int*) (rec + 0x22);
			*&io_RightButtonPressed = *(int*) (rec + 0x26);
			*(int*) &io_NetSyncMouseState0 = *(int*) (rec + 0x2a);
			*(int*) &io_NetSyncMouseState1 = *(int*) (rec + 0x2e);
			*(int*) &io_NetSyncMouseState2 = *(int*) (rec + 0x32);
			*(int*) &io_NetSyncMouseState3 = *(int*) (rec + 0x36);
			*&io_MouseWheelDown = *(int*) (rec + 0x3e);
			*&io_MouseWheelUp = *(int*) (rec + 0x3a);
			*(short*) &io_NetSyncStateShort0 = *(short*) (rec + 0);
			*(short*) &io_NetSyncStateShort2 = *(short*) (rec + 2);
			*(short*) &io_NetSyncStateShort4 = *(short*) (rec + 4);
			*(int*) (IO_QUEUED_PENDING_BASE + i * 0x4c) = 0;
			io_PollKeyboardInput();
			return;
		}
	}
	io_PollKeyboardInput();
}
