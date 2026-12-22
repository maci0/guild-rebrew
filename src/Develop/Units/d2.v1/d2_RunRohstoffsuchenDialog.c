#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char* lpGebaeudePROT;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int g_14b556c;
extern int main_LoopFlags;
extern int io_RightButtonReleased;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern char str_fmt_s[];
extern int d2_ObjektNameTable[];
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
	unsigned int ids[3];
	int counts[3];
	int handles[3];
	char text[256];
	unsigned char* p;
	char* ents;
	int* q;
	int h;
	int i;
	int j;
	int n;
	int menu;
	int sel;
	int count;
	int storage;
	int val;

	n = 2;
	sel = 0x227;
	ids[2] = sel;
	storage = gm_QueryEntities(*(unsigned int*) (gebaeude + 0x5d), n, 6, 0, 0x2a);
	ents = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *gebaeude];
	if (((char) (((BUILDING_PROTOTYPE*) ents)->category)) == 0x1f) {
		ids[0] = 0x293;
		ids[1] = 0x294;
		if ((unsigned char) ((char) (((BUILDING_PROTOTYPE*) ents)->level)) >= n) {
			ids[2] = 0x295;
			n = 3;
		}
	}
	else {
		ids[0] = 0x225;
		ids[1] = 0x226;
		if ((unsigned char) ((char) (((BUILDING_PROTOTYPE*) ents)->level)) >= 2) {
			ids[2] = sel;
			n = 3;
		}
	}
	if (d2_CheckOwnerBlocked((int) gebaeude)) {
		return;
	}
	for (i = 0; i < 3; i++) {
		counts[i] = 0;
	}
	h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
	if (h) {
		do {
			unsigned int action = *(unsigned short*) (h + 0xac);
			j = 0;
			do {
				if (action == *(unsigned int*) ((char*) ids + j)) {
					q = (int*) (h + 0x8c);
					i = 4;
					do {
						if (*q != -1) {
							(*(int*) ((char*) counts + j))++;
						}
						q++;
					} while (--i);
				}
				j += 4;
			} while (j < 0xc);
			h = he_fn_Handlung();
		} while (h);
	}
	menu = (int) d2_LoadForm(0, 0, "HANDEL\\HANDEL_SUCHEN");
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(menu, 3);
	if (((char) (((BUILDING_PROTOTYPE*) ents)->category)) == 0x1f) {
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
	count = 0;
	if (n > 0) {
		j = 0x19;
		do {
			h = d2_AddElementToWindow(i + 0x28, j, (int) ids[count] + 0xdf, d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[h].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[h].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_Controls)[h].value_1dc = 100;
			((D2_CONTROL_TL*) d2_Controls)[h].value_1e0 = 0x10;
			((D2_CONTROL_TL*) d2_Controls)[h].font = 0x54;
			d2_SetControlText(h, *(int*) ((char*) d2_ObjektNameTable + (int) ids[count] * 8));
			handles[count] = h;
			d2_SetElementEnabled(h, 1);
			count++;
			j += 0x50;
		} while (count < n);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid((int) gebaeude, storage);
	d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
	sel = main_RunFrameLoop((int) d2_RunRohstoffsuchenDialog, 0x677c7);
	while (sel) {
		d2_SyncWareProduktionSlotGrid((int) gebaeude, storage);
		d2_RefreshWorkshopInventoryGrids(menu, 1, 0, (int) gebaeude);
		for (i = 0; i < 3; i++) {
			counts[i] = 0;
		}
		h = he_StartHandlungSearch(2, 0, 0x8c, 3, *(unsigned int*) (gebaeude + 1));
		if (h) {
			do {
				unsigned int action = *(unsigned short*) (h + 0xac);
				j = 0;
				do {
					if (action == *(unsigned int*) ((char*) ids + j)) {
						q = (int*) (h + 0x8c);
						i = 4;
						do {
							if (*q != -1) {
								(*(int*) ((char*) counts + j))++;
							}
							q++;
						} while (--i);
					}
					j += 4;
				} while (j < 0xc);
				h = he_fn_Handlung();
			} while (h);
		}
		d2_SetForm(menu, 2);
		for (i = 0; i < n; i++) {
			d2_SetElementEnabled(handles[i], 1);
			if (((char) (((BUILDING_PROTOTYPE*) ents)->category)) == 0x1f) {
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
			d2_SetControlText(handles[i], text);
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
				req.owner = ((unsigned int*) gm_EntityIdField)[*(unsigned short*) (gebaeude + 0x27) * 0x87];
				req.self = *(unsigned int*) (gebaeude + 1);
				req.date0 = gm_GameTime;
				req.date1 = gm_GameTimeHour;
				req.date2 = gm_GameTimeSliceDword;
				req.date3 = gm_GameTimeTailWord;
				val = ids[sel];
				req.good = val;
				j = 0;
				for (p = (char*) gm_EntityIdField; (int) 0x85a0a4 > (int) p; p += 0x21c) {
					if (j >= 4) {
						break;
					}
					if (p[0x184]) {
						req.list[j] = *(unsigned int*) p;
						j++;
					}
				}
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
					d2_ShowModalMessageBox(g_14b556c, 4);
					sv_ClearObjectSelection();
				}
				goto next;
			}
		}
		else if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
	next:
		sel = main_RunFrameLoop((int) d2_RunRohstoffsuchenDialog, 0x677c7);
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_DestroyForm(menu);
	d3_EndCameraAndUiMode();
}
