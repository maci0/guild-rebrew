#if defined(REBREW_GOLD)
#include <string.h>

typedef short D2_TEXT_COORD;

typedef struct {
	int id;
	char pad4[5];
	char name[0x207];
} FileSlot;

extern int d2_CurrentWindowId;
extern char* g_14414f4;
extern char* d2_Controls;
extern char* d2_CurrentWindow;
extern int g_14673a0;
extern int io_LeftButtonPressed;
extern int d2_DialogCloseRequested;
extern int g_5fe710;
extern int d2_DialogButtonAction;

int d2_LoadForm(short x, short y, char* name);
void d2_CenterTopLevelWindows(int k);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
int d2_SetForm(int k, int i);
int io_AppendText(char* format_selector, ...);
int d2_GetWindowChildByIndex(int a, int b);
int d2_AddSpinControl(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3);
int vfs_ListFilesByExtension(char* dir, char* ext, FileSlot* out);
int d2_GetWindowListItem(int group, int item, int index);
void d2_SetElementValue(int id, ...);
int d2_ShowTxt(D2_TEXT_COORD x, D2_TEXT_COORD y, char* text, int win);
char* _itoa(int value, char* str, int radix);
void d2_SetControlTextByIndex(int index, char* text);
void d2_AssignElementFont(int id, int value);
int main_RunFrameLoop(int handler_fn, unsigned int flags);
int sprintf(char* buffer, const char* format, ...);
int d2_GetControlValue(int slot);
void d2_FreeWindowSlot(int index);

#define SELECT_CONTROL (d2_Controls + recs[i].id * 0x2ec)
#define SELECT_SHOWN (*(int*) (SELECT_CONTROL + 0x4c))
#define SELECT_VALUE (*(int*) (SELECT_CONTROL + 0x5c))
#define SELECT_WIDTH (*(short*) (SELECT_CONTROL + 0x14))
#define SELECT_FLAGS (*(int*) (SELECT_CONTROL + 0x1c0))
#define SELECT_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
/* ADDRESS: GOLD 0x005d3600 */
int d2_OpenFileSelector(int wait, int mode, int title, char* a4, char* a5, char* out)
{
	int list;
	int field;
	int result;
	int flag;
	int ok;
	int w;
	int h;
	char buf[0x20];
	FileSlot recs[32];
	int dlg;
	int count;
	int i;

	list = -1;
	field = -1;
	ok = -1;
	result = 0;
	dlg = d2_LoadForm(0, 0, "menu\\fileselector");
	d2_CenterTopLevelWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) title);
	d2_SetForm(dlg, 0);
	d2_AddSpinControl(0x140, 0x100, d2_CurrentWindowId, d2_GetWindowChildByIndex(dlg, 1), 0x18, &w, &h, &field);
	memset(recs, 0, sizeof(recs));
	count = vfs_ListFilesByExtension(a4, a5, recs);
	flag = mode & 1;
	if (!flag) {
		d2_SetForm(dlg, 3);
		ok = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) 0x1ccc));
		d2_SetForm(dlg, 0);
		list = d2_GetWindowListItem(dlg, 0, 0);
		d2_SetElementValue(list, g_14414f4);
	}
	d2_SetForm(dlg, 1);
	for (i = 0; i < count; i++) {
		recs[i].id = d2_ShowTxt(0, (short) (i * 24), recs[i].name, d2_CurrentWindowId);
		SELECT_SHOWN = 1;
		SELECT_VALUE = 1;
		SELECT_WIDTH = SELECT_WINDOW_WIDTH;
		SELECT_FLAGS = 3;
	}
	_itoa(count, buf, 10);
	d2_SetControlTextByIndex(field, buf);
	d2_AssignElementFont(field, 0x54);
	while (main_RunFrameLoop((int) d2_OpenFileSelector, wait) != 0) {
		if (g_14673a0 != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < count; i++) {
				if (g_5fe710 == recs[i].id) {
					if (flag) {
						sprintf(out, "%s\\%s%s", a4, recs[i].name, a5);
						d2_DialogCloseRequested = 1;
						result = 1;
					}
					else {
						d2_SetElementValue(list, recs[i].name);
					}
					break;
				}
			}
		}
		if (d2_DialogButtonAction != -1 && g_5fe710 == ok) {
			if (!flag) {
				sprintf(out, "%s\\%s%s", a4, d2_GetControlValue(list), a5);
			}
			d2_DialogCloseRequested = 1;
			result = 1;
		}
	}
	d2_FreeWindowSlot(dlg);
	return result;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* SIZE 0x210 */
