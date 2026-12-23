/* clang-format off */
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern void main_PumpWindowMessages(void);
extern char d3_CreateGraphicsDevice(HWND, void*, unsigned char, unsigned char);
extern void ReportMessage(const char*);
extern void m_ShutdownAllocator(void);
extern char d3_Init(void*, HWND, int);
extern void io_InitDirectInputMouse(HWND, int, int);
extern void main_SetScreensaverActive(int);
/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */
extern int d2_Open(HWND, int, int, char*, char*);
extern void d2_InitOverlayState(void);
extern int d2_MainHwnd;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/dd_vesa/dd_vesa.h"
#endif
/* clang-format on */
extern char d2_FormsPath[256];
extern char str_D3D8_1_failed[15];
extern char str_forms[7];
extern char str_gilde_add_on_s_gfx[20];
extern char str_objects[9];
extern char str_textures[10];
extern char str_project_game[15];
extern HWND main_GameWindow;

#if defined(REBREW_GOLD)
extern unsigned int io_IniResolutionDimensions[6]; /* width and height of the three display modes */
char dd_EnumerateDisplayModes(int, int, HWND, int);

typedef struct {
	int width;
	int height;
	int bpp;
	int mode;
	int use_d3d;
	int f_14;
	int poly_count;
	int texture_count;
	int f_20;
	int hicolor_texture_count;
	int f_28;
	int texture_format;
	int f_30;
	int f_34;
	int f_38;
	int texture_divider;
	int shadow_bpp;
	float x;
	float y;
	float view_width;
	float view_height;
	float near_plane;
	float far_plane;
	float focal_length;
} D3_WINDOW_GFX_CONFIG;
/* SIZE 0x60 */

/* Creates the game window and the DirectDraw device in the first supported
 * display mode, then opens the renderer, the input devices and the gfx file. */
