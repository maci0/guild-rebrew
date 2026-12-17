/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* SIZE 0x220 */
typedef struct {
	int f0;
	int id;
	int slot;
	unsigned char used;
	char padd[0xc];
	char name[0x207];
} SaveItem;

/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
extern int g_14ac644;

int d2_LoadForm(int, int, char*);
void d2_PositionFormWindows(int, int);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void d2_PopulateSaveSlotList(int, int, void*, void*, char*, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* Gold native hover test: window stride 0x3c4/id +0x26c, control stride 0x2ec/parent +0x30. */
#if defined(REBREW_GOLD)
#define d2_Controls ((char*) d2_Controls)
#define LOAD_MENU_HOVER_PARENT ((char*) ((GuiEnt*) d2_Controls)[((GuiWin*) 0xf8f120)[d2_HoveredWindow].id].parent)
#define LOAD_MENU_WINDOW(slot) ((char*) &((GuiWin*) 0xf8f120)[slot])
#define io_LeftButtonPressed (*(int*) 0x1467398)
#define g_14ac644 (*(int*) 0x14414e4)
#define ls_NetworkSavePath ((char*) 0x75e360)
#else
#define LOAD_MENU_HOVER_PARENT                                                                                         \
	(*(char**) (&((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].parent))
#define LOAD_MENU_WINDOW(slot) ((char*) &((D2_WIN*) d2_Windows)[slot])
#endif

#if defined(REBREW_GOLD)
/* Gold's window (0x3c4) and control (0x2ec) records, as the Gold native indexes them */
typedef struct {
	char pad0[0x26c];
	int id;
	char pad1[0x154];
} D2_LOADMENU_WIN_GOLD;

typedef struct {
	char pad0[0x30];
	void* parent;
	char pad1[0x2b8];
} D2_LOADMENU_CTL_GOLD;

void d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
/* ls_NetworkSavePath at GOLD 0x0075e360, declared as an array so strcpy compiles to Gold's indexed copy loop */
extern char g_75e360[];
#endif

/* ADDRESS: GOLDDETL 0x005c1c60 */
/* ADDRESS: GOLD 0x005d41d0 */
int d2_ShowLoadGameMenu(void)
{
	int result;
	int style;
	int h;
	int c;
	int a;
	int b;
	char text[0x104];
	SaveItem items[16];
	char buf[0x4200];
	int i;

#if defined(REBREW_GOLD)
	result = 0;
	style = main_LoopFlags;
	h = d2_LoadForm(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(h, 1);
	d2_CenterForm(h, 2);
	d2_SetForm(h, 0);
	d2_UpdateWindowSpriteBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c57));
	d2_SetForm(0, 0);
	d2_AddSpinControl(0x214, 0x168, d2_CurrentWindowId, d2_GetWindowChildByIndex(h, 1), 0x82, &b, &c, &a);
	d2_PopulateSaveSlotList(h, 1, items, buf, "gamedata/saves", 0);
	while (main_RunFrameLoop((void*) d2_ShowLoadGameMenu, style) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < 16; i++) {
				if (items[i].used != 0 && items[i].slot != -1 &&
					(d2_CurrentElementId == items[i].id || d2_HoveredWindow == items[i].slot ||
					 (d2_HoveredWindow != -1 &&
					  (char*) ((D2_LOADMENU_CTL_GOLD*)
								   d2_Controls)[((D2_LOADMENU_WIN_GOLD*) 0xf8f120)[d2_HoveredWindow].id]
							  .parent == (char*) &((D2_LOADMENU_WIN_GOLD*) 0xf8f120)[items[i].slot]))) {
					goto found;
				}
			}
			continue;
		found:
			if (gm_InWorldHud == 0 || d2_ConfirmTextIdMessageBox(g_14ac644, 0x101) != 0) {
				sprintf(text, "Gamedata\\Saves\\%s.SAV", items[i].name);
				strcpy(g_75e360, text);
				(*(int*) &gm_ClientModeFlags) = 10;
				d2_DialogCloseRequested = 1;
				result = 1;
			}
		}
	}
	d2_FreeWindowSlot(h);
	return result;
#else
	result = 0;
	style = main_LoopFlags;
	h = d2_LoadForm(0, 0, "menu\\loadgame_new");
	d2_PositionFormWindows(h, 1);
	d2_CenterForm(h, 2);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c57));
	d2_SetForm(0, 0);
	d2_CreateWindowScrollbar(0x214, 0x168, d2_CurrentWindowId, d2_GetFormWindow(h, 1), 0x82, &b, &c, &a);
	d2_PopulateSaveSlotList(h, 1, items, buf, "gamedata/saves", 0);
	while (main_RunFrameLoop(d2_ShowLoadGameMenu, style) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < 16; i++) {
				if (items[i].used != 0 && items[i].slot != -1 &&
					(d2_CurrentElementId == items[i].id || d2_HoveredWindow == items[i].slot ||
					 (d2_HoveredWindow != -1 && LOAD_MENU_HOVER_PARENT == LOAD_MENU_WINDOW(items[i].slot)))) {
					goto found;
				}
			}
			continue;
		found:
			if (gm_InWorldHud == 0 || d2_ConfirmTextIdMessageBox(g_14ac644, 0x101) != 0) {
				sprintf(text, "Gamedata\\Saves\\%s.SAV", items[i].name);
				strcpy(ls_NetworkSavePath, text);
				(*(int*) &gm_ClientModeFlags) = 0xa;
				d2_DialogCloseRequested = 1;
				result = 1;
			}
		}
	}
	d2_DestroyForm(h);
	return result;
#endif
}
