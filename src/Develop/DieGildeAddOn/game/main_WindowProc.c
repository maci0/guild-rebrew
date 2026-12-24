/* clang-format off */
#include <windows.h>
#if defined(REBREW_GOLD)
#define d2_RenderAllElements d2_RenderAllElements_project_decl
#endif
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#undef d2_RenderAllElements
#endif
/* clang-format on */

#if defined(REBREW_GOLDDETL)
/* The linker folded the two equal functions of the German T&L client into this one. */
#define d2_ReleaseQuadVertexBufferThunk d2_DestroyQuadVertexBuffer
#endif

#if defined(REBREW_GOLD)
extern unsigned char main_WindowActivated;
extern int main_WindowMinimized;
extern unsigned char g_633450;
extern char* d2_GoldUiDrawingSurface;

void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
unsigned char dd_RestoreAllSurfacesIfActive(void);
unsigned char main_ReturnTrue8000(void);
void d2_FlushDirtyRects(void);
int d2_LockSurface(char* s);
void d2_RenderAllElements(void);
int d2_UnlockSurface(void* obj);
void dd_PresentDrawingBuffer(void);
void msx_ReacquireAllWaveDrivers(int window, int message);
void msx_ReacquireWaveDriver(int* audio, int window, unsigned int message);
int io_AcquireKeyboard(int acquire);
int io_AcquireMouse(int enable);
int msx_ReleaseAllDrivers(void);
#else
extern int main_WindowMinimized;
extern char main_WindowActivated;

void io_AcquireKeyboard(int);
void io_AcquireMouse(int);
void d3_ResetDeviceObjects(void);
void d2_ClearSurface(int);
#endif

#define WM_PRIVATE_7E7 0x7e7
#define WM_MOUSEHWHEEL_VALUE 0x20a
/* This SDK's winuser.h still has the Win16 value for WM_GETMINMAXINFO (0x24);
 * the reference binary switches on 0x14. */
