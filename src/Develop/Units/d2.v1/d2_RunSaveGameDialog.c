

#include <stdio.h>

// SIZE 0x210
typedef struct {
	char pad0[9];
	char name[0x80];
	char text[0x187];
} Rec;

// SIZE 0x220
typedef struct {
	char id;
	char pad1[3];
	int h;
	int f8;
	int padc;
	Rec rec;
} Slot;

// SIZE 0x3cc
#include "Develop/Units/d2.v1/d2_win.h"








// SIZE 0x2f4
#if !defined(REBREW_GOLD)
typedef struct {
	char pad0[0x10];
	int f10;
	int f14;
	char pad18[0x28];
	D2_WIN* f40;
	char pad44[0x2b0];
} Ctl;
#endif

#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_Controls;
extern char s_6acfdc[];
extern char s_6acfcc[];
extern char s_6acfb4[];
extern char s_6ad004[];
extern char* g_14ac648;
extern char ls_SaveSlotIndex;

// SIZE 0x9600
typedef struct {
	int v[0x2580];
} Blob;

extern unsigned short ls_SavePreviewPixels[];
extern int d2_CurrentWindowId;
extern int main_LoopFlags;
extern int vfs_RootDir;
extern int d2_HoveredWindow;
extern char* g_14ac64c;
extern int io_RightButtonReleased;
extern int g_14ce8d8;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_CurrentElementId;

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
void __cdecl d2_SetElementEnabled(int, int);
int __cdecl main_RunFrameLoop(void*, int);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* __cdecl vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
void __cdecl d2_SetSlotVisibility(int, int);
int __cdecl d2_EditSlotTextInput(int, int, char*);
int __cdecl d2_OpenMessageBox(char*, int);
void __cdecl ls_SaveGame(char*, char*, int);
void __cdecl d2_DestroyForm(int);

/* Gold native window/control/state operands verified at 0x005d4720. */
#if defined(REBREW_GOLD)
#include <string.h>
#define SAVE_MENU_COPY_PREVIEW(src) memcpy(ls_SavePreviewPixels, (src), sizeof(Blob))
#define SAVE_MENU_WINDOW_STATE(id) (*(int*) (0xf8f370 + (id) * 0x3c4))
#define SAVE_MENU_HOVER_PARENT (g_00f8f080[((GuiWin*) 0xf8f120)[d2_HoveredWindow].id].parent)
#define SAVE_MENU_WINDOW(id) (&((GuiWin*) 0xf8f120)[id])
#define SAVE_MENU_CONTROL_X(id) (g_00f8f080[id].x)
#define SAVE_MENU_CONTROL_Y(id) (g_00f8f080[id].y)
#define main_LoopFlags (*(int*) 0x760638)
#define d2_HoveredWindow (*(int*) 0xf8aad0)
#define g_14ce8d8 (*(int*) 0x1467398)
#define s_6acfdc ((char*) 0x62d82c)
#define s_6acfcc ((char*) 0x62d81c)
#define s_6acfb4 ((char*) 0x62d804)
#define s_6ad004 ((char*) 0x62d854)
#define g_14ac648 (*(char**) 0x14414e8)
#define g_14ac64c (*(char**) 0x14414ec)
#define ls_SavePreviewPixels ((unsigned short*) 0x766320)
#define ls_SaveSlotIndex (*(char*) 0x6f1c38)
void __cdecl d2_FreeWindowSlot(int);
void __cdecl d2_ApplyElementEnabled(int, int);
int __cdecl d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_SetSlotVisibility d2_ApplyElementEnabled
#define d2_CreateWindowScrollbar d2_AddSpinControl
#else
#define SAVE_MENU_COPY_PREVIEW(src) ((*(Blob*) ls_SavePreviewPixels) = *(src))
#define SAVE_MENU_WINDOW_STATE(id) (*(int*) &((D2_WIN*) d2_Windows)[id].pad3c[0x224])
#define SAVE_MENU_HOVER_PARENT (((Ctl*) d2_Controls)[((D2_WIN*) d2_Windows)[d2_HoveredWindow].slot].f40)
#define SAVE_MENU_WINDOW(id) (&((D2_WIN*) d2_Windows)[id])
#define SAVE_MENU_CONTROL_X(id) (((Ctl*) d2_Controls)[id].f10)
#define SAVE_MENU_CONTROL_Y(id) (((Ctl*) d2_Controls)[id].f14)
#endif

/* ADDRESS: GOLDDE 0x005c21b0 */
int __cdecl d2_RunSaveGameDialog(Blob* src)
{
	int i;
	int dlg;
	int sel;
	int wait;
	int b;
	int a;
	int c;
	int st;
	char tmp[0x104];
	char buf[0x104];
	Slot slots[16];
	Rec recs[32];
	int flag;
	int h;

	wait = main_LoopFlags;
	dlg = d2_LoadForm(0, 0, s_6acfdc);
	d2_PositionFormWindows(dlg, 1);
	d2_CenterForm(dlg, 2);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(0, 2);
	io_AppendText((char*) (0x1c58));
	d2_SetForm(0, 0);
	d2_CreateWindowScrollbar(0x214, 0x168, d2_CurrentWindowId, d2_GetFormWindow(dlg, 1), 0x82, &a, &b, &c);
	d2_PopulateSaveSlotList(dlg, 1, slots, recs, s_6acfcc, 0);
	d2_SetElementEnabled(slots[0].h, 0);
	d2_SetElementEnabled(slots[1].h, 0);
	sel = d2_GetFormWindow(dlg, 1);
	while (main_RunFrameLoop((void*) d2_RunSaveGameDialog, wait) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (g_14ce8d8 != 0 && SAVE_MENU_WINDOW_STATE(sel) == 0) {
			for (i = 2; i < 16; i++) {
				if (d2_CurrentElementId != slots[i].h && d2_HoveredWindow != slots[i].f8) {
					if (d2_HoveredWindow == -1) {
						continue;
					}
					if (SAVE_MENU_HOVER_PARENT != SAVE_MENU_WINDOW(slots[i].f8)) {
						continue;
					}
				}
				flag = 0;
				sprintf(tmp, s_6acfb4, slots[i].rec.name);
				if (vfs_LookupPath(tmp, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &st)) {
					flag = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 0);
				if (!d2_EditSlotTextInput(SAVE_MENU_CONTROL_X(slots[i].h), SAVE_MENU_CONTROL_Y(slots[i].h), slots[i].rec.text)) {
					d2_SetSlotVisibility(slots[i].h, 1);
					break;
				}
				if (!flag || d2_ConfirmTextIdMessageBox(g_14ac64c, 0x101)) {
					sprintf(buf, s_6ad004, i);
					SAVE_MENU_COPY_PREVIEW(src);
					ls_SaveSlotIndex = (char) i;
					h = d2_OpenMessageBox(g_14ac648, 0);
					ls_SaveGame(buf, slots[i].rec.text, 1);
					d2_DestroyForm(h);
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(slots[i].h, 1);
			}
		}
	}
	d2_DestroyForm(dlg);
	return 0;
}
