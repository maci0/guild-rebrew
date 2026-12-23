#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */

/* clang-format off */
#include <stdio.h>

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

typedef struct {
	int x0;
	int x4;
	char pad8[8];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	int x30;
	int x34;
} Rec38;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddWindowScrollButtons(int, int, int, int, int);
int gm_CollectEntityCrimesByGroup(int*, int*, int*, unsigned short);
char* gm_LookupEntityRecordById(int);
void d2_BuildPersonStatusDesc(Rec38*);
int d2_DrawPersonCard(int, int, int, int, Rec38*, int);
void d2_CreateRightAlignedText(char*, int, int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_ShowBeweiseDetails(unsigned short*, unsigned short*);
void d2_DestroyForm(int);
/* ADDRESS: GOLD 0x005b46e0 */
void d2_RunOwnBeweiseSichtenDialog(void)
{
	int ids[32];
	int v11[32];
	int v10[32];
	Rec38 recs[32];
	char buf[64];
	char* ent;
	char* p;
	Rec38* rec;
	int dlg;
	int i;
	int n;
	int count;
	int selected;
	int y;
	int h2;

	ent = (char*) &gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c;
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Sichten");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x173f));
	d2_SetForm(dlg, 2);
	h2 = d2_CurrentWindowId;
	d2_SetForm(dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, h2, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, v11, v10, ((ENTITY_SLOT*) ent)->entity_index.u16);
	count = 0;
	for (i = 0; i < n; i++) {
		p = gm_LookupEntityRecordById(ids[i]);
		if (p != 0) {

			recs[count].x0 = (int) p;
			recs[count].x2c = v10[i];
			recs[count].x34 = v11[i];
			d2_BuildPersonStatusDesc(&recs[count]);
			recs[count].x30 = 1;
			count++;
		}
	}
	d2_SetForm(dlg, 2);
	if (count != 0) {

		for (i = 0; i < count; i++) {
			rec = &recs[i];
			y = 10 + i * 0x69;
			io_FormatTextBuffer(buf, "%i (%i) %s", rec->x2c, rec->x34, (rec->x2c != 1) + 0x1748);
			rec->x10 = 0x32;
			rec->x14 = y;
			d2_DrawPersonCard(0x32, y, d2_CurrentWindowId, 0x56, rec, 1);
			d2_CreateRightAlignedText(
				buf,
				d2_Windows[d2_CurrentWindowId].width - 0xf,
				y + 0x2d,
				200,
				0x55
			);
		}
	}
	else {
		io_AppendText((char*) (0x1741), gm_LocalPlayerSlot);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			selected = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == recs[i].x4) {
					selected = i;
					break;
				}
			}
			if (selected > -1) {
				d2_ShowBeweiseDetails(
					(unsigned short*) ((char*) &gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c),
					(unsigned short*) recs[selected].x0
				);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunOwnBeweiseSichtenDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char d2_WindowMetricsView[];

/* clang-format off */
#include <stdio.h>

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

typedef struct {
	int x0;
	int x4;
	char pad8[8];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	int x30;
	int x34;
} Rec38;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddWindowScrollButtons(int, int, int, int, int);
int gm_CollectEntityCrimesByGroup(int*, int*, int*, unsigned short);
char* gm_LookupEntityRecordById(int);
void d2_BuildPersonStatusDesc(Rec38*);
int d2_DrawPersonCard(int, int, int, int, Rec38*, int);
void d2_CreateRightAlignedText(char*, int, int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void d2_ShowBeweiseDetails(unsigned short*, unsigned short*);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005c0020 */
/* ADDRESS: GOLDDE 0x005b4590 */
/* ADDRESS: GOLDDETL 0x005a2460 */
void d2_RunOwnBeweiseSichtenDialog(char* unused)
{
	int ids[32];
	int v11[32];
	int v10[32];
	Rec38 recs[32];
	char buf[64];
	char* ent;
	char* p;
	Rec38* rec;
	int dlg;
	int i;
	int n;
	int count;
	int selected;
	int y;
	int h2;

	ent = (char*) &gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c;
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Sichten");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x173f));
	d2_SetForm(dlg, 2);
	h2 = d2_CurrentWindowId;
	d2_SetForm(dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, h2, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, v11, v10, ((ENTITY_SLOT*) ent)->entity_index.u16);
	count = 0;
	for (i = 0; i < n; i++) {
		p = gm_LookupEntityRecordById(ids[i]);
		if (p != 0) {

			recs[count].x0 = (int) p;
			recs[count].x2c = v10[i];
			recs[count].x34 = v11[i];
			d2_BuildPersonStatusDesc(&recs[count]);
			recs[count].x30 = 1;
			count++;
		}
	}
	d2_SetForm(dlg, 2);
	if (count != 0) {

		for (i = 0; i < count; i++) {
			rec = &recs[i];
			y = 10 + i * 0x69;
			sprintf(buf, "%i (%i) %s", rec->x2c, rec->x34, (rec->x2c != 1) + 0x1748);
			rec->x10 = 0x32;
			rec->x14 = y;
			d2_DrawPersonCard(0x32, y, d2_CurrentWindowId, 0x56, rec, 1);
			d2_CreateRightAlignedText(
				buf,
				*(int*) ((int) &d2_WindowMetricsView + d2_CurrentWindowId * 0x3cc) - 0xf,
				y + 0x2d,
				200,
				0x55
			);
		}
	}
	else {
		io_AppendText((char*) (0x1741), gm_LocalPlayerSlot);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			selected = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == recs[i].x4) {
					selected = i;
					break;
				}
			}
			if (selected > -1) {
				d2_ShowBeweiseDetails(
					(unsigned short*) ((char*) &gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c),
					(unsigned short*) recs[selected].x0
				);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunOwnBeweiseSichtenDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#endif
