/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern char s_67d67c[];
extern char* d2_CurrentWindow;

unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_ReleaseOverlaySprite(unsigned char*);
void d2_SetBackdropResource(int);
int d2_CreateWindow(int, int, int, int, int);
int io_AppendText(char*, ...);
void d2_CloseWindow(int);

#if defined(REBREW_GOLD)

/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

/* ADDRESS: GOLD 0x005d7cf0 */
/* ADDRESS: GOLDDE 0x005d7ba0 */
void d2_ShowCreditsScreen(void)
{
	unsigned char* fade;
	int speed;
	int win;
	int i;

	speed = 4;
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 10);
	d2_ClearScreen();
	d2_SetBackdropResource(0x7ad);
	win = d2_CreateWindow(100, 0, 0x258, d2_ScreenHeight, 0x10);
	d2_CenterWindow(win, 1);
	io_AppendText((char*) (0x2004));
	(*(GOLD_GUI_WINDOW**) &d2_CurrentWindow)->scroll = -d2_ScreenHeight;
	i = 0;
	d2_SuppressOverlay = 1;
	while (main_RunFrameLoop(d2_ShowCreditsScreen, 0x24087)) {
		if (io_RightButtonReleased || io_LastKeyScancode) {
			d2_DialogCloseRequested = 1;
		}
		(*(GOLD_GUI_WINDOW**) &d2_CurrentWindow) = &d2_Windows[win];
		if (i % speed == 0) {
			(*(GOLD_GUI_WINDOW**) &d2_CurrentWindow)->scroll++;
		}
		i++;
		if ((*(GOLD_GUI_WINDOW**) &d2_CurrentWindow)->height * 1.5 + (*(GOLD_GUI_WINDOW**) &d2_CurrentWindow)->scroll >
			(*(GOLD_GUI_WINDOW**) &d2_CurrentWindow)->limit) {
			d2_DialogCloseRequested = 1;
		}
		if (main_FrameRate >= 80.0f) {
			speed = 4;
		}
		else if (main_FrameRate >= 30.0f) {
			speed = 2;
		}
		else if (main_FrameRate < 30.0f) {
			speed = 1;
		}
	}
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
		(*(GOLD_GUI_WINDOW**) &d2_CurrentWindow) = &d2_Windows[win];
		if (i % speed == 0) {
			(*(GOLD_GUI_WINDOW**) &d2_CurrentWindow)->scroll++;
		}
		if (main_FrameRate >= 80.0f) {
			speed = 4;
		}
		else if (main_FrameRate >= 30.0f) {
			speed = 2;
		}
		else if (main_FrameRate < 30.0f) {
			speed = 1;
		}
		i++;
	}
	d2_CloseWindow(win);
	d2_SetBackdropResource(0x797);
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 10);
	d2_SuppressOverlay = 0;
}

#else

/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

extern Win_1015f40 d2_Windows[0x60];

/* ADDRESS: GOLDTL 0x005e4970 */
/* ADDRESS: GOLDDETL 0x005c5c30 */
void d2_ShowCreditsScreen(void)
{
	unsigned char* fade;
	int speed;
	int win;
	int i;

	speed = 4;
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 10);
	d2_ClearScreen();
	d2_SetBackdropResource(0x7ad);
	win = d2_CreateWindow(100, 0, 0x258, d2_ScreenHeight, 0x10);
	d2_CenterWindow(win, 1);
	io_AppendText((char*) (0x2004));
	*(int*) &(*(D2_WIN**) &d2_CurrentWindow)->pad3c[0x21c] = -d2_ScreenHeight;
	i = 0;
	d2_SuppressOverlay = 1;
	while (main_RunFrameLoop(d2_ShowCreditsScreen, 0x24087)) {
		if (io_RightButtonReleased || io_LastKeyScancode) {
			d2_DialogCloseRequested = 1;
		}
		(*(D2_WIN**) &d2_CurrentWindow) = &((D2_WIN*) d2_Windows)[win];
		if (i % speed == 0) {
			(*(int*) &(*(D2_WIN**) &d2_CurrentWindow)->pad3c[0x21c])++;
		}
		i++;
		if ((*(D2_WIN**) &d2_CurrentWindow)->height * 1.5 + *(int*) &(*(D2_WIN**) &d2_CurrentWindow)->pad3c[0x21c] >
			*(int*) &(*(D2_WIN**) &d2_CurrentWindow)->pad3c[0x218]) {
			d2_DialogCloseRequested = 1;
		}
		if (main_FrameRate >= 80.0f) {
			speed = 4;
		}
		else if (main_FrameRate >= 30.0f) {
			speed = 2;
		}
		else if (main_FrameRate < 30.0f) {
			speed = 1;
		}
	}
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
		(*(D2_WIN**) &d2_CurrentWindow) = &((D2_WIN*) d2_Windows)[win];
		if (i % speed == 0) {
			(*(int*) &(*(D2_WIN**) &d2_CurrentWindow)->pad3c[0x21c])++;
		}
		if (main_FrameRate >= 80.0f) {
			speed = 4;
		}
		else if (main_FrameRate >= 30.0f) {
			speed = 2;
		}
		else if (main_FrameRate < 30.0f) {
			speed = 1;
		}
		i++;
	}
	d2_CloseWindow(win);
	d2_SetBackdropResource(0x797);
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, s_67d67c, 0x3c, 10);
	d2_SuppressOverlay = 0;
}

#endif
