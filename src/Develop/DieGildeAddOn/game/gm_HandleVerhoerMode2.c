/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
/* clang-format on */

typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} Query;
/* SIZE 0x50 */

#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

char* gm_LookupEntityRecordById(int);
int amt_SendAction0x45(char*, char*, int);
void d2_ShowModalMessageBox(int, int);
unsigned short* d2_RunOfficeListDialog(int, Query*, int, char*, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_CheckActionBlocker(char*, int);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005bcc40 */
/* ADDRESS: GOLDDE 0x005cf020 */
int gm_HandleVerhoerMode2(char* e, char* o)
{
	Query q;
	int cancel;
	char* p;
	unsigned short* g;
	int dlg;
	int id;
	int ok;
	int h;
	int r;

	if (e[2] != 6) {
		if (*(int*) (e + 0x1c8) & 0x100) {
			return 0x20;
		}
		if (*(int*) (e + 0x194) < 4) {
			return 0x20;
		}
		p = gm_LookupEntityRecordById(*(int*) (o + 0x214));
		if (p == 0) {
			return 0x60;
		}
		if (p[0x166] == 0) {
			return 0x60;
		}
		amt_SendAction0x45(e, p, 2);
		return 0x10;
	}
	r = 2;
	memset(&q, 0, sizeof(q));
	if (*(int*) (e + 0x1c8) & 0x100) {
		d2_ShowModalMessageBox((int) txt_TextEntries[7392], 0);
		return 0x81;
	}
	q.x10 = 6;
	q.x4 = 0xc00;
	q.mask = gm_TargetPersonTypeMask;
	g = d2_RunOfficeListDialog(5, &q, (int) txt_TextEntries[7709], "", 0);
	if (g == 0) {
		return 2;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\verhoer");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1e1e), *g, 4);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok && d2_CheckActionBlocker(e, 4) != 0) {
				h = amt_SendAction0x45(e, (char*) g, 2);
				while (h != -1 && cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				r = 0x91;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) gm_HandleVerhoerMode2, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}
