#if defined(REBREW_GOLD)
typedef struct GuiWin {
	char pad00[0x4];
	short x;
	short y;
	short width;
	short height;
	char pad0c[0x18 - 0xc];
	int* list;
	short count;
	char pad1e[0x28 - 0x1e];
	int f28;
	char pad2c[0x248 - 0x2c];
	short scroll;
	char pad24a[0x264 - 0x24a];
	int f264;
	char pad268[0x26c - 0x268];
	int id;
	char pad270[0x27c - 0x270];
	short font;
	char pad27e[0x280 - 0x27e];
	int active;
	char pad284[0x3a8 - 0x284];
	int f3a8;
	int f3ac;
	char pad3b0[0x3c4 - 0x3b0];
} GuiWin;

typedef struct GuiEnt {
	int id;
	char pad04[0x8 - 0x4];
	int f08;
	char* data;
	short x;
	short y;
	short w;
	short f16;
	int kind;
	short f1c;
	short f1e;
	short f20;
	short f22;
	short f24;
	char pad26[0x28 - 0x26];
	int f28;
	int f2c;
	GuiWin* parent;
	char pad34[0x3c - 0x34];
	int hidden;
	int f40;
	char pad44[0x48 - 0x44];
	int dirty;
	int f4c;
	char pad50[0x74 - 0x50];
	short font;
	char pad76[0x78 - 0x76];
	int bild_offset;
	char* buf;
	union {
		char text[0x1c0 - 0x80];
		struct {
			char copy[0x40];
			int len;
		} edit;
		struct {
			int f80;
			int f84;
			unsigned char f88;
			char pad89[0x90 - 0x89];
			int f90;
		} num;
	} u;
	int flags;
	char pad1c4[0x1e0 - 0x1c4];
	int target;
	char pad1e4[0x2ec - 0x1e4];
} GuiEnt;

extern char d2_RunMsgBoxActiveLock;
extern char* d2_CurrentWindow;
extern GuiEnt* d2_Controls;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(short x, short y, char* name);
int io_AppendText(char* format_selector, ...);
void d2_CenterDialogWindows(int k);
int d2_CreateRadioGroup(int n, ...);
void d2_AddToRadioGroup(int g, int id);
void d2_SelectRadioGroup(int g, int sel);
int d2_SetForm(int k, int i);
int d2_AddWindowValueGauge(
	int x,
	int y,
	int barLength,
	int value,
	int maxValue,
	int resourceId,
	int flags,
	int windowId
);
int main_RunFrameLoop(int handler_fn, unsigned int flags);
void d2_UpdateRadioGroup(int groupIndex);
void d2_BringFormToFront(int k);
void d2_SetElementValue(int id, ...);
void d2_ClearRadioGroup(int i);
void d2_DestroyForm(int index);

/* Modal message box: flags pick the layout, 0x80 adds a progress slider,
 * 0x40 brings the form forward each frame, 4 closes after 500 ticks. */
