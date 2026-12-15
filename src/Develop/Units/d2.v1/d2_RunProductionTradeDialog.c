#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern int d2_CurrentWindowId;
extern char d2_ProductionPanels[];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int d2_DialogButtonAction;
extern int he_ActivePromptActorId;
extern int d2_CurrentElementId;
extern int sv_SelectedBuilding;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/Units/d2.v1/d2_gui.h"
int d2_CheckOwnerBlocked(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_InitPlayerBar(char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_ResetBuildingUiSlots(void);
void d2_DrawPanelFrame(int, int, int);
int d2_GetFormWindow(int, int, int, int*, int*, int*);
void d2_CreateWindowScrollbar(int, int, int, int);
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

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x580ce0: addresses read from its body (D18) */
#define ADDR_10162E8 0xfbb748
#define ADDR_10162EC 0xfbb74c
#define ADDR_10162F0 0xfbb750
#define ADDR_10162F4 0xfbb754
#else
#define ADDR_10162E8 0x10162e8
#define ADDR_10162EC 0x10162ec
#define ADDR_10162F0 0x10162f0
#define ADDR_10162F4 0x10162f4
#endif
/* ADDRESS: GOLDTL 0x0059ba40 */
/* ADDRESS: GOLDDE 0x00580ce0 */
int d2_RunProductionTradeDialog(char* building)
{
	PRODUCTION_TRADE_REQUEST req;
	int item;
	int v15;
	int t;
	char buf[4];
	int v16;
	int q;
	int h;
	int r;
	int any;
	int count;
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
	h = d2_LoadForm(0, 0, "Handel\\Handel_PRODUKTION");
	d2_CenterDialogWindows(h);
	d2_InitPlayerBar(building, 0);
	d2_SetForm(h, 3);
	io_AppendText((char*) (0xca));
	d2_ResetBuildingUiSlots();
	count = 0;
	d2_SetForm(h, 0);
	k = d2_CurrentWindowId;
	m = k * 0x3cc;
	*(int*) (m + ADDR_10162E8) = 0xe;
	*(int*) (m + ADDR_10162EC) = 0xe;
	*(int*) (m + ADDR_10162F0) = 0xe;
	*(int*) (m + ADDR_10162F4) = 0xe;
	d2_DrawPanelFrame(k, 0x70b, 0x742);
	p = (int*) &v16;
	acc = (int*) &v15;
	q = d2_GetFormWindow(h, 2, 0x78, p, acc, (int*) &item);
	d2_CreateWindowScrollbar(0x270, 0x15e, d2_CurrentWindowId, q);
	*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[item].font = 0x54;
	do {
		d2_SetForm(h, 2);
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
		if ((d2_DialogButtonAction != -1) && (he_ActivePromptActorId == h)) {
			any = 0;
			p = (int*) 0x7e30e0;
			do {
				if ((int) p >= 0x7e35e0) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					any = 1;
				}
				p += 10;
			} while (!any);
			if (count > 0) {
				for (k = 0; k < count; k++) {
					if (*(int*) (d2_ProductionPanels + k * 0x58 + 0x34) == d2_CurrentElementId) {
						if (!any) {
							p = (int*) 0x7e30d0;
							do {
								if (*p == 0xffff) {
									break;
								}
								row = *(char**) &((ENTITY_RECORD_VIEW*) 0x7f4ca0)[*p].assigned_action;
								if (row && (*row == 3) && (*(int*) (row + 0x10) == *(int*) (building + 1)) &&
									(*(unsigned short*) (row + 0xac) ==
									 *(unsigned int*) (d2_ProductionPanels + k * 0x58))) {
									*(char*) &((ENTITY_RECORD_VIEW*) 0x7f4ca0)[*p].selected = 1;
								}
								p += 10;
							} while ((int) p < 0x7e35d0);
						}
						else {
							d3snd_PlayWorkerOrderVoice();
							found = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (building + 1));
							while (found) {
								if (*(unsigned short*) (found + 0xac) ==
									*(unsigned int*) (d2_ProductionPanels + k * 0x58)) {
									goto located;
								}
								found = he_fn_Handlung();
							}
							memset(&req, 0, sizeof(req));
							req.flag4 = 3;
							req.f16 = 0;
							req.f20 = 0;
							req.flag36 = 1;
							req.owner_entity_id =
								*(unsigned int*) &((ENTITY_RECORD*) 0x7f4ca0)[*(unsigned short*) (building + 0x27)]
									 .entity_id;
							req.building_entity_id = *(unsigned int*) (building + 1);
							req.game_time = gm_GameTime;
							req.game_time_hour = gm_GameTimeHour;
							req.game_time_slice_dword = gm_GameTimeSliceDword;
							req.game_time_tail_word = gm_GameTimeTailWord;
							req.id = *(unsigned short*) (d2_ProductionPanels + k * 0x58);
							req.building_entity_id_copy = req.building_entity_id;
							req.craft_slot_entity_id = ((OBJECT_INSTANCE*) r)->entity_id.u32;
							req.store_slot_entity_id = ((OBJECT_INSTANCE*) q)->entity_id.u32;
							m = cm_SendCopyEntityData(&req);
							while (!cm_GetCommandStatus(m)) {
								main_RunFrameLoop(0, 0x20007);
							}
							found = cm_GetCommandResult(m);
						located:
							p = (int*) 0x7e30d0;
							do {
								if (*p == 0xffff) {
									break;
								}
								if (p[4]) {
									((void (*)(char*, int, int, int))
										 he_AssignActionSlot)(building, sv_SelectedBuilding, *p, found);
									*(char*) &((ENTITY_RECORD_VIEW*) 0x7f4ca0)[*p].selected = 0;
								}
								p += 10;
							} while ((int) p < 0x7e35d0);
							if (!*(int*) (found + 0x70)) {
								*(int*) (found + 0x70) = 1;
							}
						}
					}
				}
			}
		}
		if (io_RightButtonReleased) {
			any = 0;
			for (p = (int*) 0x7e30e0; !any; p += 10) {
				if ((int) p >= 0x7e35e0) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					any = 1;
				}
			}
			if (any) {
				p = (int*) 0x7e30d0;
				do {
					if (*p == 0xffff) {
						break;
					}
					*(char*) &((ENTITY_RECORD_VIEW*) 0x7f4ca0)[*p].selected = 0;
					p += 10;
				} while ((int) p < 0x7e35d0);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		m = gm_QueryEntities(*(unsigned int*) (t + 0x14), 1, 4, 0x17);
		if (m) {
			acc = (int*) (d2_ProductionPanels + count * 0x58);
			do {
				if (*(int*) (m + 0xe) > 1) {
					found = 1;
					i = 0;
					p = (int*) d2_ProductionPanels;
					while (1) {
						if (i >= count) {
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
						if (acc < (int*) (d2_ProductionPanels + 0x580)) {
							count++;
							*acc = *(unsigned short*) m;
							acc += 0x16;
						}
					}
				}
				m = (int) gm_NextEntityQueryMatch();
			} while (m);
		}
		if (count > 0) {
			row = d2_ProductionPanels;
			i = count;
			do {
				m = gm_QueryEntities(*(unsigned int*) (q + 0x14), 1, 0, *(int*) row);
				if (m) {
					*(int*) (row + 0x50) = *(int*) (m + 0xe);
				}
				else {
					*(int*) (row + 0x50) = 0;
				}
				m = gm_QueryEntities(*(unsigned int*) (r + 0x14), 1, 0, *(int*) row);
				if (m) {
					*(int*) (row + 0x54) = gm_GetMsgField(r, m);
				}
				else {
					*(int*) (row + 0x54) = 0;
				}
				row += 0x58;
				acc = (int*) (row - 0x54);
				acc[0] = 0;
				acc[1] = 0;
				acc[2] = 0;
				acc[3] = 0;
				i--;
			} while (i);
		}
		itoa(count, buf, 10);
		d2_SetLabelText(item, buf);
		d2_RenderProduktionStockRows(h, 2, count, r, 1);
		d2_SyncWareProduktionSlotGrid(building, r);
		d2_RefreshWorkshopInventoryGrids(h, 1, 0, building);
	} while (main_RunFrameLoop((int) d2_RunProductionTradeDialog, 0x677c7));
	d2_DestroyForm(h);
	d2_RestoreHudAfterDialog();
	return 0;
}
