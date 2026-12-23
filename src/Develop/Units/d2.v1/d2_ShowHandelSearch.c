#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#ifdef REBREW_GOLD
#define SEARCH_ROW_Y (i * 0x50 + 0x19)
#else
#define SEARCH_ROW_Y dlg
#endif
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char* g_entity_type_table;
extern int io_RightButtonReleased;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/entity_record.h"
int gm_QueryEntities(int a, int b, ...);
int d2_CheckOwnerBlocked(void* obj);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, int b, int c, int d, int e);
HE_ACTION_RECORD* he_fn_Handlung(void);
int d2_LoadForm(D2_COORD a, D2_COORD b, char* name);
void d2_CenterDialogWindows(int dlg);
void d2_SetForm(int dlg, int flag);
void d2_DrawPanelFrame(int ctx, int a, int b);
int io_AppendText(char*, ...);
void d2_InitPlayerBar(void* obj, int flag);
void d2_ResetBuildingUiSlots(void);
int d2_AddElementToWindow(D2_COORD a, D2_COORD b, int c, int d);
void d2_SetControlText(int handle, char* name);
void d2_SetElementEnabled(int handle, int flag);
void d2_SyncWareProduktionSlotGrid(void* obj, int packet);
void d2_RefreshWorkshopInventoryGrids(int dlg, int a, int b, void* obj);
int main_RunFrameLoop(void* fn, int key);
void sv_ClearObjectSelection(void);
void d2_DestroyForm(int dlg);
int cm_SendCopyEntityData(char* msg);
void cm_GetCommandResult(int handle);
void io_FormatTextBuffer(char* buf, int id, ...);
void d2_ShowModalMessageBox(char* buf, int flag);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"
extern unsigned char g_entity_base[];
extern Win_1015f40 d2_Windows[0x60];
extern char* txt_TextEntries[];
extern char str_HANDEL_HANDEL_SUCHEN[21];
extern char gm_EntityIdField[];
extern char str_fmt_s[];
#define ADDR_679060 ((int) str_fmt_s)

/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char kind; /* +0x04 */
	char pad5[3];
	int owner; /* +0x08 */
	int self;  /* +0x0c */
	char pad10[0x18];
	int date0;          /* +0x28 */
	int date1;          /* +0x2c */
	int date2;          /* +0x30 */
	short date3;        /* +0x34 */
	unsigned char flag; /* +0x36 */
	char pad37;
	int list[6]; /* +0x38 */
	char pad50[8];
	unsigned char count; /* +0x58 */
	char pad59;
	unsigned short good; /* +0x5a */
	int extra;           /* +0x5c */
	char pad60[0x98];
} HANDEL_SEARCH_REQ;