/* ADDRESS: GOLD 0x00531cb0 */
/* ADDRESS: GOLDDE 0x00531c50 */
int main_CreateGameWindowAndDevice(int mode)
{
	D3_WINDOW_GFX_CONFIG g = {0, 0, 0x10, 1,    1,     0,      0x10000, 0x1000, 600,  8,        0x10,   0,
							  0, 0, 0,    0x20, 0x284, 456.0f, 78.0f,   50.0f,  4.0f, 12000.0f, 512.0f, 0.0f};
	RECT work;
	RECT rc;
	char text[MAX_PATH];
	int style;
	int exstyle;
	int dx;
	int dy;
	int w;
	int h;

	io_LoadIniSettings();
	if (!dd_EnumerateDisplayModes(mode, 0x10, main_GameWindow, *(int*) main_AppInstance)) {
		return 0;
	}
	if (!dd_HasMode800x600 && !dd_HasMode1024x768 && !dd_HasMode1152x864) {
		return 0;
	}
	if (main_ResolutionIndex == 0) {
		if (!dd_HasMode800x600) {
			if (dd_HasMode1024x768) {
				main_ResolutionIndex = 1;
			}
			else if (dd_HasMode1152x864) {
				main_ResolutionIndex = 2;
			}
			main_ScreenWidth = io_IniResolutionDimensions[main_ResolutionIndex * 2];
			main_ScreenHeight = io_IniResolutionDimensions[main_ResolutionIndex * 2 + 1];
		}
	}
	else if (main_ResolutionIndex == 1) {
		if (!dd_HasMode1024x768) {
			if (dd_HasMode800x600) {
				main_ResolutionIndex = 0;
			}
			else if (dd_HasMode1152x864) {
				main_ResolutionIndex = 2;
			}
			main_ScreenWidth = io_IniResolutionDimensions[main_ResolutionIndex * 2];
			main_ScreenHeight = io_IniResolutionDimensions[main_ResolutionIndex * 2 + 1];
		}
	}
	else if (main_ResolutionIndex == 2) {
		if (!dd_HasMode1152x864) {
			if (dd_HasMode800x600) {
				main_ResolutionIndex = 0;
			}
			else if (dd_HasMode1024x768) {
				main_ResolutionIndex = 1;
			}
			main_ScreenWidth = io_IniResolutionDimensions[main_ResolutionIndex * 2];
			main_ScreenHeight = io_IniResolutionDimensions[main_ResolutionIndex * 2 + 1];
		}
	}
	d3_ViewportLeft_2 = 0;
	d3_ViewportTop_2 = 0;
	d3_ViewportRight_2 = main_ScreenWidth - 0x6a;
	d3_ViewportBottom_2 = main_ScreenHeight;
	SystemParametersInfoA(0x30, 0, &work, 0);
	w = work.right - work.left;
	h = work.bottom - work.top;
	rc.left = 0;
	rc.top = 0;
	rc.right = main_ScreenWidth;
	rc.bottom = main_ScreenHeight;
	exstyle = GetWindowLongA(main_GameWindow, -0x14);
	style = GetWindowLongA(main_GameWindow, -0x10);
	if (AdjustWindowRectEx(&rc, style, 0, exstyle)) {
		dx = rc.right - rc.left;
		dy = rc.bottom - rc.top;
	}
	if (mode == 3 || mode == 4) {
		SetWindowPos(main_GameWindow, HWND_TOPMOST, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	else {
		SetWindowPos(main_GameWindow, HWND_TOP, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	main_PumpWindowMessages();
	g.x = main_ScreenWidth;
	g.y = main_ScreenHeight;
	g.width = main_ScreenWidth;
	g.height = main_ScreenHeight;
	g.bpp = 0x10;
	g.mode = mode;
	g.use_d3d = 1;
	g.f_14 = 0;
	g.view_width = 0.0f;
	g.view_height = 0.0f;
	g.f_30 = 1;
	g.f_34 = 0;
	g.f_38 = 0;
	g.texture_divider = main_IniTextureDivider;
	g.shadow_bpp = 0x20;
	g.hicolor_texture_count = 4;
	g.f_28 = 0x20;
	g.texture_format = 0x31545844;
	g.poly_count = 0xfa00;
	g.texture_count = 0x1000;
	g.f_20 = 0;
	g.near_plane = 4.0f;
	g.far_plane = 12000.0f;
	d3_LODMode = 2;
	((unsigned char*) &d3_DefaultRenderStateFlags)[1] = (((unsigned char*) &d3_DefaultRenderStateFlags)[1] & 0xf9) | 1;
	g.focal_length = 512.0 / (640.0 / (double) (unsigned int) main_ScreenWidth);
	if (!d3_Init(&g, main_GameWindow, *(int*) main_AppInstance)) {
		return 0;
	}
	d3_CreateSceneCameras();
	while (ShowCursor(0) > 0)
		;
	if (g.mode == 3) {
		io_InitDirectInputMouse(main_GameWindow, *(int*) main_AppInstance, 1);
		io_SetMouseSensitivity(0x50);
	}
	else {
		io_InitDirectInputMouse(main_GameWindow, *(int*) main_AppInstance, 6);
	}
	gm_ApplyGameSettings();
	d3_SetTextureDir((int) "textures/");
	strcpy(d3_AnimationBaseDir, "animations/");
	d3_SetAnimDir((int) "objects/");
	strcpy(d3_GroupsPath, "groups/");
	strcpy(evt_ScriptPath, "scripts/");
	sprintf(d2_FormsPath, "forms\\");
	d3_ApplyGraphicsOptions();
	sprintf(text, "gilde_add_on_%s.gfx", main_IniLanguage);
	if (!d2_Open(main_GameWindow, main_ScreenWidth, main_ScreenHeight, str_project_game, text)) {
		return 0;
	}
	d2_MainHwnd = (int) main_GameWindow;
	io_MouseRightBound = d2_ViewportWidth - 8;
	io_MouseBottomBound = d2_ScreenHeight;
	d2_InitOverlayState();
	main_PumpWindowMessages();
	return 1;
}
#else
typedef struct D3_WINDOW_GFX_CONFIG {
	int w2;
	int h2;
	int fmt;
	int count;
	int ms;
	int swap;
	int depth;
	int flags;
	int refresh;
	int dxt;
	int a50;
	int a54;
	int a58;
	int a5c;
	int a60;
	float x;
	float y;
	float a6c;
	float a70;
	float f74;
	float f78;
	float f7c;
} D3_WINDOW_GFX_CONFIG;

/* Creates the game window and the D3D8.1 device: work-area sizing, window
 * style round-trip, render-state defaults and the gfx file list. */
/* ADDRESS: GOLDTL 0x00538850 */
/* ADDRESS: GOLDDETL 0x00520050 */
int main_CreateGameWindowAndDevice(int topmost)
{
	D3_WINDOW_GFX_CONFIG g;
	RECT work;
	RECT rc;
	char text[MAX_PATH];
	int style;
	int exstyle;
	int dx;
	int dy;
	int w;
	int h;

	g.w2 = 0;
	g.h2 = 0;
	g.fmt = 0x10;
	g.count = 1;
	g.ms = 1;
	g.swap = 0x4000;
	g.depth = 0x1000;
	g.flags = 8;
	g.refresh = 0x18;
	g.dxt = 0;
	g.a50 = 0;
	g.a54 = 0;
	g.a58 = 0;
	g.a5c = 0;
	g.a60 = 0x20;
	g.x = 0.0f;
	g.y = 0.0f;
	g.a6c = 0.0f;
	g.a70 = 0.0f;
	g.f74 = 4.0f;
	g.f78 = 12000.0f;
	g.f7c = 640.0f;
	dx = 0;
	dy = 0;
	io_LoadIniSettings();
	d3_ViewportLeft_2 = 0;
	d3_ViewportTop_2 = 0;
	d3_ViewportRight_2 = main_ScreenWidth - 0x6a;
	d3_ViewportBottom_2 = main_ScreenHeight;
	SystemParametersInfoA(0x30, 0, &work, 0);
	w = work.right - work.left;
	h = work.bottom - work.top;
	rc.left = 0;
	rc.top = 0;
	rc.right = main_ScreenWidth;
	rc.bottom = main_ScreenHeight;
	exstyle = GetWindowLongA((HWND) main_GameWindow, -0x14);
	style = GetWindowLongA((HWND) main_GameWindow, -0x10);
	if (AdjustWindowRectEx(&rc, style, 0, exstyle)) {
		dx = rc.right - rc.left;
		dy = rc.bottom - rc.top;
	}
	if (topmost != 0) {
		SetWindowPos((HWND) main_GameWindow, HWND_TOP, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	else {
		SetWindowPos((HWND) main_GameWindow, HWND_TOPMOST, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	main_PumpWindowMessages();
	g.x = main_ScreenWidth;
	g.y = main_ScreenHeight;
	g.w2 = main_ScreenWidth;
	g.ms = (topmost == 1);
	g.h2 = main_ScreenHeight;
	g.a5c = main_IniTextureDivider;
	g.fmt = 0x10;
	g.count = 0;
	g.a6c = 0.0f;
	g.a70 = 0.0f;
	g.a50 = 1;
	g.a54 = 0;
	g.a58 = 0;
	g.a60 = 0x20;
	g.flags = 8;
	g.dxt = 0x31545844;
	g.swap = 0xfa00;
	g.depth = 0x1000;
	g.refresh = 0x20;
	g.f74 = 4.0f;
	g.f78 = 12000.0f;
	d3_LODMode = 2;
	g.f7c = (512.0 / (640.0 / (double) (unsigned int) main_ScreenWidth));
	d3_EnumerateDisplayAdapters(main_ScreenWidth, main_ScreenHeight, topmost == 1);
	if (!d3_CreateGraphicsDevice((HWND) main_GameWindow, (void*) d3_SelectDisplayMode, topmost == 1, 1)) {
		ReportMessage(str_D3D8_1_failed);
		d3_ClearDisplayAdapterList();
		m_ShutdownAllocator();
		ShutdownClientLogAndErrorHandler();
		return 0;
	}
	d3_ClearDisplayAdapterList();
	if (!d3_Init(&g, (HWND) main_GameWindow, main_Instance)) {
		return 0;
	}
	d3_CreateSceneCameras();
	while (ShowCursor(0) > 0)
		;
	if (topmost == 0) {
		if (main_IsWindowsNT == 0) {
			main_ScreensaverWasActive = main_IsScreensaverActive();
			if (main_ScreensaverWasActive != 0) {
				main_SetScreensaverActive(0);
			}
		}
		io_InitDirectInputMouse((HWND) main_GameWindow, main_Instance, 1);
		io_SetMouseSensitivity(0x50);
	}
	else {
		io_InitDirectInputMouse((HWND) main_GameWindow, main_Instance, 6);
	}
	gm_ApplyGameSettings();
	d3_SetTextureRootPath(str_textures);
	strcpy(d3_AnimationBaseDir, "animations/");
	d3_SetObjectBasePath(str_objects);
	strcpy(d3_GroupsPath, "groups/");
	strcpy(evt_ScriptPath, "scripts/");
	sprintf(d2_FormsPath, str_forms);
	d3_ApplyGraphicsOptions();
	sprintf(text, str_gilde_add_on_s_gfx, main_IniLanguage);
	if (!d2_Open((HWND) main_GameWindow, main_ScreenWidth, main_ScreenHeight, str_project_game, text)) {
		return 0;
	}
	d2_MainHwnd = (int) main_GameWindow;
	d2_MouseRightBoundary = d2_ViewportWidth - 8;
	d2_MouseBottomBoundary = d2_ScreenHeight;
	d2_InitOverlayState();
	main_PumpWindowMessages();
	return 1;
}
#endif