#define WM_GETMINMAXINFO_VALUE 0x14
#define D3DERR_DEVICELOST_VALUE 0x88760869

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005317b0 */
/* ADDRESS: GOLDTL 0x00538250 */
/* ADDRESS: GOLDDETL 0x0051fb20 */
/* ADDRESS: GOLDDE 0x00531780 */
LRESULT CALLBACK main_WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int active;

	switch (uMsg) {
	case WM_DESTROY:
	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;
	case WM_PAINT:
		ValidateRect(hWnd, 0);
		return 0;
	case WM_GETMINMAXINFO_VALUE:
		ValidateRect(hWnd, 0);
		if (d2_ScreenSurface == 0) {
			return 1;
		}
		if (d2_GoldUiDrawingSurface == 0) {
			return 1;
		}
		d2_BlitSurfaceToSurface(
			0,
			0,
			((int*) d2_ScreenSurface)[1],
			((int*) d2_ScreenSurface)[2],
			(int) d2_GoldUiDrawingSurface,
			0,
			0,
			d2_ScreenSurface
		);
		return 1;
	case WM_ACTIVATEAPP:
		if (wParam != 0) {
			if (main_WindowMinimized == 0) {
				goto exit0;
			}
			if (main_WindowActivated == 0) {
				goto cleared;
			}
			while (!dd_RestoreAllSurfacesIfActive()) {
			}
			while (g_633450 && !main_ReturnTrue8000()) {
			}
			d2_FlushDirtyRects();
			if (d2_LockSurface((char*) d2_ScreenSurface)) {
				d2_BlitSurfaceToSurface(
					0,
					0,
					((int*) d2_ScreenSurface)[1],
					((int*) d2_ScreenSurface)[2],
					(int) d2_GoldUiDrawingSurface,
					0,
					0,
					d2_ScreenSurface
				);
				d2_RenderAllElements();
				d2_UnlockSurface((void*) d2_ScreenSurface);
				dd_PresentDrawingBuffer();
				d2_BlitSurfaceToSurface(
					0,
					0,
					((int*) d2_ScreenSurface)[1],
					((int*) d2_ScreenSurface)[2],
					(int) d2_GoldUiDrawingSurface,
					0,
					0,
					d2_ScreenSurface
				);
			}
			tb_TimerPaused = 0;
			msx_ReacquireAllWaveDrivers((int) hWnd, WM_PRIVATE_7E7);
			io_AcquireKeyboard(1);
			io_AcquireMouse(1);
		cleared:
			main_WindowMinimized = 0;
			return 0;
		}
		if (main_WindowMinimized == 1) {
			goto exit0;
		}
		active = main_WindowActivated;
		main_WindowMinimized = 1;
		if (active) {
			io_AcquireKeyboard(0);
			io_AcquireMouse(0);
			msx_ReleaseAllDrivers();
			tb_TimerPaused = 1;
		}
		SetWindowPos(hWnd, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		return 0;
	case WM_MOUSEHWHEEL_VALUE:
		ValidateRect(hWnd, 0);
		return 1;
	case WM_POWERBROADCAST:
		if (wParam == 0) {
			return 0x424D5144;
		}
	default:
		return DefWindowProcA(hWnd, uMsg, wParam, lParam);
	case WM_PRIVATE_7E7:
		msx_ReacquireWaveDriver((int*) wParam, (int) hWnd, WM_PRIVATE_7E7);
		goto exit0;
	}
exit0:
	return 0;
}
#else
LRESULT CALLBACK main_WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int hr;
	int active;

	switch (uMsg) {
	case WM_DESTROY:
	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;
	case WM_PAINT:
		ValidateRect(hWnd, 0);
		return 0;
	case WM_GETMINMAXINFO_VALUE:
		ValidateRect(hWnd, 0);
		if (d2_ScreenSurface) {
			d2_ClearSurface(d2_ScreenSurface);
		}
		return 1;
	case WM_ACTIVATEAPP:
		/* The two guard exits share one `return 0` epilogue in the target
		 * (0x538414) and the flag-clear exits share another (0x538386);
		 * spelled with gotos so the blocks are shared directly instead of
		 * tail-merged or duplicated. */
		if (wParam != 0) {
			if (!main_WindowMinimized) {
				goto exit0;
			}
			if (!main_WindowActivated) {
				goto cleared;
			}
			hr = d3_TestCooperativeLevel();
			if (hr == E_FAIL) {
				goto resume;
			}
			hr = d3_TestCooperativeLevel();
			if (hr == 0) {
				goto resume;
			}
			hr = d3_TestCooperativeLevel();
			if (hr == (int) D3DERR_DEVICELOST_VALUE) {
				goto teardown;
			}
			do {
				Sleep(250);
				hr = d3_TestCooperativeLevel();
			} while (hr != (int) D3DERR_DEVICELOST_VALUE);
		teardown:
			d3_ReleaseRenderVertexBuffers();
			d3_ReleaseBackBuffer();
			d2_OnLostRenderToSurface();
			d2_ReleaseQuadVertexBufferThunk();
			d3_ResetDeviceObjects();
			d2_RebuildQuadVertexBuffer();
			d2_ResetRenderToSurface();
			d3_AcquireBackBuffer();
			d3_CreateRenderVertexBuffers();
		resume:
			tb_TimerPaused = 0;
			msx_ReacquireAllWaveDrivers((int) hWnd, WM_PRIVATE_7E7);
			io_AcquireKeyboard(1);
			io_AcquireMouse(1);
		cleared:
			main_WindowMinimized = 0;
			return 0;
		}
		if (main_WindowMinimized == 1) {
			goto exit0;
		}
		active = main_WindowActivated;
		main_WindowMinimized = 1;
		if (active) {
			io_AcquireKeyboard(0);
			io_AcquireMouse(0);
			msx_ReleaseAllDrivers();
			tb_TimerPaused = 1;
		}
		/* HWND_BOTTOM (1), not HWND_TOP: the reference pushes the live
		 * `mov esi,1` value from the flag stores. */
		SetWindowPos(hWnd, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		return 0;
	case WM_MOUSEHWHEEL_VALUE:
		ValidateRect(hWnd, 0);
		return 1;
	case WM_POWERBROADCAST:
		if (wParam == 0) {
			return 0x424D5144;
		}
	default:
		return DefWindowProcA(hWnd, uMsg, wParam, lParam);
	case WM_PRIVATE_7E7:
		msx_ReacquireWaveDriver((int) wParam, (int) hWnd, WM_PRIVATE_7E7);
		goto exit0;
	}
exit0:
	return 0;
}
#endif
