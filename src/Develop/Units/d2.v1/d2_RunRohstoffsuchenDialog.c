#ifdef REBREW_GOLD
/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

extern char* g_entity_type_table;
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */
#ifndef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif
extern int gm_GameTimeHour;

int gm_QueryEntities(int, int, int, int, int);
int d2_CheckOwnerBlocked(int);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(int, ...);
void d2_InitPlayerBar(int, int);
void d2_ResetBuildingUiSlots(void);
int d2_AddElementToWindow(short, short, int, int);
void d2_SetControlText(int, int);
void d2_SetOverlayAnimation(int, int);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
void d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int main_RunFrameLoop(int, int);
void io_FormatTextBuffer(void*, int, ...);
int cm_SendCopyEntityData(void*);
void d2_ShowModalMessageBox(int, int);

/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char kind; /* +0x04 */
	char pad5[3];
	unsigned int owner; /* +0x08 */
	unsigned int self;  /* +0x0c */
	char pad10[0x18];
	int date0;            /* +0x28 */
	int date1;            /* +0x2c */
	int date2;            /* +0x30 */
	unsigned short date3; /* +0x34 */
	unsigned char flag;   /* +0x36 */
	char pad37;
	unsigned int list[4]; /* +0x38 */
	char pad48[0x10];
	unsigned short good; /* +0x58 */
	char pad5a[0x9e];
} RAW_MAT_SEARCH_REQ;

