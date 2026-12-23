#include "Develop/Units/d2.v1/d2_production_rows.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;
/* SIZE 0x14 */

#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/client_types.h"
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
extern char gm_EntitySlotTable[];
extern int d2_RunMetalProduktionDialog(char* building);
typedef Slot_778da0 Slot;
/* SIZE 0x38 */

extern Pair g_778d48[4];
extern Pair d2_WareOutputLanes[2];
extern Panel d2_ProductionPanels[16];
extern int d2_ProduktionCategoryFilter;
extern Slot d2_WareProdSlots[16];
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];

extern char g_7f4e1c[];
extern char g_7f4e28[];
extern int g_10162e0[][243];
/* ADDRESS: GOLDDETL 0x00579e00 */
/* ADDRESS: GOLDDE 0x0058bbd0 */
void d2_ResetBuildingUiSlots(void)
{
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		g_778d48[i].x0 = -1;
		g_778d48[i].x8 = -1;
	}
	for (i = 0; i < 2; i++) {
		d2_WareOutputLanes[i].x0 = 0;
		d2_WareOutputLanes[i].x8 = -1;
	}
	for (i = 0; i < 16; i++) {
		d2_ProductionPanels[i].product_id = 0;
		for (j = 0; j < 4; j++) {
			d2_ProductionPanels[i].ingredient_item_ids[j] = 0;
			d2_ProductionPanels[i].ingredient_quantities[j] = -1;
		}
		d2_ProductionPanels[i].window_x = 16;
		d2_ProductionPanels[i].window_y = i * 120 + 8;
		d2_ProductionPanels[i].element_ids[0] = -1;
		d2_ProductionPanels[i].element_ids[1] = -1;
		d2_ProductionPanels[i].element_ids[2] = -1;
		d2_ProductionPanels[i].element_ids[3] = -1;
		for (j = 0; j < 4; j++) {
			d2_ProductionPanels[i].ingredient_image_ids[j] = -1;
		}
		d2_ProductionPanels[i].detail_window_id = -1;
	}
	d2_ProduktionCategoryFilter = 0;
	for (i = 0; i < 16; i++) {
		d2_WareProdSlots[i].x0 = 0;
		d2_WareProdSlots[i].x4 = -1;
		d2_WareProdSlots[i].x8 = 26;
		d2_WareProdSlots[i].xc = i * 69 + 16;
		d2_WareProdSlots[i].x10 = -1;
		d2_WareProdSlots[i].x14 = -1;
		d2_WareProdSlots[i].x18 = -1;
		d2_WareProdSlots[i].x1c = -1;
		d2_WareProdSlots[i].x28 = -1;
		d2_WareProdSlots[i].x20 = -1;
		d2_WareProdSlots[i].x24 = -1;
		d2_WareProdSlots[i].x34 = -1;
	}
	for (i = 0; i < 16; i++) {
		d2_StockUiSlots[i].x0 = 0;
		d2_StockUiSlots[i].x4 = -1;
		d2_StockUiSlots[i].x8 = i % 4 * 64 + 16;
		d2_StockUiSlots[i].xc = i / 4 * 64 + 16;
		d2_StockUiSlots[i].x10 = -1;
		d2_StockUiSlots[i].x14 = -1;
		d2_StockUiSlots[i].x18 = -1;
		d2_StockUiSlots[i].x1c = -1;
		d2_StockUiSlots[i].x28 = -1;
		d2_StockUiSlots[i].x20 = -1;
		d2_StockUiSlots[i].x24 = -1;
		d2_StockUiSlots[i].x34 = -1;
	}
	for (i = 0; i < 8; i++) {
		d2_TradeCartUiSlots[i].x0 = 0;
		d2_TradeCartUiSlots[i].x4 = -1;
		d2_TradeCartUiSlots[i].x8 = i % 4 * 64 + 16;
		d2_TradeCartUiSlots[i].xc = i / 4 * 64 + 208;
		d2_TradeCartUiSlots[i].x10 = -1;
		d2_TradeCartUiSlots[i].x14 = -1;
		d2_TradeCartUiSlots[i].x18 = -1;
		d2_TradeCartUiSlots[i].x1c = -1;
		d2_TradeCartUiSlots[i].x28 = -1;
		d2_TradeCartUiSlots[i].x20 = -1;
		d2_TradeCartUiSlots[i].x24 = -1;
		d2_TradeCartUiSlots[i].x34 = -1;
	}
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_779160[2904];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7791a0[1344];
unsigned char _dpad_779720[384];
unsigned char _dpad_7798a8[24];
unsigned char _dpad_779900[832];
unsigned char _dpad_779c44[39];
unsigned char _dpad_779c73[15];
unsigned char _dpad_779c83[53];
#endif

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char* lpObjektePROT;
extern int he_ActivePromptActorId;
extern int sv_SelectedBuilding;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
extern unsigned short gm_CollectedTradeItemCount;

