/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
/* clang-format on */

extern char g_7e25a0[];
extern HWND main_GameWindow;
extern int main_ScreenWidth;
extern int main_ScreenHeight;

LRESULT CALLBACK main_WindowProc(HWND, UINT, WPARAM, LPARAM);

#if defined(REBREW_GOLD)
#define g_7e25a0 ((char*) 0x75e760)
#define main_GameWindow (*(HWND*) 0x6f2588)
#define main_ScreenWidth (*(int*) 0x62d7d0)
#define main_ScreenHeight (*(int*) 0x62d7d4)
#define CREATE_WINDOW_PROC ((WNDPROC) 0x5317b0)
#define WINDOW_FULLSCREEN_MODE 3
#else
#define CREATE_WINDOW_PROC main_WindowProc
#define WINDOW_FULLSCREEN_MODE 0
#endif
/* ADDRESS: GOLDDETL 0x00520890 */
/* ADDRESS: GOLD 0x00532560 */
int main_CreateWindow(HINSTANCE inst, int unused, int windowed)
{
	RECT work;
	WNDCLASSA wc;
	RECT client;
	char title[0x80];
	DWORD style;
	DWORD ex_style;
	int w;
	int h;
	int nw;
	int nh;

	memset(&wc, 0, sizeof(wc));
	wc.style = 0;
	wc.lpfnWndProc = CREATE_WINDOW_PROC;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = inst;
	wc.hIcon = LoadIconA(inst, MAKEINTRESOURCE(0x65));
	wc.hCursor = LoadCursorA(0, IDC_ARROW);
	wc.hbrBackground = (HBRUSH) GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName = 0;
	wc.lpszClassName = "Die Gilde";
	if (RegisterClassA(&wc) == 0) {
		return 0;
	}
	main_FormatGameVersion(g_7e25a0);
	sprintf(title, " %s", g_7e25a0);
	SystemParametersInfoA(SPI_GETWORKAREA, 0, &work, 0);
	w = work.right - work.left;
	h = work.bottom - work.top;
	if (windowed == WINDOW_FULLSCREEN_MODE) {
		style = WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN;
		ex_style = WS_EX_TOPMOST;
		work.top = 0;
		work.left = 0;
		w = work.right;
		h = work.bottom;
	}
	else {
		style = WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
		ex_style = 0;
	}
	main_GameWindow = CreateWindowExA(ex_style, "Die Gilde", title, style, work.left, work.top, w, h, 0, 0, inst, 0);
	if (main_GameWindow == 0) {
		return 0;
	}
	ShowWindow(main_GameWindow, SW_SHOW);
	UpdateWindow(main_GameWindow);
	SetFocus(main_GameWindow);
	if (windowed != WINDOW_FULLSCREEN_MODE) {
		GetClientRect(main_GameWindow, &client);
		nw = main_ScreenWidth - client.right + w;
		nh = main_ScreenHeight - client.bottom + h;
		MoveWindow(main_GameWindow, abs(w - nw) / 2, abs(h - nh) / 2, nw, nh, TRUE);
		SetWindowPos(main_GameWindow, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	}
	else {
		SetWindowPos(
			main_GameWindow,
			HWND_TOPMOST,
			0,
			0,
			GetSystemMetrics(SM_CXSCREEN),
			GetSystemMetrics(SM_CYSCREEN),
			0
		);
	}
	return 1;
}
