typedef struct {
	int x0;
	int x4;
	int x8;
} Ent;
/* SIZE 0xc */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_ShowModalMessageBox(int, int);
int d2_RunAmtsbewerbungDialog(ENTITY_RECORD*, int);
int amt_RankAvailableOffices(ENTITY_RECORD*, int, Ent*, int*);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
int amt_SelectOfficeCandidates(ENTITY_RECORD*, int, Ent*);
void d2_SetForm(int, int);
int d2_ClearWindowChildren(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0058e520 */
/* ADDRESS: GOLDDE 0x005a0590 */
void d2_ShowOfficeApplicationDialog(void)
{
	int flag;
	int cnt;
	ENTITY_RECORD* p;
	int prev;
	int btns[6];
	Ent list[6];
	int n;
	int dlg;
	int i;
	int sel;

	prev = -1;
	cnt = 0;
	flag = 1;
	p = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	if (p->mode < 2) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6659], 0);
		return;
	}
	if (p->role_flags[3] != 0) {
		d2_RunAmtsbewerbungDialog(p, p->role_flags[3]);
		d3_EndCameraAndUiMode();
		return;
	}
	if (amt_RankAvailableOffices(p, 6, list, &cnt) == 0) {
		if (cnt == 0) {
			d2_ShowModalMessageBox((int) txt_TextEntries[6658], 0);
		}
		else {
			d2_ShowModalMessageBox((int) txt_TextEntries[6662], 0);
		}
		return;
	}
	dlg = d2_LoadForm(0, 0, "locations\\rathaus\\amtsbewerbung");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = prev;
	do {
		n = amt_SelectOfficeCandidates(p, 6, list);
		if (n != prev) {
			flag = 1;
		}
		prev = n;
		if (flag != 0) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x1a01));
			for (i = 0; i < n; i++) {
				btns[i] = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1a04), list[i].x0 + 0x253));
			}
			for (i = n; i < 6; i++) {
				btns[i] = -1;
			}
			flag = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < n; i++) {
				if (btns[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (sel > -1 && sel < n) {
				if (d2_RunAmtsbewerbungDialog(p, list[sel].x0) == 1) {
					d2_ShowModalMessageBox((int) txt_TextEntries[6669], 0);
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowOfficeApplicationDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
