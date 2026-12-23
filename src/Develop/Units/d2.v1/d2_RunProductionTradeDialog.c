#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_production_rows.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern int he_ActivePromptActorId;
extern int sv_SelectedBuilding;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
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
unsigned short* gm_NextEntityQueryMatch(void);
int cm_SendCopyEntityData(void*);
int cm_GetCommandResult(int);
int main_RunFrameLoop(int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_GetMsgField(int, int);
void d2_SetLabelText(int, char*);
void d2_SyncWareProduktionSlotGrid(char*, int);
void d2_RefreshWorkshopInventoryGrids(int, int, int, char*);
void d2_DestroyForm(int);
char* itoa(int, char*, int);
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
typedef struct {
	int kind;
	char flag4;
	char pad5[3];
	int owner_entity_id;
	int building_entity_id;
	int f16;
	int f20;
	char pad24[0x10];
	int game_time;
	int game_time_hour;
	int game_time_slice_dword;
	unsigned short game_time_tail_word;
	char flag36;
	char pad37[0x21];
	unsigned short id;
	char pad5a[0xa];
	int building_entity_id_copy;
	int store_slot_entity_id;
	int craft_slot_entity_id;
	char pad74[0x88];
} PRODUCTION_TRADE_REQUEST;

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x580ce0: addresses read from its body (D18) */
#define PROD_ENTITY_BASE ((int) gm_EntitySlotTable)
#define ADDR_10162E8 ((int) d2_Windows + D2_WINDOW_MARGINS)
#define ADDR_10162EC ((int) d2_Windows + D2_WINDOW_MARGINS + 4)
#define ADDR_10162F0 ((int) d2_Windows + D2_WINDOW_MARGINS + 8)
#define ADDR_10162F4 ((int) d2_Windows + D2_WINDOW_MARGINS + 12)
#else
#define PROD_ENTITY_BASE ((int) gm_EntitySlotTable)
#define ADDR_10162E8 ((int) d2_Windows + D2_WINDOW_MARGINS)
#define ADDR_10162EC ((int) d2_Windows + D2_WINDOW_MARGINS + 4)
#define ADDR_10162F0 ((int) d2_Windows + D2_WINDOW_MARGINS + 8)
#define ADDR_10162F4 ((int) d2_Windows + D2_WINDOW_MARGINS + 12)
#endif
/* ADDRESS: GOLDTL 0x0059ba40 */
/* ADDRESS: GOLD 0x00592c70 */
/* ADDRESS: GOLDDE 0x00592b90 */
/* ADDRESS: GOLDDETL 0x00580ce0 */
int d2_RunProductionTradeDialog(char* building)
{
	PRODUCTION_TRADE_REQUEST req;
	int count_label_id;
	int up_button_id;
	int t;
	char buf[4];
	int down_button_id;
	int q;
	int form_id;
	int r;
	int has_selected_worker;
	int panel_count;
	int found;
	int i;
	int k;
	int m;
	int* p;
	int* acc;
	char* row;

	if (d2_CheckOwnerBlocked((int) building)) {
		return 0;
	}
	form_id = d2_LoadForm(0, 0, "Handel\\Handel_PRODUKTION");
	d2_CenterDialogWindows(form_id);
	d2_InitPlayerBar(building, 0);
	d2_SetForm(form_id, 3);
	io_AppendText((char*) (0xca));
	d2_ResetBuildingUiSlots();
	panel_count = 0;
	d2_SetForm(form_id, 0);
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162E8) = 0xe;
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162EC) = 0xe;
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162F0) = 0xe;
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162F4) = 0xe;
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
	((D2_GUI_CONTROL*) d2_Controls)[count_label_id].font = 0x54;
	do {
		d2_SetForm(form_id, 2);
		t = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (!t) {
			return 0;
		}
		q = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 1, 0, 0xfe);
		if (!q) {
			return 0;
		}
		r = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (!r) {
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
			if (panel_count > 0) {
				for (k = 0; k < panel_count; k++) {
					if (d2_CurrentElementId == d2_ProductionPanels[k].element_ids[2]) {
						if (!has_selected_worker) {
							p = (int*) PROD_WORKER_IDS;
							do {
								if (*p == 0xffff) {
									break;
								}
								row = *(char**) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].assigned_action;
								if (row && (*row == 3) && (*(int*) (row + 0x10) == *(int*) (building + 1)) &&
									(*(unsigned short*) (row + 0xac) ==
									 (unsigned int) d2_ProductionPanels[k].product_id)) {
									*(char*) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].selected = 1;
								}
								p += 10;
							} while ((int) p < PROD_WORKER_END);
						}
						else {
							d3snd_PlayWorkerOrderVoice();
							found = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (building + 1));
							while (found) {
								if (*(unsigned short*) (found + 0xac) ==
									(unsigned int) d2_ProductionPanels[k].product_id) {
									goto located;
								}
								found = he_fn_Handlung();
							}
							memset(&req, 0, sizeof(req));
							req.flag4 = 3;
							req.f16 = 0;
							req.f20 = 0;
							req.flag36 = 1;
							req.owner_entity_id = *(unsigned int*) &(
													   (ENTITY_RECORD*) PROD_ENTITY_BASE
							)[*(unsigned short*) (building + 0x27)]
													   .entity_id;
							req.building_entity_id = *(unsigned int*) (building + 1);
							req.game_time = gm_GameTime;
							req.game_time_hour = gm_GameTimeHour;
							req.game_time_slice_dword = gm_GameTimeSliceDword;
							req.game_time_tail_word = gm_GameTimeTailWord;
							req.id = (unsigned short) d2_ProductionPanels[k].product_id;
							req.building_entity_id_copy = req.building_entity_id;
							req.craft_slot_entity_id = ((OBJECT_INSTANCE*) r)->entity_id.u32;
							req.store_slot_entity_id = ((OBJECT_INSTANCE*) q)->entity_id.u32;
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
									((void (*)(char*, int, int, int))
										 he_AssignActionSlot)(building, sv_SelectedBuilding, *p, found);
									*(char*) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].selected = 0;
								}
								p += 10;
							} while ((int) p < PROD_WORKER_END);
							if (!*(int*) (found + 0x70)) {
								*(int*) (found + 0x70) = 1;
							}
						}
					}
				}
			}
		}
		if (io_RightButtonReleased) {
			has_selected_worker = 0;
			for (p = (int*) PROD_WORKER_SELECTED; !has_selected_worker; p += 10) {
				if ((int) p >= PROD_WORKER_SELECTED_END) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					has_selected_worker = 1;
				}
			}
			if (has_selected_worker) {
				p = (int*) PROD_WORKER_IDS;
				do {
					if (*p == 0xffff) {
						break;
					}
					*(char*) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].selected = 0;
					p += 10;
				} while ((int) p < PROD_WORKER_END);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		m = gm_QueryEntities(*(unsigned int*) (t + 0x14), 1, 4, 0x17);
		if (m) {
			acc = &d2_ProductionPanels[panel_count].product_id;
			do {
				if (*(int*) (m + 0xe) > 1) {
					found = 1;
					i = 0;
					p = &d2_ProductionPanels[0].product_id;
					while (1) {
						if (i >= panel_count) {
							break;
						}
						k = *(unsigned short*) m;
						if (*(unsigned int*) p == k) {
							found = 0;
						}
						i++;
						p += 0x16;
						if (!found) {
							break;
						}
					}
					if (found) {
						if ((int) acc < (int) &d2_ProductionPanels[16]) {
							panel_count++;
							*acc = *(unsigned short*) m;
							acc += 0x16;
						}
					}
				}
				m = (int) gm_NextEntityQueryMatch();
			} while (m);
		}
		if (panel_count > 0) {
			for (i = 0; i < panel_count; i++) {
				m = gm_QueryEntities(*(unsigned int*) (q + 0x14), 1, 0, d2_ProductionPanels[i].product_id);
				if (m) {
					d2_ProductionPanels[i].x50 = *(int*) (m + 0xe);
				}
				else {
					d2_ProductionPanels[i].x50 = 0;
				}
				m = gm_QueryEntities(*(unsigned int*) (r + 0x14), 1, 0, d2_ProductionPanels[i].product_id);
				if (m) {
					d2_ProductionPanels[i].x54 = gm_GetMsgField(r, m);
				}
				else {
					d2_ProductionPanels[i].x54 = 0;
				}
				memset(
					d2_ProductionPanels[i].ingredient_item_ids,
					0,
					sizeof(d2_ProductionPanels[i].ingredient_item_ids)
				);
			}
		}
		itoa(panel_count, buf, 10);
		d2_SetLabelText(count_label_id, buf);
		d2_RenderProduktionStockRows(form_id, 2, panel_count, r, 1);
		d2_SyncWareProduktionSlotGrid(building, r);
		d2_RefreshWorkshopInventoryGrids(form_id, 1, 0, building);
	} while (main_RunFrameLoop((int) d2_RunProductionTradeDialog, 0x677c7));
	d2_DestroyForm(form_id);
	d2_RestoreHudAfterDialog();
	return 0;
}
