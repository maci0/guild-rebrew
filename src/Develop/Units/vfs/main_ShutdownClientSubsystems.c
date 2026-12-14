#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
void m_ShutdownAllocator(void);

#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

/* ADDRESS: GOLDDE 0x0051ff90 */
/* ADDRESS: GOLD 0x00531c80 */
void main_ShutdownClientSubsystems(void)
{
	tb_ShutdownTimer();
	vfs_exit(1);
	tr_FreeStartupBuffer();
	m_ShutdownAllocator();
	ShutdownClientLogAndErrorHandler();
	ShutdownVideo();
}

#if defined(REBREW_GOLD)
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

/* Inferred layout from the 96-byte configuration passed at Gold531fc7..532042. */
typedef struct MAIN_GRAPHICS_CONFIG {
    int width, height, depth, mode, buffer_count, unknown14;
    int swap_bytes, depth_bytes, unknown20, flags, pixel_bits, texture_format;
    int unknown30, unknown34, unknown38, device_option, unknown40;
    float viewport_width, viewport_height, offset_x, offset_y;
    float near_z, far_z, scaled_width;
} MAIN_GRAPHICS_CONFIG;

char dd_EnumerateDisplayModes(int, int, HWND, int);
void main_DrainWindowMessages(void);
void d3_CreateSceneCameras(void);
void io_InitDirectInputMouse(HWND, int, int);
void io_SetMouseSensitivity(int);
void gm_ApplyGameSettings(void);
void d3_SetTextureDir(int);
void d3_SetAnimDir(int);
int d2_Open(int, int, int, char*, char*);
void d2_InitOverlayState(void);

