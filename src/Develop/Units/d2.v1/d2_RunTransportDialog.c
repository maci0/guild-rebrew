/* clang-format off */
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */

/* SIZE 0x3cc */

typedef struct {
	char pad0[0xc];
	int slot;
	char pad10[0x2ac];
} Dlg;
/* SIZE 0x2bc */

typedef struct {
	char pad0[0x4c];
	int x4c;
	char pad50[0x10];
	int x60;
	char pad64[0x290];
} City;
/* SIZE 0x2f4 */

typedef struct {
	int x0;
	int a;
	int b;
	char padc[0x14];
} Pick;
/* SIZE 0x20 */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
extern Win_1015f40 d2_Windows[0x60];
extern D2_FORM_RECORD d2_Forms[];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_DrawPanelFrame(int, int, int);
int sprintf(char*, char*, ...);
void d2_SetBackgroundTexture(char*, int);
void d2_CreateButtonRow(int, int, Pick*, int, int, char*, char*);
void d2_SetSlotVisibility(int, int);
int gm_QueryEntities(int, int, int, int, int);
int io_AppendText(char*, ...);
void d2_ResetBuildingUiSlots(void);
void d2_SyncProduktionSlotGrid(char*, int);

/* Transport dialog: shows the export/import pick for building b and
 * redraws whenever the direction changes. */
void d2_RunTransportDialog(char* b)
{
	int grp;
	int a;
	int c;
	int shown;
	int t0;
	int h;
	int sel;
	double d;
	D2_WIN* slot;
	Pick pick;
	char buf[0x104];

	slot = 0;
	a = 0;
	c = 0;
	t0 = 0;
	grp = 0;
	if (b[0] != 'G') {
		return;
	}
	h = -1;
	sel = 1;
	shown = -1;
	while (main_RunFrameLoop(d2_RunTransportDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (sel != shown) {
			if (h != -1) {
				d2_DestroyForm(h);
			}
			h = d2_LoadForm(0, 0, "Handel\\Handel_Transport");
			d2_CenterDialogWindows(h);
			d2_SetForm(h, 0);
			d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x73f);
			slot = (D2_WIN*) &d2_Windows[((Dlg*) d2_Forms)[h].slot];
			sprintf(buf, "ief_Wappen%li", *(int*) (b + 0x65));
			d2_SetBackgroundTexture(buf, slot->pad0);
			slot->alpha = 0.0f;
			t0 = *(unsigned int*) &gm_GameTicks;
			d2_SetForm(h, 4);
			d2_CreateButtonRow(d2_CurrentWindowId, 0, &pick, 3, (int) txt_TextEntries[211], "Import", "Export");
			d2_SetSlotVisibility(pick.x0, 0);
			a = pick.a;
			c = pick.b;
			if (sel != 0) {
				grp = gm_QueryEntities(*(int*) (b + 0x5d), 2, 0, 0x1db, 6);
				if (grp == 0) {
					return;
				}
				d2_SetForm(h, 3);
				io_AppendText((char*) (0x1c47), gm_TownTable + *(int*) (b + 0x65) * 0x2f4);
			}
			else {
				grp = gm_QueryEntities(*(int*) (b + 0x5d), 2, 0, 0x1dc, 6);
				if (grp == 0) {
					return;
				}
				d2_SetForm(h, 3);
				io_AppendText((char*) (0x1c48), gm_TownTable + *(int*) (b + 0x65) * 0x2f4);
			}
			((D2_CONTROL_TL*) d2_Controls)[a].disabled = sel;
			((D2_CONTROL_TL*) d2_Controls)[a].value_060 = sel;
			((D2_CONTROL_TL*) d2_Controls)[c].disabled = sel == 0;
			((D2_CONTROL_TL*) d2_Controls)[c].value_060 = sel == 0;
			d2_ResetBuildingUiSlots();
			shown = sel;
		}
		d = (*(unsigned int*) &gm_GameTicks - t0) * 0.0013333333333333333;
		if (!(d < 0.25)) {
			d = 0.25;
		}
		slot->alpha = d;
		d2_SyncProduktionSlotGrid(b, grp);
		d2_DrawProduktionSlotGrid(h, 1, 0, (int) b, (short*) grp);
		if (d2_DialogButtonAction == 2) {
			if (d2_CurrentElementId == a) {
				sel = 1;
			}
			else if (d2_CurrentElementId == c) {
				sel = 0;
			}
		}
	}
	if (h != -1) {
		d2_DestroyForm(h);
	}
}