/* ADDRESS: GOLD 0x00585030 */
/* ADDRESS: GOLDDE 0x00584d70 */
void d2_RunRohstoffsuchenDialog(unsigned char* gebaeude)
{
	RAW_MAT_SEARCH_REQ req;
	int ids[3] = {0x225, 0x226, 0x227};
	int counts[3];
	int handles[3];
	char text[256];
	unsigned char* p;
	BUILDING_PROTOTYPE* ents;
	int* q;
	int h;
	int i;
	int j;
	int n;
	int menu;
	int sel;
	int count;
	int storage;

	storage = gm_QueryEntities(*(unsigned int*) (gebaeude + 0x5d), 2, 6, 0, 0x2a);
	ents = &((BUILDING_PROTOTYPE*) g_entity_type_table)[(unsigned int) *gebaeude];
	if (ents->category == 0x1f) {
		ids[0] = 0x293;
		ids[1] = 0x294;
		n = 2;
		if (ents->level >= 2) {
			ids[2] = 0x295;
			n = 3;
		}
	}
	else {
		ids[0] = 0x225;
		ids[1] = 0x226;
		n = 2;
		if (ents->level >= 2) {
			ids[2] = 0x227;
			n = 3;
		}
	}
	if (d2_CheckOwnerBlocked((int) gebaeude)) {
		return;
	}
	memset(counts, 0, sizeof(counts));
	h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
	while (h) {
		int action = *(unsigned short*) (h + 0xac);
		j = 0;
		do {
			if (action == *(int*) ((char*) ids + j)) {
				q = (int*) (h + 0x8c);
				for (i = 4; i != 0; i--) {
					if (*q != -1) {
						(*(int*) ((char*) counts + j))++;
					}
					q++;
				}
			}
			j += 4;
		} while (j < 0xc);
		h = he_fn_Handlung();
	}
	menu = d2_LoadForm(0, 0, "HANDEL\\HANDEL_SUCHEN");
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(menu, 3);
	if (ents->category == 0x1f) {
		io_AppendText(0x421e);
	}
	else {
		io_AppendText(0x4128);
	}
	d2_InitPlayerBar((int) gebaeude, 0);
	d2_ResetBuildingUiSlots();
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 2);
	i = d2_Windows[d2_CurrentWindowId].width / 2 - 0xa8;
	for (count = 0; count < n; count++) {
		h = d2_AddElementToWindow((i + 0x28), (count * 0x50 + 0x19), ids[count] + 0xdf, d2_CurrentWindowId);
		((D2_CONTROL_GOLD*) d2_Controls)[h].value_04c = 1;
		((D2_CONTROL_GOLD*) d2_Controls)[h].flags_1c0 = 3;
		((D2_CONTROL_GOLD*) d2_Controls)[h].value_1cc = 100;
		((D2_CONTROL_GOLD*) d2_Controls)[h].value_1d0 = 0x10;
		((D2_CONTROL_GOLD*) d2_Controls)[h].font = 0x54;
		d2_SetControlText(h, *(int*) (((int) txt_TextEntries + 0x26a0) + ids[count] * 8));
		handles[count] = h;
		d2_SetElementEnabled(h, 1);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid((char*) gebaeude, (char*) storage);
	d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
	while (main_RunFrameLoop((int) d2_RunRohstoffsuchenDialog, 0x677c7)) {
		d2_SyncWareProduktionSlotGrid((char*) gebaeude, (char*) storage);
		d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
		memset(counts, 0, sizeof(counts));
		h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
		while (h) {
			int action = *(unsigned short*) (h + 0xac);
			j = 0;
			do {
				if (action == *(int*) ((char*) ids + j)) {
					q = (int*) (h + 0x8c);
					for (i = 4; i != 0; i--) {
						if (*q != -1) {
							(*(int*) ((char*) counts + j))++;
						}
						q++;
					}
				}
				j += 4;
			} while (j < 0xc);
			h = he_fn_Handlung();
		}
		d2_SetForm(menu, 2);
		for (i = 0; i < n; i++) {
			d2_SetElementEnabled(handles[i], 1);
			if (ents->category == 0x1f) {
				if (counts[i] == 1) {
					io_FormatTextBuffer(text, 0x421f, 0x22d, ids[i] * 2 + 0x9a8);
				}
				else if (counts[i] > 1) {
					io_FormatTextBuffer(text, 0x4220, counts[i], 0x22d, ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(text, (int) str_fmt_s, ids[i] * 2 + 0x9a8);
				}
			}
			else {
				if (counts[i] == 1) {
					io_FormatTextBuffer(text, 0x4129, 0x228, ids[i] * 2 + 0x9a8);
				}
				else if (counts[i] > 1) {
					io_FormatTextBuffer(text, 0x412a, counts[i], 0x228, ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(text, (int) str_fmt_s, ids[i] * 2 + 0x9a8);
				}
			}
			d2_SetControlText(handles[i], (int) text);
		}
		if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < n; i++) {
				if (handles[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (sel != -1) {
				memset(&req, 0, sizeof(req));
				req.kind = 0x8c;
				req.flag = 1;
				req.owner = *(unsigned int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c + gm_EntityIdField);
				req.self = *(unsigned int*) (gebaeude + 1);
				req.date0 = gm_CurrentYear;
				req.date1 = gm_GameTimeHour;
				req.date2 = gm_GameTimeSliceDword;
				req.date3 = gm_GameTimeTailWord;
				req.good = ids[sel];
				j = 0;
				p = (unsigned char*) gm_EntityIdField;
				do {
					if (j >= 4) {
						break;
					}
					if (p[0x184]) {
						req.list[j] = *(unsigned int*) p;
						j++;
					}
					p += 0x21c;
				} while ((int) p < (int) gm_EntityIdField + 0x65400);
				for (i = j; i < 4; i += 2) {
					req.list[i] = 0xffffffff;
				}
				if (j) {
					h = cm_SendCopyEntityData(&req);
					if (h != -1) {
						while (1) {
							if (cm_GetCommandStatus(h)) {
								break;
							}
							main_RunFrameLoop(0, 0x20007);
						}
					}
					main_LoopFlags = 0x677c7;
					sv_ClearObjectSelection();
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[TXT_NO_WORKER_SELECTED], 4);
					sv_ClearObjectSelection();
				}
			}
		}
		else if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_DestroyForm(menu);
	d3_EndCameraAndUiMode();
}
#else
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char* lpGebaeudePROT;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/Units/vfs/txt_text_ids.h"
extern int main_LoopFlags;
extern int io_RightButtonReleased;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern char str_fmt_s[];
extern int d2_WindowMetricsView[1];
extern char gm_EntityIdField[];
extern int gm_GameTime;
int gm_QueryEntities(int, int, ...);
int d2_CheckOwnerBlocked(int);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
void* d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_DrawPanelFrame(int, int, int);
int io_AppendText(char*, ...);
void d2_InitPlayerBar(int, int);
void d2_ResetBuildingUiSlots(void);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetControlText(int, int);
void d2_SetElementEnabled(int, int);
void d2_SetOverlayAnimation(int, int);
void d2_SyncWareProduktionSlotGrid(int, int);
void d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int main_RunFrameLoop(int, int);
void io_FormatTextBuffer(void*, int, ...);
int cm_SendCopyEntityData(void*);
void sv_ClearObjectSelection(void);
void d2_ShowModalMessageBox(int, int);
void d2_DestroyForm(int);

/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char kind; /* +0x04 */
	char pad5[3];
	unsigned int owner; /* +0x08 */
	unsigned int self;  /* +0x0c */
	char pad10[0x18];
	int date0;            /* +0x28 */
	int date1;            /* +0x2c */
	int date2;            /* +0x30 */
	unsigned short date3; /* +0x34 */
	unsigned char flag;   /* +0x36 */
	char pad37;
	unsigned int list[4]; /* +0x38 */
	char pad48[0x10];
	unsigned short good; /* +0x58 */
	char pad5a[0x9e];
} RAW_MAT_SEARCH_REQ;

/* ADDRESS: GOLDTL 0x0058d5f0 */
/* ADDRESS: GOLDDETL 0x005732b0 */
void d2_RunRohstoffsuchenDialog(unsigned char* gebaeude)
{
	RAW_MAT_SEARCH_REQ req;
	int ids[3] = {0x225, 0x226, 0x227};
	int counts[3];
	int handles[3];
	char text[256];
	unsigned char* p;
	BUILDING_PROTOTYPE* ents;
	int* q;
	int h;
	int i;
	int j;
	int n;
	int menu;
	int sel;
	int count;
	int storage;

	storage = gm_QueryEntities(*(unsigned int*) (gebaeude + 0x5d), 2, 6, 0, 0x2a);
	ents = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *gebaeude];
	if (ents->category == 0x1f) {
		ids[0] = 0x293;
		ids[1] = 0x294;
		n = 2;
		if (ents->level >= 2) {
			ids[2] = 0x295;
			n = 3;
		}
	}
	else {
		ids[0] = 0x225;
		ids[1] = 0x226;
		n = 2;
		if (ents->level >= 2) {
			ids[2] = 0x227;
			n = 3;
		}
	}
	if (d2_CheckOwnerBlocked((int) gebaeude)) {
		return;
	}
	memset(counts, 0, sizeof(counts));
	h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
	while (h) {
		int action = *(unsigned short*) (h + 0xac);
		j = 0;
		do {
			if (action == *(int*) ((char*) ids + j)) {
				q = (int*) (h + 0x8c);
				for (i = 4; i != 0; i--) {
					if (*q != -1) {
						(*(int*) ((char*) counts + j))++;
					}
					q++;
				}
			}
			j += 4;
		} while (j < 0xc);
		h = he_fn_Handlung();
	}
	menu = (int) d2_LoadForm(0, 0, "HANDEL\\HANDEL_SUCHEN");
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(menu, 3);
	if (ents->category == 0x1f) {
		io_AppendText((char*) (0x421e));
	}
	else {
		io_AppendText((char*) (0x4128));
	}
	d2_InitPlayerBar((int) gebaeude, 0);
	d2_ResetBuildingUiSlots();
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 2);
	i = d2_WindowMetricsView[d2_CurrentWindowId * 0xf3] / 2 - 0xa8;
	for (count = 0; count < n; count++) {
		h = d2_AddElementToWindow((i + 0x28), (count * 0x50 + 0x19), ids[count] + 0xdf, d2_CurrentWindowId);
		((D2_CONTROL_TL*) d2_Controls)[h].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[h].flags_1d0 = 3;
		((D2_CONTROL_TL*) d2_Controls)[h].value_1dc = 100;
		((D2_CONTROL_TL*) d2_Controls)[h].value_1e0 = 0x10;
		((D2_CONTROL_TL*) d2_Controls)[h].font = 0x54;
		d2_SetControlText(h, *(int*) ((char*) &txt_TextEntries[TXT_OBJEKT_NAMES] + ids[count] * 8));
		handles[count] = h;
		d2_SetElementEnabled(h, 1);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid((int) gebaeude, storage);
	d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
	while (main_RunFrameLoop((int) d2_RunRohstoffsuchenDialog, 0x677c7)) {
		d2_SyncWareProduktionSlotGrid((int) gebaeude, storage);
		d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
		memset(counts, 0, sizeof(counts));
		h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
		while (h) {
			int action = *(unsigned short*) (h + 0xac);
			j = 0;
			do {
				if (action == *(int*) ((char*) ids + j)) {
					q = (int*) (h + 0x8c);
					for (i = 4; i != 0; i--) {
						if (*q != -1) {
							(*(int*) ((char*) counts + j))++;
						}
						q++;
					}
				}
				j += 4;
			} while (j < 0xc);
			h = he_fn_Handlung();
		}
		d2_SetForm(menu, 2);
		for (i = 0; i < n; i++) {
			d2_SetElementEnabled(handles[i], 1);
			if (ents->category == 0x1f) {
				if (counts[i] == 1) {
					io_FormatTextBuffer(text, 0x421f, 0x22d, ids[i] * 2 + 0x9a8);
				}
				else if (counts[i] > 1) {
					io_FormatTextBuffer(text, 0x4220, counts[i], 0x22d, ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(text, (int) str_fmt_s, ids[i] * 2 + 0x9a8);
				}
			}
			else {
				if (counts[i] == 1) {
					io_FormatTextBuffer(text, 0x4129, 0x228, ids[i] * 2 + 0x9a8);
				}
				else if (counts[i] > 1) {
					io_FormatTextBuffer(text, 0x412a, counts[i], 0x228, ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(text, (int) str_fmt_s, ids[i] * 2 + 0x9a8);
				}
			}
			d2_SetControlText(handles[i], (int) text);
		}
		if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < n; i++) {
				if (handles[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (sel != -1) {
				memset(&req, 0, sizeof(req));
				req.kind = 0x8c;
				req.flag = 1;
				req.owner = *(unsigned int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c + gm_EntityIdField);
				req.self = *(unsigned int*) (gebaeude + 1);
				req.date0 = gm_GameTime;
				req.date1 = gm_GameTimeHour;
				req.date2 = gm_GameTimeSliceDword;
				req.date3 = gm_GameTimeTailWord;
				req.good = ids[sel];
				j = 0;
				p = (unsigned char*) gm_EntityIdField;
				do {
					if (j >= 4) {
						break;
					}
					if (p[0x184]) {
						req.list[j] = *(unsigned int*) p;
						j++;
					}
					p += 0x21c;
				} while ((int) p < (int) gm_EntityIdField + 0x65400);
				for (i = j; i < 4; i += 2) {
					req.list[i] = 0xffffffff;
				}
				if (j) {
					h = cm_SendCopyEntityData(&req);
					if (h != -1) {
						while (1) {
							if (cm_GetCommandStatus(h)) {
								break;
							}
							main_RunFrameLoop(0, 0x20007);
						}
					}
					main_LoopFlags = 0x677c7;
					sv_ClearObjectSelection();
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[16531], 4);
					sv_ClearObjectSelection();
				}
			}
		}
		else if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_DestroyForm(menu);
	d3_EndCameraAndUiMode();
}
#endif