typedef struct {
	int id;
	char pad4[5];
	char name[0x207];
} Rec;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int f18;
	char pad1c[0x40];
	int f5c;
	char pad60[0xc];
	int f6c;
	char pad70[0x160];
	int f1d0;
	char pad1d4[0x120];
} Slot;

/* SIZE 0x10 */
typedef struct {
	char pad0[0xc];
	int fc;
} Win;

extern char s_6acf98[];
extern char s_6acf90[];
extern char* g_14ac654;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int vfs_ListFilesByExtension(int, int, Rec*);
int d2_GetWindowListItem(int, int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_SetLabelText(int, char*);
void d2_SetElementFont(int, int);
int d2_GetControlValue(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define SELECT_CONTROL (d2_Controls + recs[i].id * 0x2ec)
#define SELECT_SHOWN (*(int*) (SELECT_CONTROL + 0x4c))
#define SELECT_VALUE (*(int*) (SELECT_CONTROL + 0x5c))
#define SELECT_WIDTH (*(short*) (SELECT_CONTROL + 0x14))
#define SELECT_FLAGS (*(int*) (SELECT_CONTROL + 0x1c0))
#define SELECT_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
#else
#define SELECT_SHOWN (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].value_05c)
#define SELECT_VALUE (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].value_06c)
#define SELECT_WIDTH (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].width)
#define SELECT_FLAGS (((D2_CONTROL_TL*) d2_Controls)[recs[i].id].flags_1d0)
#define SELECT_WINDOW_WIDTH (((Win*) d2_CurrentWindow)->fc)
#endif

#if defined(REBREW_GOLD)
extern char str_s_s_s_2[];
extern char str_menu_fileselector[];
#define s_6acf90 str_s_s_s_2
#define g_14ac654 (*(char**) 0x14414f4)
#define s_6acf98 str_menu_fileselector
#endif

/* ADDRESS: GOLDDETL 0x005c10d0 */
int d2_OpenFileSelector(int wait, int mode, int title, int a4, int a5, char* out)
{
	int list;
	int field;
	int result;
	int flag;
	int ok;
	int w;
	int h;
	char buf[0x20];
	Rec recs[32];
	int dlg;
	int count;
	int i;

	list = -1;
	field = -1;
	ok = -1;
	result = 0;
	dlg = d2_LoadForm(0, 0, s_6acf98);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (title));
	d2_SetForm(dlg, 0);
	d2_CreateWindowScrollbar(0x140, 0x100, d2_CurrentWindowId, d2_GetFormWindow(dlg, 1), 0x18, &w, &h, &field);
	memset(recs, 0, sizeof(recs));
	count = vfs_ListFilesByExtension(a4, a5, recs);
	flag = mode & 1;
	if (!flag) {
		d2_SetForm(dlg, 3);
		ok = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1ccc)));
		d2_SetForm(dlg, 0);
		list = d2_GetWindowListItem(dlg, 0, 0);
		d2_SetElementValue(list, g_14ac654);
	}
	d2_SetForm(dlg, 1);
	for (i = 0; i < count; i++) {
		recs[i].id = d2_ShowTxt(0, (short) (i * 24), recs[i].name, d2_CurrentWindowId);
		SELECT_SHOWN = 1;
		SELECT_VALUE = 1;
		SELECT_WIDTH = SELECT_WINDOW_WIDTH;
		SELECT_FLAGS = 3;
	}
	_itoa(count, buf, 10);
	d2_SetLabelText(field, buf);
	d2_SetElementFont(field, 0x54);
	while (main_RunFrameLoop((void*) d2_OpenFileSelector, wait) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed != 0) {
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == recs[i].id) {
					if (flag) {
						sprintf(out, s_6acf90, a4, recs[i].name, a5);
						d2_DialogCloseRequested = 1;
						result = 1;
					}
					else {
						d2_SetElementValue(list, recs[i].name);
					}
					break;
				}
			}
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == ok) {
			if (!flag) {
				sprintf(out, s_6acf90, a4, d2_GetControlValue(list), a5);
			}
			d2_DialogCloseRequested = 1;
			result = 1;
		}
	}
	d2_DestroyForm(dlg);
	return result;
}
#endif
