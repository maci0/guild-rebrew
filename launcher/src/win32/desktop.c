#include "desktop.h"

#include "../scene.h"

static int dots_per_inch(HWND window)
{
	typedef UINT(WINAPI * Dpi)(HWND);
	Dpi of_window = (Dpi) GetProcAddress(GetModuleHandleA("user32.dll"), "GetDpiForWindow");
	HDC screen;
	int dpi;

	if (of_window && window) {
		dpi = (int) of_window(window);
		if (dpi > 0) {
			return dpi;
		}
	}
	screen = GetDC(0);
	dpi = GetDeviceCaps(screen, LOGPIXELSY);
	ReleaseDC(0, screen);
	return dpi > 0 ? dpi : 96;
}

/* The desktop without the task bar, on the screen that has the window. */
static RECT work_area(HWND window)
{
	/* MONITORINFO and its functions came with Windows 98, after these headers. */
	typedef struct {
		DWORD size;
		RECT all;
		RECT work;
		DWORD flags;
	} Screen;
	typedef HANDLE(WINAPI * From)(HWND, DWORD);
	typedef BOOL(WINAPI * Info)(HANDLE, Screen*);
	HMODULE user = GetModuleHandleA("user32.dll");
	From from = (From) GetProcAddress(user, "MonitorFromWindow");
	Info info = (Info) GetProcAddress(user, "GetMonitorInfoA");
	Screen screen;
	RECT area;

	screen.size = sizeof(screen);
	if (from && info && window && info(from(window, MONITOR_DEFAULTTONEAREST), &screen)) {
		return screen.work;
	}
	SystemParametersInfoA(SPI_GETWORKAREA, 0, &area, 0);
	return area;
}

float desktop_zoom(HWND window)
{
	RECT area = work_area(window);
	float w = (float) (area.right - area.left);
	float h = (float) (area.bottom - area.top);
	float zoom = (float) dots_per_inch(window) / 96;
	float roomy = h * 0.875f / SCENE_H;
	float most = w / SCENE_W < h / SCENE_H ? w / SCENE_W : h / SCENE_H;

	if (zoom < roomy) {
		zoom = roomy;
	}
	if (zoom > most) {
		zoom = most;
	}
	zoom = (float) ((int) (zoom * 8 + 0.01f)) / 8;
	return zoom < 0.5f ? 0.5f : zoom > 2.5f ? 2.5f : zoom;
}

void desktop_center(HWND window, int w, int h)
{
	RECT area = work_area(window);
	int x = area.left + (area.right - area.left - w) / 2;
	int y = area.top + (area.bottom - area.top - h) / 2;

	SetWindowPos(window, 0, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}
