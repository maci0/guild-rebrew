#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_production_rows.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
extern char d2_ProductionPanels[];
extern char* g_item_def_table;
extern int he_ActivePromptActorId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* sv_SelectedBuilding;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/entity_record.h"

void* memset(void*, int, unsigned int);
char* itoa(int, char*, int);
int d2_CheckOwnerBlocked(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
void d2_SetForm(int, int);
#include "Develop/Units/d2.v1/d2_form_window.h"
int d2_SetLabelText(int, char*);
int d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
void d2_InitPlayerBar(int, int);
void d3_EndCameraAndUiMode(void);
void d2_DrawPanelFrame(int, int, int);
void d2_ResetBuildingUiSlots(void);
char* gm_QueryEntities(int, int, int, ...);
int gm_GetMsgField(char*, char*);
int main_RunFrameLoop(void*, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void d2_RunProduktionDialog(int);
void d2_UpdateProduktionPanels(int, int, int, char*);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
void d2_RefreshWorkshopInventoryGrids(int, int, int, int);
void d3snd_PlayWorkerOrderVoice(void);
char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
int cm_SendCopyEntityData(char*);
int cm_GetCommandStatus(int);
char* cm_GetCommandResult(int);
char* gm_NextEntityQueryMatch(void);

typedef struct Msg59b {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int f08;
	int f0c;
	int f10;
	int f14;
	int f18;
	char pad1c[0xc];
	pos14_7f4c00 timestamp;
	unsigned char f36;
	char pad37[1];
	unsigned short f38;
	char pad3a[0x1e];
	int f58;
	int f5c;
	int f60;
	int f64;
	char pad68[0x90];
} Msg59b;

#if defined(REBREW_GOLD)
void d2_OpenPlayerBar(int, int);
#define PRODUCTION_FORM_PATH "Handel\\Handel_PRODUKTION"
#define D2_WIN_STRIDE 0x3c4
#define D2_WIN_MARGIN(k, off) (*(int*) (((int) d2_Windows + 0x398) + (k) + (off)))
#define D2_CTL_FONT(item) (((D2_CONTROL_GOLD*) d2_Controls)[(item)].font)
#define D2_CENTER_DLG d2_CenterTopLevelWindows
#define D2_INIT_PBAR d2_OpenPlayerBar
#define D2_DRAW_FRAME d2_DrawWindowFrame
#define D2_DESTROY_FORM d2_FreeWindowSlot
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x580500: addresses read from its body (D18) */
#define PRODUCTION_FORM_PATH "Handel\\Handel_PRODUKTION"
#else
#define PRODUCTION_FORM_PATH "Handel\\Handel_PRODUKTION"
#endif
#define D2_WIN_STRIDE 0x3cc
#define D2_WIN_MARGIN(k, off) (*(int*) &((D2_WIN*) ((char*) d2_Windows + (k)))->pad3a8[(off)])
#define D2_CTL_FONT(item) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(item)].font)))
#define D2_CENTER_DLG d2_CenterDialogWindows
#define D2_INIT_PBAR d2_InitPlayerBar
#define D2_DRAW_FRAME d2_DrawPanelFrame
#define D2_DESTROY_FORM d2_DestroyForm
#endif
int d2_ShowProductionDialog(char* building)
{
	Msg59b msg;
	char buf[4];
	char* e;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	int i;
	int panel_count;
	int has_selected_worker;
	int n;
	int k;
	int form_id;
	char* p2;
	OBJECT_INSTANCE* p1;
	char* p3;
	char* p;
	char* q;
	int v;
	int panel_window_id;

	if (d2_CheckOwnerBlocked((int) building) != 0) {
		return 0;
	}
	form_id = d2_LoadForm(0, 0, (char*) PRODUCTION_FORM_PATH);
	D2_CENTER_DLG(form_id);
	D2_INIT_PBAR((int) building, 0);
	d2_SetForm(form_id, 3);
	io_AppendText((char*) (0xc7));
	d2_ResetBuildingUiSlots();
	*(int*) d2_ProductionPanels = 0;
	panel_count = 1;
	d2_SetForm(form_id, 0);
	panel_window_id = d2_CurrentWindowId;
	k = panel_window_id * D2_WIN_STRIDE;
	D2_WIN_MARGIN(k, 0) = 0xe;
	D2_WIN_MARGIN(k, 4) = 0xe;
	D2_WIN_MARGIN(k, 8) = 0xe;
	D2_WIN_MARGIN(k, 12) = 0xe;
	D2_DRAW_FRAME(panel_window_id, 0x70b, 0x742);
	D2_WINDOW_SCROLLBAR(
		0x270,
		0x15e,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 2),
		0x78,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	D2_CTL_FONT(count_label_id) = 0x54;
	d2_SetOverlayAnimation(0, 0);
	do {
		d2_SetForm(form_id, 2);
		p1 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (p1 == 0) {
			return 0;
		}
		p2 = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (p2 == 0) {
			return 0;
		}
		p3 = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xfe);
		if (p3 == 0) {
			return 0;
		}
		if (d2_DialogButtonAction != -1) {
			if (he_ActivePromptActorId == form_id) {
				has_selected_worker = 0;
				q = (char*) PROD_WORKER_SELECTED;
				do {
					if ((int) q >= (int) PROD_WORKER_SELECTED_END) {
						break;
					}
					if (*(int*) (q - 0x10) == 0xffff) {
						break;
					}
					if (*(int*) q != 0) {
						has_selected_worker = 1;
					}
					q += 0x28;
				} while (has_selected_worker == 0);
				i = 0;
				if (panel_count > 0) {
					do {
						e = d2_ProductionPanels + i * 0x58;
						if (d2_CurrentElementId == *(int*) (d2_ProductionPanels + i * 0x58 + 0x34)) {
							if (has_selected_worker == 0) {
								q = (char*) PROD_WORKER_IDS;
								do {
									n = *(int*) q;
									if (n == 0xffff) {
										break;
									}
									if (i == 0) {
										p = *(char**) ((char*) gm_EntitySlotTable + n * 540 + 0x17c);
										if (p != 0 && *p == 9 && *(int*) (p + 0x10) == *(int*) (building + 1)) {
											*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 0;
										}
									}
									else {
										p = *(char**) ((char*) gm_EntitySlotTable + n * 540 + 0x17c);
										if (p != 0 && *p == 8 && *(int*) (p + 0x10) == *(int*) (building + 1) &&
											*(unsigned short*) (p + 0xac) == *(int*) e) {
											*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 1;
										}
									}
									q += 0x28;
								} while ((int) q < (int) PROD_WORKER_END);
							}
							else {
								if (i == 0) {
									d3snd_PlayWorkerOrderVoice();
									p = he_StartHandlungSearch(2, 0, 9, 3, *(int*) (building + 1));
									if (p == 0) {
										memset(&msg, 0, 0xf8);
										msg.f08 = ((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned) gm_LocalPlayerSlot]
													  .entity_id;
										msg.timestamp.a = gm_GameTime.a;
										msg.timestamp.c = gm_GameTimeSliceDword;
										msg.f10 = 0;
										msg.f14 = 0;
										msg.type = 9;
										msg.timestamp.b = gm_GameTimeHour;
										msg.f36 = 1;
										msg.f0c = *(int*) (building + 1);
										msg.f58 = *(int*) (building + 1);
										msg.f60 = ((OBJECT_INSTANCE*) p3)->entity_id.s32;
										msg.timestamp.d = (unsigned short) gm_GameTimeTailWord;
										msg.f5c = p1->entity_id.s32;
										k = cm_SendCopyEntityData((char*) &msg);
										e = (char*) cm_GetCommandStatus(k);
										while (e == 0) {
											main_RunFrameLoop(0, 0x20007);
											e = (char*) cm_GetCommandStatus(k);
										}
										p = cm_GetCommandResult(k);
									}
								}
								else {
									d3snd_PlayWorkerOrderVoice();
									p = he_StartHandlungSearch(2, 0, 8, 3, *(int*) (building + 1));
									while (p != 0) {
										v = *(unsigned short*) (p + 0xac);
										if (*(int*) e == v) {
											break;
										}
										p = he_fn_Handlung();
									}
									if (p == 0) {
										memset(&msg, 0, 0xf8);
										msg.timestamp.a = gm_GameTime.a;
										msg.timestamp.c = gm_GameTimeSliceDword;
										msg.type = 8;
										msg.f36 = 1;
										*(unsigned short*) &msg.f58 = *(int*) e;
										msg.f08 = ((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned) gm_LocalPlayerSlot]
													  .entity_id;
										msg.f10 = 0;
										msg.f14 = 0;
										msg.f0c = *(int*) (building + 1);
										msg.timestamp.b = gm_GameTimeHour;
										msg.timestamp.d = (unsigned short) gm_GameTimeTailWord;
										msg.f5c = *(int*) (building + 1);
										msg.f60 = ((OBJECT_INSTANCE*) p3)->entity_id.s32;
										k = cm_SendCopyEntityData((char*) &msg);
										e = (char*) cm_GetCommandStatus(k);
										while (e == 0) {
											main_RunFrameLoop(0, 0x20007);
											e = (char*) cm_GetCommandStatus(k);
										}
										p = cm_GetCommandResult(k);
									}
								}
								if (p != 0) {
									q = (char*) PROD_WORKER_IDS;
									do {
										n = *(int*) q;
										if (n == 0xffff) {
											break;
										}
										if (*(int*) (q + 0x10) != 0) {
											((void (*)(char*, char*, int, char*))
												 he_AssignActionSlot)(building, sv_SelectedBuilding, n, p);
											*(unsigned char*) ((char*) gm_EntitySlotTable + *(int*) q * 540 + 0x188) =
												0;
										}
										q += 0x28;
									} while ((int) q < (int) PROD_WORKER_END);
									if (*(int*) (p + 0x70) == 0) {
										*(int*) (p + 0x70) = 1;
									}
								}
							}
						}
						i++;
					} while (i < panel_count);
				}
			}
		}
		if (io_RightButtonReleased != 0) {
			has_selected_worker = 0;
			q = (char*) PROD_WORKER_SELECTED;
			while (has_selected_worker == 0) {
				if ((int) q >= (int) PROD_WORKER_SELECTED_END) {
					break;
				}
				if (*(int*) (q - 0x10) == 0xffff) {
					break;
				}
				if (*(int*) q != 0) {
					has_selected_worker = 1;
				}
				q += 0x28;
			}
			if (has_selected_worker != 0) {
				q = (char*) PROD_WORKER_IDS;
				do {
					n = *(int*) q;
					if (n == 0xffff) {
						break;
					}
					*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 0;
					q += 0x28;
				} while ((int) q < (int) PROD_WORKER_END);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		e = gm_QueryEntities(p1->children, 1, 4, 0x17);
		if (e != 0) {
			p = d2_ProductionPanels + panel_count * 0x58;
			do {
				if (1 < *(int*) (e + 0xe)) {
					v = 1;
					n = 1;
					do {
						if (n >= panel_count) {
							break;
						}
						i = *(unsigned short*) e;
						if (*(int*) (d2_ProductionPanels + n * 0x58) == i) {
							v = 0;
						}
						n++;
					} while (v != 0);
					if (v != 0 && (int) p < (int) (d2_ProductionPanels + 0x580)) {
						panel_count++;
						*(int*) p = *(unsigned short*) e;
						p += 0x58;
					}
				}
				e = gm_NextEntityQueryMatch();
			} while (e != 0);
		}
		if (panel_count > 1) {
			n = panel_count - 1;
			p = d2_ProductionPanels + 0xa8;
			do {
				q = p - 0x4c;
				*(int*) p = 0x7fffffff;
				k = 0x26;
				do {
					i = *(int*) (p - 0x50);
					v = *(unsigned short*) (g_item_def_table + k + (i << 6) + i + 8);
					*(int*) q = v;
					i = *(int*) (p - 0x50);
					v = *(unsigned short*) (g_item_def_table + k + (i << 6) + i);
					*(int*) (q + 0x10) = v;
					if (*(int*) q != 0) {
						e = gm_QueryEntities(((OBJECT_INSTANCE*) p2)->children, 1, 0, *(int*) q);
						if (e == 0) {
							*(int*) p = 0;
						}
						else {
							i = *(int*) p;
							v = gm_GetMsgField(p2, e);
							i = *(int*) (p - 0x50);
							v /= *(unsigned short*) (g_item_def_table + k + (i << 6) + i);
							if (i < v) {
								v = i;
							}
							else {
								v = gm_GetMsgField(p2, e);
								i = *(int*) (p - 0x50);
								v /= *(unsigned short*) (g_item_def_table + k + (i << 6) + i);
							}
							*(int*) p = v;
						}
					}
					k += 2;
					q += 4;
				} while (k < 0x2e);
				i = *(int*) (p - 0x50);
				v = *(unsigned short*) (g_item_def_table + (i << 6) + i + 0x36);
				*(int*) p *= v;
				e = gm_QueryEntities(((OBJECT_INSTANCE*) p2)->children, 1, 0, i);
				if (e != 0) {
					*(int*) (p + 4) = gm_GetMsgField(p2, e);
				}
				else {
					*(int*) (p + 4) = 0;
				}
				p += 0x58;
			} while (--n);
		}
		itoa(panel_count - 1, buf, 10);
		d2_SetLabelText(count_label_id, buf);
		d2_UpdateProduktionPanels(form_id, 2, panel_count, p3);
		d2_SyncWareProduktionSlotGrid((int) building, (int) p2);
		d2_RefreshWorkshopInventoryGrids(form_id, 1, 0, (int) building);
	} while (main_RunFrameLoop(d2_RunProduktionDialog, 0x677c7) != 0);
	D2_DESTROY_FORM(form_id);
	d2_RestoreHudAfterDialog();
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_production_rows.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
extern char d2_ProductionPanels[];
extern char* g_item_def_table;
extern int he_ActivePromptActorId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* sv_SelectedBuilding;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

void* memset(void*, int, unsigned int);
char* itoa(int, char*, int);
int d2_CheckOwnerBlocked(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
void d2_SetForm(int, int);
#include "Develop/Units/d2.v1/d2_form_window.h"
int d2_SetLabelText(int, char*);
int d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
void d2_InitPlayerBar(int, int);
void d3_EndCameraAndUiMode(void);
void d2_DrawPanelFrame(int, int, int);
void d2_ResetBuildingUiSlots(void);
char* gm_QueryEntities(int, int, int, ...);
int gm_GetMsgField(char*, char*);
int main_RunFrameLoop(void*, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void d2_RunProduktionDialog(int);
void d2_UpdateProduktionPanels(int, int, int, char*);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
void d2_RefreshWorkshopInventoryGrids(int, int, int, int);
void d3snd_PlayWorkerOrderVoice(void);
char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
int cm_SendCopyEntityData(char*);
int cm_GetCommandStatus(int);
char* cm_GetCommandResult(int);
char* gm_NextEntityQueryMatch(void);

typedef struct Msg59b {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int f08;
	int f0c;
	int f10;
	int f14;
	int f18;
	char pad1c[0xc];
	pos14_7f4c00 timestamp;
	unsigned char f36;
	char pad37[1];
	unsigned short f38;
	char pad3a[0x1e];
	int f58;
	int f5c;
	int f60;
	int f64;
	char pad68[0x90];
} Msg59b;

typedef struct PanelRow59b {
	int product_id;
	int ingredient_ids[4];
	int ingredient_amounts[4];
	char pad24[0x2c];
	int producible;
	int stock;
} PanelRow59b;

#define PANEL_ROW(row) (((PanelRow59b*) d2_ProductionPanels)[(row)])
#define PANEL_PROTO(row) (((OBJECT_PROTOTYPE*) g_item_def_table)[PANEL_ROW(row).product_id])

#if defined(REBREW_GOLD)
void d2_OpenPlayerBar(int, int);
#define PRODUCTION_FORM_PATH "Handel\\Handel_PRODUKTION"
#define D2_WIN_MARGIN(win, side) (((int (*)[241]) 0xf8f4b8)[(win)][(side)])
#define D2_CTL_FONT(item) (((D2_CONTROL_GOLD*) d2_Controls)[(item)].font)
#define D2_CENTER_DLG d2_CenterTopLevelWindows
#define D2_INIT_PBAR d2_OpenPlayerBar
#define D2_DRAW_FRAME d2_DrawWindowFrame
#define D2_DESTROY_FORM d2_FreeWindowSlot
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x580500: addresses read from its body (D18) */
#define PRODUCTION_FORM_PATH "Handel\\Handel_PRODUKTION"
#else
#define PRODUCTION_FORM_PATH "Handel\\Handel_PRODUKTION"
#endif
extern int g_10162e0[][243];
#define D2_WIN_MARGIN(win, side) (g_10162e0[(win)][(side) + 2])
#define D2_CTL_FONT(item) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(item)].font)))
#define D2_CENTER_DLG d2_CenterDialogWindows
#define D2_INIT_PBAR d2_InitPlayerBar
#define D2_DRAW_FRAME d2_DrawPanelFrame
#define D2_DESTROY_FORM d2_DestroyForm
#endif
/* ADDRESS: GOLDTL 0x0059b260 */
/* ADDRESS: GOLDDETL 0x00580500 */
/* ADDRESS: GOLDDE 0x005923c0 */
int d2_ShowProductionDialog(char* building)
{
	Msg59b msg;
	char buf[4];
	char* e;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	int i;
	int panel_count;
	int has_selected_worker;
	int n;
	int k;
	int form_id;
	char* p2;
	OBJECT_INSTANCE* p1;
	char* p3;
	char* p;
	char* q;
	int v;

	if (d2_CheckOwnerBlocked((int) building) != 0) {
		return 0;
	}
	form_id = d2_LoadForm(0, 0, (char*) PRODUCTION_FORM_PATH);
	D2_CENTER_DLG(form_id);
	D2_INIT_PBAR((int) building, 0);
	d2_SetForm(form_id, 3);
	io_AppendText((char*) (0xc7));
	d2_ResetBuildingUiSlots();
	*(int*) d2_ProductionPanels = 0;
	panel_count = 1;
	d2_SetForm(form_id, 0);
	D2_WIN_MARGIN(d2_CurrentWindowId, 0) = 0xe;
	D2_WIN_MARGIN(d2_CurrentWindowId, 1) = 0xe;
	D2_WIN_MARGIN(d2_CurrentWindowId, 2) = 0xe;
	D2_WIN_MARGIN(d2_CurrentWindowId, 3) = 0xe;
	D2_DRAW_FRAME(d2_CurrentWindowId, 0x70b, 0x742);
	D2_WINDOW_SCROLLBAR(
		0x270,
		0x15e,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 2),
		0x78,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	D2_CTL_FONT(count_label_id) = 0x54;
	d2_SetOverlayAnimation(0, 0);
	do {
		d2_SetForm(form_id, 2);
		p1 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (p1 == 0) {
			return 0;
		}
		p2 = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (p2 == 0) {
			return 0;
		}
		p3 = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xfe);
		if (p3 == 0) {
			return 0;
		}
		if (d2_DialogButtonAction != -1) {
			if (he_ActivePromptActorId == form_id) {
				has_selected_worker = 0;
				q = (char*) PROD_WORKER_SELECTED;
				do {
					if ((int) q >= (int) PROD_WORKER_SELECTED_END) {
						break;
					}
					if (*(int*) (q - 0x10) == 0xffff) {
						break;
					}
					if (*(int*) q != 0) {
						has_selected_worker = 1;
					}
					q += 0x28;
				} while (has_selected_worker == 0);
				i = 0;
				if (panel_count > 0) {
					do {
						e = d2_ProductionPanels + i * 0x58;
						if (d2_CurrentElementId == *(int*) (d2_ProductionPanels + i * 0x58 + 0x34)) {
							if (has_selected_worker == 0) {
								q = (char*) PROD_WORKER_IDS;
								do {
									n = *(int*) q;
									if (n == 0xffff) {
										break;
									}
									if (i == 0) {
										p = *(char**) ((char*) gm_EntitySlotTable + n * 540 + 0x17c);
										if (p != 0 && *p == 9 && *(int*) (p + 0x10) == *(int*) (building + 1)) {
											*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 0;
										}
									}
									else {
										p = *(char**) ((char*) gm_EntitySlotTable + n * 540 + 0x17c);
										if (p != 0 && *p == 8 && *(int*) (p + 0x10) == *(int*) (building + 1) &&
											*(unsigned short*) (p + 0xac) == *(int*) e) {
											*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 1;
										}
									}
									q += 0x28;
								} while ((int) q < (int) PROD_WORKER_END);
							}
							else {
								if (i == 0) {
									d3snd_PlayWorkerOrderVoice();
									p = he_StartHandlungSearch(2, 0, 9, 3, *(int*) (building + 1));
									if (p == 0) {
										memset(&msg, 0, 0xf8);
										msg.type = 9;
										msg.f08 = ((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned) gm_LocalPlayerSlot]
													  .entity_id;
										msg.f0c = *(int*) (building + 1);
										msg.f10 = 0;
										msg.f14 = 0;
										msg.timestamp.a = gm_GameTime.a;
										msg.timestamp.b = gm_GameTimeHour;
										msg.timestamp.c = gm_GameTimeSliceDword;
										msg.timestamp.d = (unsigned short) gm_GameTimeTailWord;
										msg.f36 = 1;
										msg.f58 = *(int*) (building + 1);
										msg.f5c = p1->entity_id.s32;
										msg.f60 = ((OBJECT_INSTANCE*) p3)->entity_id.s32;
										k = cm_SendCopyEntityData((char*) &msg);
										e = (char*) cm_GetCommandStatus(k);
										while (e == 0) {
											main_RunFrameLoop(0, 0x20007);
											e = (char*) cm_GetCommandStatus(k);
										}
										p = cm_GetCommandResult(k);
									}
								}
								else {
									d3snd_PlayWorkerOrderVoice();
									p = he_StartHandlungSearch(2, 0, 8, 3, *(int*) (building + 1));
									while (p != 0) {
										if (*(unsigned short*) (p + 0xac) == *(int*) e) {
											break;
										}
										p = he_fn_Handlung();
									}
									if (p == 0) {
										memset(&msg, 0, 0xf8);
										msg.type = 8;
										msg.f08 = ((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned) gm_LocalPlayerSlot]
													  .entity_id;
										msg.f0c = *(int*) (building + 1);
										msg.f10 = 0;
										msg.f14 = 0;
										msg.timestamp.a = gm_GameTime.a;
										msg.timestamp.b = gm_GameTimeHour;
										msg.timestamp.c = gm_GameTimeSliceDword;
										msg.timestamp.d = (unsigned short) gm_GameTimeTailWord;
										msg.f36 = 1;
										*(unsigned short*) &msg.f58 = *(int*) e;
										msg.f5c = *(int*) (building + 1);
										msg.f60 = ((OBJECT_INSTANCE*) p3)->entity_id.s32;
										k = cm_SendCopyEntityData((char*) &msg);
										e = (char*) cm_GetCommandStatus(k);
										while (e == 0) {
											main_RunFrameLoop(0, 0x20007);
											e = (char*) cm_GetCommandStatus(k);
										}
										p = cm_GetCommandResult(k);
									}
								}
								if (p != 0) {
									q = (char*) PROD_WORKER_IDS;
									do {
										n = *(int*) q;
										if (n == 0xffff) {
											break;
										}
										if (*(int*) (q + 0x10) != 0) {
											((void (*)(char*, char*, int, char*))
												 he_AssignActionSlot)(building, sv_SelectedBuilding, n, p);
											*(unsigned char*) ((char*) gm_EntitySlotTable + *(int*) q * 540 + 0x188) =
												0;
										}
										q += 0x28;
									} while ((int) q < (int) PROD_WORKER_END);
									if (*(int*) (p + 0x70) == 0) {
										*(int*) (p + 0x70) = 1;
									}
								}
							}
						}
						i++;
					} while (i < panel_count);
				}
			}
		}
		if (io_RightButtonReleased != 0) {
			has_selected_worker = 0;
			q = (char*) PROD_WORKER_SELECTED;
			while (has_selected_worker == 0) {
				if ((int) q >= (int) PROD_WORKER_SELECTED_END) {
					break;
				}
				if (*(int*) (q - 0x10) == 0xffff) {
					break;
				}
				if (*(int*) q != 0) {
					has_selected_worker = 1;
				}
				q += 0x28;
			}
			if (has_selected_worker != 0) {
				q = (char*) PROD_WORKER_IDS;
				do {
					n = *(int*) q;
					if (n == 0xffff) {
						break;
					}
					*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 0;
					q += 0x28;
				} while ((int) q < (int) PROD_WORKER_END);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		e = gm_QueryEntities(p1->children, 1, 4, 0x17);
		if (e != 0) {
			p = d2_ProductionPanels + panel_count * 0x58;
			do {
				if (1 < *(int*) (e + 0xe)) {
					v = 1;
					n = 1;
					do {
						if (n >= panel_count) {
							break;
						}
						i = *(unsigned short*) e;
						if (*(int*) (d2_ProductionPanels + n * 0x58) == i) {
							v = 0;
						}
						n++;
					} while (v != 0);
					if (v != 0 && (int) p < (int) (d2_ProductionPanels + 0x580)) {
						panel_count++;
						*(int*) p = *(unsigned short*) e;
						p += 0x58;
					}
				}
				e = gm_NextEntityQueryMatch();
			} while (e != 0);
		}
		for (n = 1; n < panel_count; n++) {
			PANEL_ROW(n).producible = 0x7fffffff;
			for (k = 0; k < 4; k++) {
				PANEL_ROW(n).ingredient_ids[k] = PANEL_PROTO(n).ingredient_ids[k];
				PANEL_ROW(n).ingredient_amounts[k] = PANEL_PROTO(n).ingredient_amounts[k];
				if (PANEL_ROW(n).ingredient_ids[k] != 0) {
					e = gm_QueryEntities(((OBJECT_INSTANCE*) p2)->children, 1, 0, PANEL_ROW(n).ingredient_ids[k]);
					if (e == 0) {
						PANEL_ROW(n).producible = 0;
					}
					else {
						PANEL_ROW(n).producible =
							(PANEL_ROW(n).producible < gm_GetMsgField(p2, e) / PANEL_PROTO(n).ingredient_amounts[k])
								? PANEL_ROW(n).producible
								: gm_GetMsgField(p2, e) / PANEL_PROTO(n).ingredient_amounts[k];
					}
				}
			}
			PANEL_ROW(n).producible = PANEL_PROTO(n).value_036 * PANEL_ROW(n).producible;
			e = gm_QueryEntities(((OBJECT_INSTANCE*) p2)->children, 1, 0, PANEL_ROW(n).product_id);
			if (e != 0) {
				PANEL_ROW(n).stock = gm_GetMsgField(p2, e);
			}
			else {
				PANEL_ROW(n).stock = 0;
			}
		}
		itoa(panel_count - 1, buf, 10);
		d2_SetLabelText(count_label_id, buf);
		d2_UpdateProduktionPanels(form_id, 2, panel_count, p3);
		d2_SyncWareProduktionSlotGrid((int) building, (int) p2);
		d2_RefreshWorkshopInventoryGrids(form_id, 1, 0, (int) building);
	} while (main_RunFrameLoop(d2_RunProduktionDialog, 0x677c7) != 0);
	D2_DESTROY_FORM(form_id);
	d2_RestoreHudAfterDialog();
	return 0;
}
#endif
