#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "d2_gui.h"
typedef unsigned short u16;
typedef unsigned int u32;
void* d2_LoadForm(int a, int b, char* c);
void d2_CenterDialogWindows(int a);
void d2_SetForm(int a, int b);
int io_AppendText(char*, ...);
void d2_SetOverlayAnimation(int a, int b);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_CloseWindow(int w);
int d2_DestroyElement(int id);
int d2_AddElementToWindow(int a, int b, int c, int d);
int d2_CreateChildWindow(int a, int b, int c, int d, int e, int f);
void d2_DestroyForm(int a);
extern char d2_Windows[];
void d2_RunBorrowerKrediteDialog(char* owner, int id);
#define BORROWER_WINDOW_STYLE ((int) (d2_Windows + 0x18))
#define BORROWER_DIALOG_FRAME ((void*) d2_RunBorrowerKrediteDialog)

/* ADDRESS: GOLDTL 0x005a4960 */
/* ADDRESS: GOLDDETL 0x00589670 */
void d2_RunBorrowerKrediteDialog(char* owner, int id)
{
	int slot[9][3];
	char* entries[9];
	int count;
	int cx;
	int cy;
	int acc;
	char* dlg;
	int idx;
	int i;
	char* cur;
	int esi;
	acc = 0;
	esi = 1;
	for (i = 0; i < 9; i++) {
		slot[i][0] = -1;
		slot[i][1] = -1;
		slot[i][2] = 0;
	}
	dlg = d2_LoadForm(0, 0, "locations\\geldleihe\\geldleihe_kreditaufnehmen");
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm((int) dlg, 0);
	idx = 972 * d2_CurrentWindowId;
	*(int*) (BORROWER_WINDOW_STYLE + 0x390 + idx) = 0xe;
	*(int*) (BORROWER_WINDOW_STYLE + 0x394 + idx) = 0x18;
	*(int*) (BORROWER_WINDOW_STYLE + 0x398 + idx) = 0x18;
	*(int*) (BORROWER_WINDOW_STYLE + 0x39c + idx) = 0xe;
	d2_SetForm((int) dlg, 1);
	io_AppendText((void*) 0x18d9);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(BORROWER_DIALOG_FRAME, 0x677c7)) {
		if (esi != acc) {
			for (i = 0; i < 9; i++) {
				if (slot[i][0] != -1) {
					d2_CloseWindow(slot[i][0]);
					d2_DestroyElement(slot[i][1]);
					slot[i][0] = -1;
					slot[i][1] = -1;
					slot[i][2] = acc;
				}
			}

			acc = 0;
			count = he_GetActiveKrediteByBorrower(id, owner, entries);
			cx = *(short*) (d2_FileObjTable + 0x269d8);
			cy = *(short*) (d2_FileObjTable + 0x269da);
			for (i = acc; i < count; i++) {
				d2_SetForm((int) dlg, 2);
				slot[i][1] = d2_AddElementToWindow(0, acc, 0x75a, d2_CurrentWindowId);
				slot[i][0] = d2_CreateChildWindow(0, acc, cx, cy, 0x110, d2_CurrentWindowId);
				slot[i][2] = (int) entries[i];
				idx = 972 * slot[i][0];
				*(int*) (BORROWER_WINDOW_STYLE + 0x274 + idx) = 0x56;
				*(int*) (BORROWER_WINDOW_STYLE + idx) = 0x10;
				io_AppendText((void*) 0x18e0, (void*) *(int*) (slot[i][2] + 0xb4));
				io_AppendText((void*) 0x18e1, (void*) (slot[i][2] + 0xc4));
				io_AppendText((void*) 0x18e2, (void*) *(int*) (slot[i][2] + 0xc0));
				acc += cy + 4;
			}
			acc = 0;
			esi = 0;
		}

		if (io_RightButtonReleased != acc) {
			d2_DialogCloseRequested = 1;
		}
	}

	d2_DestroyForm((int) dlg);
	d3_EndCameraAndUiMode();
}