#if defined(REBREW_GOLDDETL)
#define ADDR_14A79C0 ((int) txt_TextEntries + 0x26a0)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_85A0A4 ((int) g_entity_base + 0x4)
#define ADDR_14AB324 ((int) txt_TextEntries + 0x6004)
#define ADDR_774654 ((int) &d2_DialogCloseRequested)
#elif defined(REBREW_GOLD)
#define ADDR_14A79C0 ((int) txt_TextEntries + 0x26a0)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_85A0A4 ((int) g_entity_base + 0x4)
#define ADDR_14AB324 ((int) txt_TextEntries + 0x6004)
#define ADDR_774654 ((int) &d2_DialogCloseRequested)
#else
#define ADDR_14A79C0 ((int) txt_TextEntries + 0x26a0)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_85A0A4 ((int) g_entity_base + 0x4)
#define ADDR_14AB324 ((int) txt_TextEntries + 0x6004)
#define ADDR_774654 ((int) &d2_DialogCloseRequested)
#endif
/* ADDRESS: GOLDTL 0x0059e740 */
/* ADDRESS: GOLD 0x00595560 */
/* ADDRESS: GOLDDE 0x00595480 */
/* ADDRESS: GOLDDETL 0x005835c0 */
void d2_ShowHandelSearch(unsigned char* targetBuilding, unsigned char* a1)
{
	int _t848;
	int _t770;
	char _pad_20[4];
	int i;
	register int count;
	int ids[7];
	int y;
	int dlg;
	HANDEL_SEARCH_REQ pkt;
	int handles[3];
	char buf[0x100];
	int j;
	int k;
	int h;
	int savedDlg;
	unsigned char type;
	signed char kind;
	char* rec;
	int p;
	HE_ACTION_RECORD* entity;

	i = 2;
	ids[0] = 0x1c4;
	ids[1] = 0x1c5;
	ids[2] = 0x1c6;
	ids[6] = gm_QueryEntities(*(int*) (targetBuilding + 0x5d), i, 6, 0, 0x2a);
	type = *targetBuilding;
	rec = (char*) &((BUILDING_PROTOTYPE*) g_entity_type_table)[type];
	kind = *(unsigned char*) rec;
	if (kind == 0x20) {
		ids[0] = 0x2af;
		count = 1;
		if (*(unsigned char*) (rec + 0x247) >= 2) {
			ids[1] = 0x2b0;
			count = 2;
		}
	}
	else if (kind == 0x1f) {
		ids[0] = 0x293;
		ids[1] = 0x294;
		ids[2] = 0x295;
		count = 3;
	}
	else if (kind == 8) {
		count = i;
	}
	else {
		count = 3;
		if (*(unsigned char*) (rec + 0x247) < 2) {
			count = i;
		}
	}
	if (d2_CheckOwnerBlocked(targetBuilding) != 0) {
		if (0) {
		}
		return;
	}
	memset(ids + 3, 0, sizeof(int) * 3);
	entity = he_StartHandlungSearch(i, 0, 0x14, 3, *(int*) (targetBuilding + 1));
	if (entity != 0) {
		do {
			j = 0;
			while (j < 3) {
				if (*(unsigned short*) ((char*) entity + 0xae) == ids[j]) {
					ids[j + 3] += (*entity).f_ac.u8[0];
					break;
				}
				j++;
			}
			entity = he_fn_Handlung();
		} while (entity != 0);
	}
	dlg = d2_LoadForm(0, 0, str_HANDEL_HANDEL_SUCHEN);
	savedDlg = dlg;
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(dlg, 3);
	io_AppendText((char*) (0x17fe));
	d2_InitPlayerBar(targetBuilding, 0);
	d2_ResetBuildingUiSlots();
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, i);
	i = 0;
	y = ((D2_GUI_WINDOW*) (D2_WINDOW_SIZE * d2_CurrentWindowId + (int) d2_Windows))->width / 2 - 0xa8;
	if (count > 0) {
#ifndef REBREW_GOLD
		dlg = 0x19;
#endif
		do {
			h = d2_AddElementToWindow(y + 0x28, SEARCH_ROW_Y, ids[i] + 0xdf, d2_CurrentWindowId);
			((D2_GUI_CONTROL*) d2_Controls)[h].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[h].flags_1d0 = 3;
			((D2_GUI_CONTROL*) d2_Controls)[h].value_1dc = 100;
			((D2_GUI_CONTROL*) d2_Controls)[h].value_1e0 = 0x10;
			((D2_GUI_CONTROL*) d2_Controls)[h].font = 0x54;
			d2_SetControlText(h, (char*) *(int*) (ids[i] * 8 + ADDR_14A79C0));
			handles[i] = h;
			if (0) {
			}
			d2_SetElementEnabled(h, 1);
			(i)++;
#ifndef REBREW_GOLD
			dlg += 0x50;
#endif
		} while (i < count);
#ifndef REBREW_GOLD
		dlg = savedDlg;
#endif
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid(targetBuilding, ids[6]);
	d2_RefreshWorkshopInventoryGrids(dlg, 1, 0, targetBuilding);
	if (main_RunFrameLoop((void*) d2_ShowHandelSearch, 0x677c7) != 0) {
		do {
			d2_SyncWareProduktionSlotGrid(targetBuilding, ids[6]);
			d2_RefreshWorkshopInventoryGrids(dlg, 1, 0, targetBuilding);
			memset(ids + 3, 0, 3 * sizeof(int));
			entity = he_StartHandlungSearch(2, 0, 0x14, 3, *(int*) (targetBuilding + 1));
			while (entity) {
				for (j = 0; j < 3; j++) {
					if (*(unsigned short*) ((char*) entity + 0xae) == ids[j]) {
						ids[j + 3] += entity->f_ac.u8[0];
						break;
					}
				}
				entity = he_fn_Handlung();
			}
			d2_SetForm(dlg, 2);
			for (i = 0; i < count; (i)++) {
				d2_SetElementEnabled(handles[i], 1);
				if (ids[i + 3] == 1) {
					io_FormatTextBuffer(buf, 0x17ff, ids[i + 3], ids[i] * 2 + 0x9a8);
				}
				else if (ids[i + 3] > 1) {
					io_FormatTextBuffer(buf, 0x1800, ids[i + 3], ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(buf, (int) ADDR_679060, ids[i] * 2 + 0x9a8);
				}
				d2_SetControlText(handles[i], buf);
			}
			if (d2_DialogButtonAction != -1) {
				for (j = 0; !(j >= count); ++j) {
					if (handles[j] == d2_CurrentElementId) {
						if (j != -1) {
							memset(&pkt, 0, sizeof(pkt));
							pkt.kind = 0x14;
							pkt.flag = 1;
							pkt.owner =
								((ENTITY_RECORD*) ADDR_7F4CA0)[*(unsigned short*) (targetBuilding + 0x27)].entity_id;
							pkt.self = *(int*) (targetBuilding + 1);
							pkt.date0 = gm_GameTime;
							pkt.date1 = gm_GameTimeHour;
							pkt.date2 = gm_GameTimeSliceDword;
							pkt.date3 = gm_GameTimeTailWord;
							pkt.good = ids[j];
							pkt.extra = *(int*) (a1 + 2);
							j = 0;
							p = (int) gm_EntityIdField;
							do {
								if (j >= 6) {
									break;
								}
								else {
									if (*(char*) (p + 0x184) != 0) {
										pkt.list[j] = *(int*) p;
										j++;
									}
									p = p + 0x21c;
								}
							} while (p < ADDR_85A0A4);
							if (j < 6) {
								k = j;
								while (k < 6) {
									pkt.list[k] = -1;
									k++;
								}
							}
							pkt.count = j;
							if (j != 0) {
								d3snd_PlayWorkerOrderVoice();
								sv_ClearObjectSelection();
								h = cm_SendCopyEntityData((char*) &pkt);
								while (cm_GetCommandStatus(h) == 0) {
									main_RunFrameLoop(0, 0x20007);
								}
								cm_GetCommandResult(h);
							}
							else {
								d2_ShowModalMessageBox((char*) *(int*) ADDR_14AB324, 4);
							}
						}
						break;
					}
				}
			}
			else if (io_RightButtonReleased != 0) {
				*(int*) ADDR_774654 = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowHandelSearch, 0x677c7) != 0);
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
