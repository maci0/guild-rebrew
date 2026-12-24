/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include <string.h>
/* clang-format on */
#pragma intrinsic(memset)

/* Preserves declaration order required for the native instruction sequence. */
typedef struct {
	int pad[3];
	int count;
	int pad2[5];
} D2_ALT_TRIAL_LAW_STAT;

typedef struct {
	int name;
	int pad[4];
} D2_ALT_TRIAL_CRIME_KIND;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Rec2d_9a3800 cm_CrimeRecords[512];
#include "Develop/Units/vfs/txt_text_ids.h"
extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int io_RightButtonReleased;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern int d2_CurrentElementId;

int gs_CollectEvidenceIndicesForTarget(int, int*, unsigned short);
void d2_SortCrimeRecordsByKind(int n, Rec2d_9a3800* arr);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
void d2_ShowWrappedText(int, int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */
int d2_AddElementToWindow(int x, int y, int id, int win);
int gm_CheckPrivilege(int, unsigned short*, int*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementEnabled(int, int);
int gs_StartCourtTrial(unsigned short*, unsigned short*, int, int);

/* ADDRESS: GOLDTL 0x005da560 */
int d2_RunBeweiseDetailsAltTrialDialog(unsigned short* viewer, unsigned short* subject)
{
	int sel;
	int flag;
	int result;
	int dlg;
	int n;
	GM_LAW_ENTRY st;
	int list[32];
	int q[0x88];
	Rec2d_9a3800 rows[32];
	int i;
	int k;
	int w;

	result = 0x20;
	if (*subject == 0xffff) {
		return 0;
	}
	n = gs_CollectEvidenceIndicesForTarget(((ENTITY_SLOT*) subject)->entity_id.s32, list, *viewer);
	if (n < 1) {
		return 0;
	}
	flag = 0;
	for (i = 0; i < n; i++) {
		rows[i] = cm_CrimeRecords[list[i]];
		flag |= (rows[i].x25 == 1);
	}
	if (viewer == subject) {
		flag = 0;
	}
	d2_SortCrimeRecordsByKind(n, rows);
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Details");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dlg, 4);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1742), *subject);
	d2_SetForm(dlg, 2);
	for (k = 0; k < n; k++) {
		d2_ShowWrappedText(
			((D2_ALT_TRIAL_CRIME_KIND*) &txt_TextEntries[5117])[rows[k].x1c].name,
			10,
			k * 0x28 + 10,
			0x13b,
			0x55
		);
		if (gm_GetLawEntry(rows[k].x1c, &st) != 0 && st.severity != 0) {
			for (i = 0; i < st.severity; i++) {
				d2_AddElementToWindow(i * 0x10 + 0x154, k * 0x28 + 10, 0x526, d2_CurrentWindowId);
			}
		}
	}
	memset(q, 0, sizeof(q));

	q[0] = 1;
	d2_SetForm(dlg, 3);
	sel = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1745)));
	if ((gm_CheckPrivilege(0x16, subject, q) & 2) != 0 || flag == 0) {
		d2_SetElementEnabled(sel, 0);
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == sel) {
				result = gs_StartCourtTrial(viewer, subject, n, 1);
				d2_DialogCloseRequested = 3;
			}
		}
	} while (main_RunFrameLoop(d2_RunBeweiseDetailsAltTrialDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