/* Inferred: initialize the Gold renderer, display window and 2D overlay. */
/* ADDRESS: GOLD 0x00531cb0 */
int main_InitGraphicsAndUi(int mode)
{
	MAIN_GRAPHICS_CONFIG config;
	RECT work, rect;
	char text[260];
	unsigned char selected, flag0, flag1, flag2;
	unsigned char selected_index;
	DWORD exstyle;
	LONG style;
	int width, height, dx, dy;

	config.width = 0;
	config.height = 0;
	config.depth = 16;
	config.mode = 1;
	config.buffer_count = 1;
	config.unknown14 = 0;
	config.swap_bytes = 0x10000;
	config.depth_bytes = 0x1000;
	config.unknown20 = 600;
	config.flags = 8;
	config.pixel_bits = 16;
	config.texture_format = 0;
	config.unknown30 = 0;
	config.unknown34 = 0;
	config.unknown38 = 0;
	config.device_option = 32;
	config.unknown40 = 0x284;
	config.viewport_width = 456.0f;
	config.viewport_height = 78.0f;
	config.offset_x = 50.0f;
	config.offset_y = 4.0f;
	config.near_z = 12000.0f;
	config.far_z = 512.0f;
	config.scaled_width = 0.0f;
	{
		extern int main_ScreenWidth;
		extern int main_ScreenHeight;
		extern int d3_ViewportLeft_2;
		extern int d3_ViewportTop_2;
		extern int d3_ViewportRight_2;
		extern int d3_ViewportBottom_2;
		extern HWND main_GameWindow;
		extern int main_IniTextureDivider;
		extern unsigned int d3_ModelDetailMode;
		extern char d2_FormsPath[];
		extern char main_IniLanguage[];
		extern char str_project_game[];
		extern HWND d2_MainHwnd;
		extern int io_MouseRightBound;
		extern int io_MouseBottomBound;
		((void (*)(void)) 0x5d5790)();
		if (!dd_EnumerateDisplayModes(mode, 16, main_GameWindow, *(int*) main_AppInstance)) {
			goto fail;
		}
		flag0 = *(unsigned char*) 0x631225;
		flag1 = *(unsigned char*) 0x631226;
		if (flag0 != 0) {
			goto sel;
		}
		if (flag1 != 0) {
			goto sel;
		}
		if (*(unsigned char*) 0x631227 != 0) {
			goto sel;
		}
		goto fail;
	sel:
		selected = main_ResolutionIndex;
		if (selected == 0) {
			if (flag0 == 0) {
			pick1:
				if (flag1 != 0) {
					selected = 1;
					goto store_size;
				}
				if (*(unsigned char*) 0x631227 != 0) {
					selected = 2;
					goto store_size;
				}
				goto load_size;
			}
			goto have_size;
		}
		if (selected == 1) {
			if (flag1 != 0) {
				goto have_size;
			}
			goto pick0;
		}
		if (selected != 2) {
			goto have_size;
		}
		if (*(unsigned char*) 0x631227 != 0) {
			goto have_size;
		}
		flag1 = *(unsigned char*) 0x631226;
	pick0:
		if (flag0 != 0) {
			selected = 0;
			goto store_size;
		}
		goto pick1;
	store_size:
		main_ResolutionIndex = selected;
	load_size:
		selected_index = selected;
		main_ScreenWidth = ((int*) 0x62d7b8)[selected_index * 2];
		main_ScreenHeight = ((int*) 0x62d7b8)[selected_index * 2 + 1];
	have_size:
		d3_ViewportLeft_2 = 0;
		d3_ViewportTop_2 = 0;
		d3_ViewportRight_2 = main_ScreenWidth - 0x6a;
		d3_ViewportBottom_2 = main_ScreenHeight;
		SystemParametersInfoA(0x30, 0, &work, 0);
		width = work.right - work.left;
		height = work.bottom - work.top;
		rect.left = rect.top = 0;
		rect.right = main_ScreenWidth;
		rect.bottom = main_ScreenHeight;
		exstyle = GetWindowLongA(main_GameWindow, -20);
		style = GetWindowLongA(main_GameWindow, -16);
		if (AdjustWindowRectEx(&rect, style, 0, exstyle)) {
			dx = rect.right - rect.left;
			dy = rect.bottom - rect.top;
		}
		else {
			dx = (int) exstyle;
			dy = (int) exstyle;
		}
		if (mode == 3 || mode == 4) {
			SetWindowPos(main_GameWindow, HWND_TOPMOST, abs(width - dx) / 2, abs(height - dy) / 2, dx, dy, 0);
		}
		else {
			SetWindowPos(main_GameWindow, HWND_TOP, abs(width - dx) / 2, abs(height - dy) / 2, dx, dy, 0);
		}
		main_DrainWindowMessages();
		config.width = main_ScreenWidth;
		config.height = main_ScreenHeight;
		config.viewport_width = main_ScreenWidth;
		config.viewport_height = main_ScreenHeight;
		*(unsigned char*) 0x5fb5b5 = (*(unsigned char*) 0x5fb5b5 & 0xf9) | 1;
		config.depth = 16;
		config.mode = mode;
		config.buffer_count = 1;
		config.unknown14 = 0;
		config.swap_bytes = 64000;
		config.depth_bytes = 0x1000;
		config.unknown20 = 0;
		config.flags = 4;
		config.pixel_bits = 32;
		config.texture_format = 0x31545844;
		config.unknown30 = 1;
		config.unknown34 = 0;
		config.unknown38 = 0;
		config.device_option = main_IniTextureDivider;
		config.unknown40 = 32;
		config.offset_x = 0.0f;
		config.offset_y = 0.0f;
		config.near_z = 4.0f;
		config.far_z = 12000.0f;
		d3_ModelDetailMode = 2;
		config.scaled_width = (512.0 / (640.0 / (double) (unsigned int) main_ScreenWidth));
		if (!((char (*)(MAIN_GRAPHICS_CONFIG*, HWND, int)
			) 0x43bc20)(&config, main_GameWindow, *(int*) main_AppInstance)) {
			goto fail;
		}
		d3_CreateSceneCameras();
		while (ShowCursor(0) > 0) {
		}
		if (config.mode == 3) {
			io_InitDirectInputMouse(main_GameWindow, *(int*) main_AppInstance, 1);
			io_SetMouseSensitivity(0x50);
		}
		else {
			io_InitDirectInputMouse(main_GameWindow, *(int*) main_AppInstance, 6);
		}
		gm_ApplyGameSettings();
		d3_SetTextureDir(0x624a30);
		dx = *(int*) 0x624a24;
		dy = *(int*) 0x624a28;
		width = *(int*) 0x624a2c;
		*(int*) 0x5fbf80 = dx;
		*(int*) 0x5fbf84 = dy;
		*(int*) 0x5fbf88 = width;
		d3_SetAnimDir(0x624a18);
		dx = *(int*) 0x624a10;
		dy = *(int*) 0x624a14;
		width = *(int*) 0x624a04;
		height = *(int*) 0x624a08;
		selected = *(unsigned char*) 0x624a0c;
		*(int*) 0x75dca0 = dx;
		*(int*) 0x75dca4 = dy;
		*(int*) 0x5f8330 = width;
		*(int*) 0x5f8334 = height;
		*(char*) 0x5f8338 = selected;
		sprintf(d2_FormsPath, (char*) 0x6249fc);
		((void (*)(void)) 0x5d5d90)();
		sprintf(text, (char*) 0x6249e8, main_IniLanguage);
		if (!d2_Open((int) main_GameWindow, main_ScreenWidth, main_ScreenHeight, str_project_game, text)) {
			goto fail;
		}
		width = d2_ViewportWidth - 8;
		height = d2_ScreenHeight;
		d2_MainHwnd = main_GameWindow;
		io_MouseRightBound = width;
		io_MouseBottomBound = height;
		d2_InitOverlayState();
		main_DrainWindowMessages();
		return 1;
	}
fail:
	return 0;
}
#endif
