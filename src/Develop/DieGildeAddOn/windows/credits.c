/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */

#if defined(REBREW_GOLD)
typedef struct {
	char pad_00[0x48];
	int flag_48;
	int flag_4c;
	char pad_50[0x174];
	int width;
	char pad_1c8[4];
	int height;
	int style;
	char pad_1d4[0x118];
} Control;

#endif

extern char io_LastKeyScancode;
extern char* d2_CurrentWindow;
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
int d2_CreateWindow(int, int, int, int, int);
int io_AppendText(char*, ...);
void d2_CloseWindow(int);

#if !defined(REBREW_GOLD)
extern Win_1015f40 d2_Windows[0x60];
#endif

#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
extern int sv_ClickedObjekt;
int RegisterStatusText(char*, int, int);
extern char str_empty[];
void d2_ShowStatusBanner(char*);

#if defined(REBREW_GOLD)
extern int d2_LoadForm(int, int, char*);
extern int d2_SetForm(int, int);
extern int d2_AddElementToWindow(short, short, int, int);
extern void d2_SetElementFont(int, int);
extern void d2_SetControlText(int, char*);
extern int d2_IsPrivilegeMessageEnabled(int);
extern int d2_GetControlValue(int);
#endif

#if !defined(REBREW_GOLD)
int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetElementFont(int, int);
void d2_SetControlText(int, int);
int d2_IsPrivilegeMessageEnabled(int);
int d2_GetControlValue(int);
void d2_ShowCreditsScreen(void);
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005d7cf0 */
/* ADDRESS: GOLDDE 0x005d7ba0 */
void d2_ShowCreditsScreen(void)
{
	unsigned char* fade;
	int speed;
	int win;
	int i;

	speed = 4;
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 10);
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
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 1);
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
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 10);
	d2_SuppressOverlay = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005e4970 */
/* ADDRESS: GOLDDETL 0x005c5c30 */
void d2_ShowCreditsScreen(void)
{
	unsigned char* fade;
	int speed;
	int win;
	int i;

	speed = 4;
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_ReleaseOverlaySprite(fade);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 10);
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
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 1);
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
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x3c, 10);
	d2_SuppressOverlay = 0;
}

#endif
/* ADDRESS: GOLD 0x005d7fe0 */
/* ADDRESS: GOLDTL 0x005e4c50 */
/* ADDRESS: GOLDDETL 0x005c5f10 */
/* ADDRESS: GOLDDE 0x005d7e90 */
void d2_PauseGameLoop(void)
{
	int flags;

	flags = (main_LoopFlags & ~0x2000) | 0x100000;
	tb_TimerPaused = 1;
	d2_ShowStatusBanner("Pause");
	(*(unsigned char*) &gm_InWorldHud) = 0;
	while (main_RunFrameLoop(0, flags) != 0) {
		if (io_LastKeyScancode == 0x39) {
			break;
		}
	}
	d2_ShowStatusBanner(str_empty);
	tb_TimerPaused = 0;
	(*(unsigned char*) &gm_InWorldHud) = 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005d8060 */
/* ADDRESS: GOLDDE 0x005d7f10 */
void d2_ShowTutorialOptionsDialog(void)
{
	int window;
	int i;
	int control;
	int slots[16];

	window = d2_LoadForm(0, 0, "menu\\messagefilter");
	d2_CenterDialogWindows(window);
	d2_SetForm(window, 2);
	i = 0;
	do {
		control = d2_AddElementToWindow(8, (short) (i * 28 + 10), i + 0x605, d2_CurrentWindowId);
		slots[i] = control;
		((Control*) ((char*) d2_Controls))[control].flag_48 = 1;
		((Control*) ((char*) d2_Controls))[control].flag_4c = 1;
		d2_SetElementFont(control, 0x55);
		d2_SetControlText(control, txt_TextEntries[7376 + i]);
		((Control*) ((char*) d2_Controls))[control].width = 0x78;
		((Control*) ((char*) d2_Controls))[control].height = 0x1e;
		((Control*) ((char*) d2_Controls))[control].style = 3;
		d2_SetElementValue(control, d2_IsPrivilegeMessageEnabled(i + 0x605) == 0);
		++i;
	} while (i < 9);

	while (main_RunFrameLoop(d2_ShowTutorialOptionsDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
			i = 0;
			do {
				d2_ToggleMessageFilterFlag(i + 0x605, d2_GetControlValue(slots[i]) == 0);
				++i;
			} while (i < 9);
		}
	}
	d2_DestroyForm(window);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x005c5f90 */
void d2_RunMessageFilterDialog(void)
{
	int h;
	int btn[16];
	int i;
	int b;

	h = d2_LoadForm(0, 0, "menu\\messagefilter");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	for (i = 0; i < 9; i++) {
		b = d2_AddElementToWindow(8, i * 0x1c + 0xa, 0x605 + i, d2_CurrentWindowId);
		btn[i] = b;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_058)) = 1;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_05c)) = 1;
		d2_SetElementFont(b, 0x55);
		d2_SetControlText(b, (int) txt_TextEntries[7376 + i]);
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_1d4)) = 0x78;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_1dc)) = 0x1e;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_1e0)) = 3;
		d2_SetElementValue(b, d2_IsPrivilegeMessageEnabled(0x605 + i) == 0);
	}
	while (main_RunFrameLoop(d2_RunMessageFilterDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || (*(unsigned char*) &io_LastKeyScancode) == 1) {
			d2_DialogCloseRequested = 1;
			for (i = 0; i < 9; i++) {
				d2_ToggleMessageFilterFlag(0x605 + i, d2_GetControlValue(btn[i]) == 0);
			}
		}
	}
	d2_DestroyForm(h);
}

#endif
