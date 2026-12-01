

#include <stdio.h>
#include <string.h>

// SIZE 0x220
typedef struct {
	int f0;
	int id;
	int slot;
	unsigned char used;
	char padd[0xc];
	char name[0x207];
} SaveItem;

extern int main_LoopFlags;
extern int d2_CurrentWindowId;
extern int io_RightButtonReleased;
extern int g_14ce8d8;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_HoveredWindow;
extern char* d2_Controls;
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
extern Win_1015f40 d2_Windows[0x60];
extern int d2_CurrentElementId;
extern char gm_InWorldHud;
extern int g_14ac644;
extern char g_7e21a0[];
extern unsigned char gm_ClientModeFlags;

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_PositionFormWindows(int, int);
void __cdecl d2_CenterForm(int, int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetFormWindow(int, int);
void __cdecl d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void __cdecl d2_PopulateSaveSlotList(int, int, void*, void*, char*, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
#include "Develop/Units/d2.v1/d2_gui.h"
/* Gold native hover test: window stride 0x3c4/id +0x26c, control stride 0x2ec/parent +0x30. */
#if defined(REBREW_GOLD)
#define d2_Controls ((char*) g_00f8f080)
#define LOAD_MENU_HOVER_PARENT ((char*) ((GuiEnt*) d2_Controls)[((GuiWin*) 0xf8f120)[d2_HoveredWindow].id].parent)
#define LOAD_MENU_WINDOW(slot) ((char*) &((GuiWin*) 0xf8f120)[slot])
#define g_14ce8d8 (*(int*) 0x1467398)
#define g_14ac644 (*(int*) 0x14414e4)
#define g_7e21a0 ((char*) 0x75e360)
#else
#define LOAD_MENU_HOVER_PARENT (*(char**) (&((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].parent))
#define LOAD_MENU_WINDOW(slot) ((char*) &((D2_WIN*) d2_Windows)[slot])
#endif

/* ADDRESS: GOLDDE 0x005c1c60 */
int __cdecl d2_ShowLoadGameMenu(void)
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
		if (g_14ce8d8 != 0) {
			for (i = 0; i < 16; i++) {
				if (items[i].used != 0 && items[i].slot != -1
				    && (d2_CurrentElementId == items[i].id || d2_HoveredWindow == items[i].slot
				        || (d2_HoveredWindow != -1
				            && LOAD_MENU_HOVER_PARENT == LOAD_MENU_WINDOW(items[i].slot)))) {
					goto found;
				}
			}
			continue;
found:
			if (gm_InWorldHud == 0 || d2_ConfirmTextIdMessageBox(g_14ac644, 0x101) != 0) {
				sprintf(text, "Gamedata\\Saves\\%s.SAV", items[i].name);
				strcpy(g_7e21a0, text);
				(*(int*)&gm_ClientModeFlags) = 0xa;
				d2_DialogCloseRequested = 1;
				result = 1;
			}
		}
	}
	d2_DestroyForm(h);
	return result;
}