/* ADDRESS: GOLD 0x005216d0 */
/* ADDRESS: GOLDDE 0x005216a0 */
int d2_RunMessageBox(int parent, int flags)
{
	int style;
	int n;
	int h;
	unsigned int saved;
	int dlg;
	int list;
	int i;
	int id;

	saved = gm_GameTicks;
	h = -1;
	n = 0;
	if (d2_RunMsgBoxActiveLock != 0) {
		return 0;
	}
	style = main_LoopFlags & ~0x38;
	if (flags & 2) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		style = 0x717c6;
	}
	io_AppendText((char*) (parent));
	d2_CenterDialogWindows(dlg);
	d2_RunMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < ((GuiWin*) d2_CurrentWindow)->count; i++) {
		id = ((GuiWin*) d2_CurrentWindow)->list[i];
		if (d2_Controls[id].kind != 0x40) {
			d2_AddToRadioGroup(list, id);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(dlg, 0);
	if (flags & 0x80) {
		h = d2_AddWindowValueGauge(
			0x1c,
			((GuiWin*) d2_CurrentWindow)->height - 0x20,
			((GuiWin*) d2_CurrentWindow)->width - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop((int) d2_RunMessageBox, style) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(dlg);
		}
		if (d2_DialogButtonAction != 0) {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				n = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			n = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((flags & 0x80) && h != -1) {
			d2_SetElementValue(h, 0, 0x1f4, gm_GameTicks - saved);
		}
		if (flags & 4) {
			if ((unsigned int) gm_GameTicks > saved + 0x1f4u) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_RunMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return n;
}
#else
typedef struct Ctl {
	char pad0[0x20];
	int f20;
	char pad24[0x2d0];
} Ctl;
/* SIZE 0x2f4 */

typedef struct Screen {
	char pad0[0xc];
	int xc;
	int x10;
	char pad14[0x14];
	int* ids;
	int count;
} Screen;
/* SIZE 0x30 */

extern char d2_RunMsgBoxActiveLock;
extern Screen* d2_CurrentWindow;
extern char* d2_Controls;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CenterDialogWindows(int);
int d2_CreateRadioGroup(int n, ...);
void d2_AddToRadioGroup(int, int);
void d2_SelectRadioGroup(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int main_RunFrameLoop(void*, int);
void d2_UpdateRadioGroup(int);
void d2_BringFormToFront(int);
void d2_SetElementValue(int, int, int, int);
void d2_ClearRadioGroup(int);
void d2_DestroyForm(int);

/* Modal message box: flags pick the layout (2, 0x10, 0x20), 8 the wait
 * value, 0x80 a progress bar, 4 closes after 0x1f4 ticks of g_6b7fac,
 * 0x40 calls d2_BringFormToFront each frame. Returns the 1/0 close code. */
/* ADDRESS: GOLDTL 0x00526660 */
/* ADDRESS: GOLDDETL 0x0050f920 */
int d2_RunMessageBox(int parent, int flags)
{
	int style;
	int n;
	int h;
	unsigned int saved;
	int dlg;
	int list;
	int i;
	int id;

	saved = gm_GameTicks;
	h = -1;
	n = 0;
	if (d2_RunMsgBoxActiveLock != 0) {
		return 0;
	}
	style = main_LoopFlags & ~0x38;
	if (flags & 2) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_Autosize");
	}
	else if (flags & 0x10) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_BIG");
	}
	else if (flags & 0x20) {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox_VERY_BIG");
	}
	else {
		dlg = d2_LoadForm(0, 0, "misc\\Messagebox");
	}
	if (flags & 8) {
		style = 0x717c6;
	}
	io_AppendText((char*) (parent));
	d2_CenterDialogWindows(dlg);
	d2_RunMsgBoxActiveLock = 1;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < d2_CurrentWindow->count; i++) {
		id = d2_CurrentWindow->ids[i];
		if (*(int*) (d2_Controls + id * 756 + 0x20) != 0x40) {
			d2_AddToRadioGroup(list, id);
		}
	}
	d2_SelectRadioGroup(list, 0);
	d2_SetForm(dlg, 0);
	if (flags & 0x80) {
		h = d2_AddWindowValueGauge(
			0x1c,
			d2_CurrentWindow->x10 - 0x20,
			d2_CurrentWindow->xc - 0x40,
			0,
			0x1f4,
			0x83,
			0x42,
			d2_CurrentWindowId
		);
	}
	while (main_RunFrameLoop((void*) d2_RunMessageBox, style) != 0) {
		d2_UpdateRadioGroup(list);
		if (flags & 0x40) {
			d2_BringFormToFront(dlg);
		}
		if (d2_DialogButtonAction != 2) {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				n = 0;
			}
		}
		else {
			d2_DialogCloseRequested = 1;
			n = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if ((flags & 0x80) && h != -1) {
			d2_SetElementValue(h, 0, 0x1f4, gm_GameTicks - saved);
		}
		if (flags & 4) {
			if ((unsigned int) gm_GameTicks > saved + 0x1f4u) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_RunMsgBoxActiveLock = 0;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return n;
}
#endif
