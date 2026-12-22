extern char* txt_TextEntries[];
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/crime_description.h"
#include "Develop/client_types.h"

#include <string.h>

extern Rec2d_9a3800 cm_CrimeRecords[512];
extern char str_privillegien_Beweise_Details[];

extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;

int gs_CollectEvidenceIndicesForTarget(int targetId, int* outIndices, unsigned short holderSlot);
void d2_SortCrimeRecordsByKind(int n, Rec2d_9a3800* arr);
int d2_LoadForm(short x, short y, char* name);
void d2_CenterTopLevelWindows(int k);
int d2_SetForm(int k, int i);
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
int io_AppendText(char* format_selector, ...);
void d2_ShowTxtLeftAligned(int text_address, int left_x, int y, unsigned short width, int font_id);
int gm_GetLawEntry(int idx, void* dst);
int d2_AddElementToWindow(short x, short y, int image, int window);
int gm_CheckPrivilege(int index, char* a2, int a3);
int d2_GetWindowListItem(int group, int item, int index);
void d2_SetElementEnabledVisibility(int idx, int flag);
int gs_StartCourtTrial(char* ent, char* other, int count, int flag);
int main_RunFrameLoop(void* handler_fn, unsigned int flags);
void d2_FreeWindowSlot(int index);

#if defined(REBREW_GOLD)
#define g_14aa314 ((CRIME_DESCRIPTION_VIEW*) ((char*) txt_TextEntries + 0x4ff4))
#define str_privillegien_Beweise_Details "privillegien\\Beweise_Details"
#endif
/* ADDRESS: GOLD 0x005cdce0 */
/* ADDRESS: GOLDDE 0x005cdb90 */
int d2_RunBeweiseDetailsTrialDialog(char* actor, char* target)
{
	unsigned short* entity = (unsigned short*) actor;
	unsigned short* other = (unsigned short*) target;
	int flag;
	int sel;
	int n;
	int dlg;
	unsigned char law[36];
	int list[32];
	int q[0x88];
	Rec2d_9a3800 rows[32];
	int i;
	int k;
	int w;

	flag = 0;
	sel = -1;
	if (*other == 0xffff) {
		return 0;
	}
	n = gs_CollectEvidenceIndicesForTarget(*(int*) (other + 2), list, *entity);
	if (n < 1) {
		return 0x60;
	}
	for (i = 0; i < n; i++) {
		rows[i] = cm_CrimeRecords[list[i]];
		flag |= (rows[i].x25 == 1);
	}
	if (entity == other) {
		flag = 0;
	}
	d2_SortCrimeRecordsByKind(n, rows);
	dlg = d2_LoadForm(0, 0, str_privillegien_Beweise_Details);
	d2_CenterTopLevelWindows(dlg);
	d2_SetForm(dlg, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dlg, 4);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1742), *other);
	d2_SetForm(dlg, 2);
	for (k = 0; k < n; k++) {
		d2_ShowTxtLeftAligned(g_14aa314[rows[k].x1c].name, 10, k * 0x28 + 10, 0x13b, 0x55);
		if (gm_GetLawEntry(rows[k].x1c, law) != 0 && *(int*) (law + 12) != 0) {
			for (i = 0; i < *(int*) (law + 12); i++) {
				d2_AddElementToWindow(i * 0x10 + 0x154, k * 0x28 + 10, 0x526, d2_CurrentWindowId);
			}
		}
	}
	memset(q, 0, sizeof(q));
	q[0] = 1;
	d2_SetForm(dlg, 3);
	if (gm_CheckPrivilege(0x16, other, q) & 2) {
		io_AppendText((char*) (0x174a));
	}
	else {
		sel = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1745)));
		if (flag == 0) {
			d2_SetElementEnabledVisibility(sel, 0);
		}
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == sel) {
				gs_StartCourtTrial(entity, other, n, 0);
				d2_DialogCloseRequested = 3;
			}
		}
	} while (main_RunFrameLoop(d2_RunBeweiseDetailsTrialDialog, 0x657c7) != 0);
	d2_FreeWindowSlot(dlg);
	return 0;
}
#else
#include <string.h>
#pragma intrinsic(memset)

typedef struct {
	int name;
	int pad[4];
} D2_TRIAL_CRIME_KIND;

#include "Develop/client_types.h"
extern char str_privillegien_Beweise_Details[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern Rec2d_9a3800 cm_CrimeRecords[512];
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/crime_description.h"

int gs_CollectEvidenceIndicesForTarget(int, int*, unsigned short);
void d2_SortCrimeRecordsByKind(int n, Rec2d_9a3800* arr);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
void d2_ShowWrappedText(int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
int d2_AddElementToWindow(int x, int y, int id, int win);
int gm_CheckPrivilege(int, unsigned short*, int*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementEnabled(int, int);
int gs_StartCourtTrial(unsigned short*, unsigned short*, int, int);

#if defined(REBREW_GOLD)
#define g_14aa314 ((CRIME_DESCRIPTION_VIEW*) 0x143f1b4)
#define str_privillegien_Beweise_Details "privillegien\\Beweise_Details"
#endif

/* ADDRESS: GOLDTL 0x005d9f70 */
/* ADDRESS: GOLDDETL 0x005bb7d0 */
int d2_RunBeweiseDetailsTrialDialog(char* actor, char* target)
{
	unsigned short* entity = (unsigned short*) actor;
	unsigned short* other = (unsigned short*) target;
	int flag;
	int sel;
	int n;
	int dlg;
	GM_LAW_ENTRY st;
	int list[32];
	int q[0x88];
	Rec2d_9a3800 rows[32];
	int i;
	int k;
	int w;

	flag = 0;
	sel = -1;
	if (*other == 0xffff) {
		return 0;
	}
	n = gs_CollectEvidenceIndicesForTarget(*(int*) (other + 2), list, *entity);
	if (n < 1) {
		return 0x60;
	}
	for (i = 0; i < n; i++) {
		rows[i] = cm_CrimeRecords[list[i]];
		flag |= (rows[i].x25 == 1);
	}
	if (entity == other) {
		flag = 0;
	}
	d2_SortCrimeRecordsByKind(n, rows);
	dlg = d2_LoadForm(0, 0, str_privillegien_Beweise_Details);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dlg, 4);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1742), *other);
	d2_SetForm(dlg, 2);
	for (k = 0; k < n; k++) {
		d2_ShowWrappedText(g_14aa314[rows[k].x1c].name, 10, k * 0x28 + 10, 0x13b, 0x55);
		if (gm_GetLawEntry(rows[k].x1c, &st) != 0 && st.severity != 0) {
			for (i = 0; i < st.severity; i++) {
				d2_AddElementToWindow(i * 0x10 + 0x154, k * 0x28 + 10, 0x526, d2_CurrentWindowId);
			}
		}
	}
	memset(q, 0, sizeof(q));
	q[0] = 1;
	d2_SetForm(dlg, 3);
	if (gm_CheckPrivilege(0x16, other, q) & 2) {
		io_AppendText((char*) (0x174a));
	}
	else {
		sel = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1745)));
		if (flag == 0) {
			d2_SetElementEnabled(sel, 0);
		}
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == sel) {
				gs_StartCourtTrial(entity, other, n, 0);
				d2_DialogCloseRequested = 3;
			}
		}
	} while (main_RunFrameLoop(d2_RunBeweiseDetailsTrialDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}
#endif