int d2_CheckOwnerBlocked(int);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_CenterDialogWindows(int);
void d2_InitPlayerBar(char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_ResetBuildingUiSlots(void);
void d2_DrawPanelFrame(int, int, int);
#include "Develop/Units/d2.v1/d2_form_window.h"
int gm_QueryEntities(int, int, ...);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
int cm_SendCopyEntityData(void*);
int cm_GetCommandResult(int);
int main_RunFrameLoop(int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void gm_CollectTradeItemsByKind(char*);
int gm_GetMsgField(int, int);
void d2_SetLabelText(int, char*);
void d2_RenderProduktionStockRows(int, int, int, int, int);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
void d2_RefreshWorkshopInventoryGrids(int, int, int, char*);
void d2_DestroyForm(int);
void d2_RestoreHudAfterDialog(void);
char* itoa(int, char*, int);

typedef struct {
	int kind;
	char flag4;
	char pad5[3];
	int f8;
	int f12;
	int f16;
	int f20;
	char pad18[0x10];
	int game_time;
	int game_time_hour;
	int game_time_slice_dword;
	unsigned short game_time_tail_word;
	char flag36;
	char pad37[0x21];
	unsigned short id;
	char pad5a[2];
	int neg5c;
	char pad60[8];
	int f68;
	int f6c;
	char pad70[0x88];
} Req_59c000;
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5812a0: addresses read from its body (D18) */
#define FRAME_TOKEN ((int) d2_RunMetalProduktionDialog)
#elif defined(REBREW_GOLD)
#define FRAME_TOKEN ((int) d2_RunMetalProduktionDialog)
#else
#define FRAME_TOKEN 0x59c000
#endif
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x5812a0: paired native operands (D18) */
#define PROD_ROW_INGREDIENT_IDS 0x7214e4
#define PROD_ROW_INGREDIENT_AMOUNTS 0x7214f4 /* table delta 0x57c80, as 0x779164/0x77918c */
#define PROD_ROW_FILTER_INDEX 0x72150c
#define METAL_ACTION_PRODUCTS ((int) d2_WareProdSlots)
#define PROD_ENTITY_ID_BASE ((int) gm_EntitySlotTable + 0x4)
#define PROD_ENTITY_ACTION_BASE ((int) gm_EntitySlotTable + 0x17c)
#define PROD_ENTITY_SELECTED_BASE ((int) gm_EntitySlotTable + 0x188)
#define METAL_PRODUCT_IDS 0x8b55c0
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#define WINDOW_MARGIN(window, side) (g_10162e0[(window)][(side) + 2])
#elif defined(REBREW_GOLD)
#define PROD_ROW_INGREDIENT_IDS 0x6f5324
#define PROD_ROW_INGREDIENT_AMOUNTS 0x6f5334
#define PROD_ROW_FILTER_INDEX 0x6f534c
#define METAL_ACTION_PRODUCTS ((int) d2_WareProdSlots)
#define PROD_ENTITY_ID_BASE ((int) gm_EntitySlotTable + 0x4)
#define PROD_ENTITY_ACTION_BASE ((int) gm_EntitySlotTable + 0x17c)
#define PROD_ENTITY_SELECTED_BASE ((int) gm_EntitySlotTable + 0x188)
#define METAL_PRODUCT_IDS 0x889400
#define ADDR_10162E8 ((int) d2_Windows + 0x398)
#define WINDOW_MARGIN(window, side) (d2_Windows[(window)].margin[(side)])
#else
#define PROD_ROW_INGREDIENT_IDS ((int) d2_ProductionPanels + 0x4)
#define PROD_ROW_INGREDIENT_AMOUNTS ((int) d2_ProductionPanels + 0x14)
#define PROD_ROW_FILTER_INDEX ((int) d2_ProductionPanels + 0x2c)
#define METAL_ACTION_PRODUCTS ((int) d2_WareProdSlots)
#define PROD_ENTITY_ID_BASE ((int) gm_EntitySlotTable + 0x4)
#define PROD_ENTITY_ACTION_BASE ((int) gm_EntitySlotTable + 0x17c)
#define PROD_ENTITY_SELECTED_BASE ((int) gm_EntitySlotTable + 0x188)
#define METAL_PRODUCT_IDS 0x90d520
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#define WINDOW_MARGIN(window, side) (g_10162e0[(window)][(side) + 2])
#endif
/* ADDRESS: GOLDTL 0x0059c000 */
/* ADDRESS: GOLD 0x00593230 */
/* ADDRESS: GOLDDE 0x00593150 */
/* ADDRESS: GOLDDETL 0x005812a0 */
int d2_RunMetalProduktionDialog(char* building)
{
	Req_59c000 req;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	char count_text[4];
	int form_id;
	int t;
	int found;
	int i;
	int k;
	int j;
	int m;
	int* existing_panel;
	int* action_product_row;
	int has_selected_worker;
	int panel_count;
	int q;
	int sel;
	int* p;
	int* ep;
	int* acc;
	char* row;

	if (d2_CheckOwnerBlocked((int) building)) {
		return 0;
	}
	form_id = d2_LoadForm(0, 0, "Handel\\Handel_PRODUKTION");
	d2_CenterDialogWindows(form_id);
	d2_InitPlayerBar(building, 0);
	d2_SetForm(form_id, 3);
	io_AppendText((char*) (0xcb));
	d2_ResetBuildingUiSlots();
	panel_count = 0;
	d2_SetForm(form_id, 0);
	WINDOW_MARGIN(d2_CurrentWindowId, 0) = 0xe;
	WINDOW_MARGIN(d2_CurrentWindowId, 1) = 0xe;
	WINDOW_MARGIN(d2_CurrentWindowId, 2) = 0xe;
	WINDOW_MARGIN(d2_CurrentWindowId, 3) = 0xe;
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x742);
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
	((D2_GUI_CONTROL*) (d2_Controls))[count_label_id].font = 0x54;
	do {
		d2_SetForm(form_id, 2);
		t = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (!t) {
			return 0;
		}
		q = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (!q) {
			return 0;
		}
		if ((d2_DialogButtonAction != -1) && (he_ActivePromptActorId == form_id)) {
			has_selected_worker = 0;
			p = (int*) PROD_WORKER_SELECTED;
			do {
				if ((int) p >= PROD_WORKER_SELECTED_END) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					has_selected_worker = 1;
				}
				p += 10;
			} while (!has_selected_worker);
			for (k = 0; k < panel_count; k++) {
				if (d2_CurrentElementId == d2_ProductionPanels[k].element_ids[2]) {
					if (has_selected_worker == 0) {
						p = (int*) PROD_WORKER_IDS;
						do {
							if (*p == 0xffff) {
								break;
							}
							row = *(char**) (g_7f4e1c + *p * 0x21c);
							if (row && (*row == 4) && (*(int*) (row + 0x10) == *(int*) (building + 1)) &&
								(*(unsigned short*) (row + 0xac) == d2_ProductionPanels[k].product_id)) {
								g_7f4e28[*p * 0x21c] = 1;
							}
							p += 10;
						} while ((int) p < PROD_WORKER_END);
					}
					else {
						found = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (building + 1));
						ep = &d2_WareProdSlots[k].x0;
						while (found) {
							if (*(unsigned short*) (found + 0xac) == *ep) {
								goto located;
							}
							found = he_fn_Handlung();
						}
						d3snd_PlayWorkerOrderVoice();
						memset(&req, 0, sizeof(req));
						req.flag4 = 4;
						if (*(unsigned short*) (building + 0x27) != 0xffff) {
							req.f8 =
								*(unsigned int*) (*(unsigned short*) (building + 0x27) * 0x21c + PROD_ENTITY_ID_BASE);
						}
						else {
							req.f8 = *(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c + PROD_ENTITY_ID_BASE);
						}
						m = *(unsigned int*) (building + 1);
						req.game_time = gm_GameTime;
						req.game_time_hour = gm_GameTimeHour;
						req.game_time_slice_dword = gm_GameTimeSliceDword;
						req.game_time_tail_word = gm_GameTimeTailWord;
						req.id = d2_ProductionPanels[k].product_id;
						req.f12 = m;
						req.f16 = 0;
						req.f20 = 0;
						req.flag36 = 1;
						req.neg5c = -1;
						req.f68 = m;
						req.f6c = ((OBJECT_INSTANCE*) q)->entity_id.u32;
						m = cm_SendCopyEntityData(&req);
						while (!cm_GetCommandStatus(m)) {
							main_RunFrameLoop(0, 0x20007);
						}
						found = cm_GetCommandResult(m);
					located:
						p = (int*) PROD_WORKER_IDS;
						do {
							if (*p == 0xffff) {
								break;
							}
							if (p[4]) {
								j = sv_SelectedBuilding;
								if (!j) {
									j = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 1, 0, 0xfd);
								}
								((void (*)(char*, int, int, int)) he_AssignActionSlot)(building, j, *p, found);
								*(char*) (*p * 0x21c + PROD_ENTITY_SELECTED_BASE) = 0;
							}
							p += 10;
						} while ((int) p < PROD_WORKER_END);
						if (!*(int*) (found + 0x70)) {
							*(int*) (found + 0x70) = 1;
						}
					}
				}
				for (j = 0; j < 4; j++) {
					if (d2_CurrentElementId == d2_ProductionPanels[k].ingredient_image_ids[j]) {
						if (d2_ProductionPanels[k].element_ids[0] == j) {
							d2_ProduktionCategoryFilter = 0;
						}
						else {
							d2_ProduktionCategoryFilter = d2_ProductionPanels[k].ingredient_item_ids[j];
						}
					}
				}
			}
		}
		if (io_RightButtonReleased) {
			has_selected_worker = 0;
			p = (int*) PROD_WORKER_SELECTED;
			while (1) {
				if ((int) p >= PROD_WORKER_SELECTED_END) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					has_selected_worker = 1;
				}
				p += 10;
				if (has_selected_worker) {
					break;
				}
			}
			if (has_selected_worker) {
				p = (int*) PROD_WORKER_IDS;
				do {
					if (*p == 0xffff) {
						break;
					}
					*(char*) (*p * 0x21c + PROD_ENTITY_SELECTED_BASE) = 0;
					p += 10;
				} while ((int) p < PROD_WORKER_END);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		gm_CollectTradeItemsByKind(building);
		i = 0;
		if (panel_count < 0x10) {
			p = (int*) METAL_PRODUCT_IDS;
			acc = (int*) (PROD_ROWS + panel_count * 0x58);
			do {
				if (i >= (int) gm_CollectedTradeItemCount) {
					break;
				}
				row = (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*p]));
				if (*row == 0x17) {
					goto nextcand;
				}
				found = 1;
				j = 0;
				while (1) {
					if (j >= 4) {
						break;
					}
					if (((OBJECT_PROTOTYPE*) row)->ingredient_ids[j]) {
						m = gm_QueryEntities(
							*(unsigned int*) (t + 0x14),
							1,
							0,
							((OBJECT_PROTOTYPE*) row)->ingredient_ids[j]
						);
						if (!m || (*(int*) (m + 0xe) != 2 && *building != 0x1e)) {
							found = 0;
						}
					}
					j++;
					if (!found) {
						goto nextcand;
					}
				}
				if (found) {
					sel = panel_count;
					found = 1;
					m = 0;
					existing_panel = (int*) PROD_ROWS;
					while (1) {
						if (m >= sel) {
							break;
						}
						if (*existing_panel == *p) {
							found = 0;
						}
						m++;
						existing_panel += 0x16;
						if (!found) {
							break;
						}
					}
					if (!found) {
						goto nextcand;
					}
					if ((int) acc < (PROD_ROW_LAST + 1)) {
						*acc = *p;
						panel_count++;
						acc += 0x16;
					}
				}
			nextcand:
				i++;
				p++;
			} while ((int) acc < (PROD_ROW_LAST + 1));
		}
		for (k = 0; k < panel_count; k++) {
			d2_ProductionPanels[k].x50 = 0x7fffffff;
			for (j = 0; j < 4; j++) {
				d2_ProductionPanels[k].ingredient_item_ids[j] =
					((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[k].product_id].ingredient_ids[j];
				d2_ProductionPanels[k].ingredient_quantities[j] =
					((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[k].product_id].ingredient_amounts[j];
				if (d2_ProductionPanels[k].ingredient_item_ids[j]) {
					m = gm_QueryEntities(
						*(unsigned int*) (q + 0x14),
						1,
						0,
						d2_ProductionPanels[k].ingredient_item_ids[j]
					);
					if (m == 0) {
						d2_ProductionPanels[k].x50 = 0;
					}
					else {
						d2_ProductionPanels[k].x50 =
							(d2_ProductionPanels[k].x50 <
							 gm_GetMsgField(q, m) / d2_ProductionPanels[k].ingredient_quantities[j])
								? d2_ProductionPanels[k].x50
								: gm_GetMsgField(q, m) / d2_ProductionPanels[k].ingredient_quantities[j];
					}
				}
			}
			d2_ProductionPanels[k].x50 =
				((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[k].product_id].value_036 *
				d2_ProductionPanels[k].x50;
			m = gm_QueryEntities(*(unsigned int*) (q + 0x14), 1, 0, d2_ProductionPanels[k].product_id);
			if (m) {
				d2_ProductionPanels[k].x54 = gm_GetMsgField(q, m);
			}
			else {
				d2_ProductionPanels[k].x54 = 0;
			}
		}
		itoa(panel_count, count_text, 10);
		d2_SetLabelText(count_label_id, count_text);
		d2_RenderProduktionStockRows(form_id, 2, panel_count, q, 2);
		d2_SyncWareProduktionSlotGrid(building, (char*) q);
		d2_RefreshWorkshopInventoryGrids(form_id, 1, 0, building);
	} while (main_RunFrameLoop(FRAME_TOKEN, 0x677c7));
	d2_DestroyForm(form_id);
	d2_RestoreHudAfterDialog();
	return 0;
}
