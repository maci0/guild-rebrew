#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_production_rows.h"
#if defined(REBREW_GOLDDETL)
#define PROD_MESSAGE_FULL ((int) txt_TextEntries + 0x2fc)
#define PROD_MESSAGE_TYPE ((int) txt_TextEntries + 0x2f8)
#define PROD_MESSAGE_MATERIALS ((int) txt_TextEntries + 0x300)
#define PROD_WINDOW_OFFSET ((int) d2_Windows + 0x258)
#define PROD_WINDOW_SCROLL ((int) d2_Windows + 0x260)
#define PROD_WINDOW_LIMIT ((int) d2_Windows + 0x274)
#else
#define PROD_MESSAGE_FULL ((int) txt_TextEntries + 0x2fc)
#define PROD_MESSAGE_TYPE ((int) txt_TextEntries + 0x2f8)
#define PROD_MESSAGE_MATERIALS ((int) txt_TextEntries + 0x300)
#define PROD_WINDOW_OFFSET ((int) d2_Windows + 0x258)
#define PROD_WINDOW_SCROLL ((int) d2_Windows + 0x260)
#define PROD_WINDOW_LIMIT ((int) d2_Windows + 0x274)
#endif
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d3/d3_object.h"
extern int d2_DialogButtonAction, io_RightButtonReleased, d2_CurrentElementId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* Runs the town trade/settlement dialog: opens the window, collects the shop
   list, draws the goods rows and processes input until the player closes it. */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int gm_GameTime;
#ifdef REBREW_GOLD
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char* txt_TextEntries[];
extern char* lpObjektePROT;
#endif
#define PROD_ENTITY_INSTANCE ((int) (gm_EntitySlotTable + 0x17c))
#define PROD_ENTITY_FLAGS ((int) (gm_EntitySlotTable + 0x1c8))
#define PROD_ENTITY_UPDATE ((int) (gm_EntitySlotTable + 0x188))
#define PROD_ENTITY_ID ((int) (gm_EntitySlotTable + 4))
#define PROD_CLOCK_0 ((int) &gm_GameTime)
#define PROD_CLOCK_4 ((int) &gm_GameTimeHour)
#define PROD_CLOCK_8 ((int) &gm_GameTimeSliceDword)
#define PROD_CLOCK_12 ((int) &gm_GameTimeTailWord)
#define PROD_PLAYER_SELECTION ((int) &sv_SelectedBuilding)
typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} BUILDING_ROW;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
typedef struct {
	int product_id;
	int ingredient_ids[4];
	int ingredient_amounts[4];
	int unknown24[4];
	int control_id;
	int unknown38[6];
	int producible;
	int stock;
} PRODUCTION_PANEL;
#if defined(REBREW_GOLD)
typedef struct {
	char unknown000[0x248];
	int offset;
	int unknown24c;
	int scroll;
	int unknown254[4];
	int step;
	char unknown268[0x15c];
} PRODUCTION_WINDOW;
#else
typedef struct {
	char unknown000[0x258];
	int offset;
	int unknown25c;
	int scroll;
	int unknown264[4];
	int step;
	char unknown278[0x154];
} PRODUCTION_WINDOW;
#endif
extern char d2_Windows[];
#define PROD_WINDOW(window) (((PRODUCTION_WINDOW*) d2_Windows)[(window)])
extern char d2_ProductionPanels[];
#define PANEL_ROW(row) (((PRODUCTION_PANEL*) d2_ProductionPanels)[(row)])
#define PANEL_PROTO(row) (((OBJECT_PROTOTYPE*) lpObjektePROT)[PANEL_ROW(row).product_id])
static char str_Handel_Handel_PRODUKTION[] = "Handel\\Handel_PRODUKTION";

int d2_CheckOwnerBlocked(void*);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_CenterDialogWindows(int);
void d2_InitPlayerBar(void*, unsigned int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_ResetBuildingUiSlots(void);
void d2_DrawPanelFrame(int, int, int);
int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int d2_GetFormWindow(int, int);
void d2_SetOverlayAnimation(int, int);
int gm_QueryEntities(int, int, int, ...);
int gm_eval_SlotVoll(int, int, int);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
int cm_SendCopyEntityData(void*);
int main_RunFrameLoop(void*, int);
int cm_GetCommandResult(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char d2_Windows[];
void d2_ShowModalMessageBox(int, int);
int d2_CanCloseWindowDuringTutorial(void);
int gm_NextEntityQueryMatch(void);
int gm_GetMsgField(int, int);
void itoa(int, int*, int);
void d2_SetLabelText(int, int*);
void d2_RenderProduktionStockRows(int, int, int, int, int);
void d2_SyncWareProduktionSlotGrid(void*, int);
void d2_RefreshWorkshopInventoryGrids(int, int, int, void*);
void d2_DestroyForm(int);
void d2_RestoreHudAfterDialog(void);

/* ADDRESS: GOLDTL 0x005944d0 */
/* ADDRESS: GOLD 0x0058be40 */
/* ADDRESS: GOLDDE 0x0058bd60 */
/* ADDRESS: GOLDDETL 0x00579f90 */
unsigned int d2_RunProduktionDialog(unsigned char* building)
{
	int window;
	int item;
	int entry;
	int count;
	int idx;
	int limit;
	int i;
	int panel;
	unsigned int id;

	unsigned int v34;

	int listControl;
	int rect1;
	int rect2;
	int list[1];
	char tmpl[0xf8];

	idx = 1;
	if (d2_CheckOwnerBlocked(building)) {
		return 0;
	}
	d2_DispatchTutorialInput(0x1f, 0, 0, 0);
	window = d2_LoadForm(0, 0, str_Handel_Handel_PRODUKTION);
	d2_CenterDialogWindows(window);
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building].category == 0x1e) {
		d2_InitPlayerBar(building, 2);
	}
	else {
		d2_InitPlayerBar(building, 0);
	}
	d2_SetForm(window, 3);
	io_AppendText((char*) (0xb7));
	d2_ResetBuildingUiSlots();
	count = 0;
	d2_SetForm(window, 0);
	id = 0x70b;
	{
		char* t;

		t = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
		if (*t == 0x13 || *t == 0x04 || *t == 0x10) {
			id = 0x72f;
		}
		else if (*t == 0x08 || *t == 0x0e) {
			id = 0x70f;
		}
		else if (*t == 0x06) {
			id = 0x713;
		}
		else if (*t == 0x16) { /* NOLINT(bugprone-branch-clone): the native chain sets this id in two arms. */
			id = 0x717;
		}
		else if (*t == 0x0d || *t == 0x0c || *t == 0x0b) {
			id = 0x717;
		}
	}
	d2_DrawPanelFrame(d2_CurrentWindowId, id, 0x742);
	d2_CreateWindowScrollbar(
		0x270,
		0x15e,
		d2_CurrentWindowId,
		d2_GetFormWindow(window, 2),
		0x78,
		&rect2,
		&rect1,
		&listControl
	);
	((D2_GUI_CONTROL*) d2_Controls)[listControl].font = 0x54;
	d2_SetOverlayAnimation(0, 0);
	do {
		int any;
		int* r;

		d2_SetForm(window, 2);
		limit = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (!limit) {
			return 0;
		}
		entry = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (!entry) {
			return 0;
		}
		if (d2_DialogButtonAction != -1 && he_ActivePromptActorId == window) {
			any = 0;
			r = (int*) PROD_WORKER_SELECTED;
			do {
				if ((int) r >= PROD_WORKER_SELECTED_END || r[-4] == 0xffff) {
					break;
				}
				if (*r) {
					any = 1;
				}
				r += 10;
			} while (!any);
			{
				for (panel = 0; panel < count; panel++) {
					if (d2_CurrentElementId == PANEL_ROW(panel).control_id) {
						if (!(any)) {
							r = (int*) PROD_WORKER_IDS;
							do {
								int base;
								unsigned char* obj;

								if (*r == 0xffff) {
									break;
								}
								base = *r * 0x21c;
								obj = *(unsigned char**) (base + PROD_ENTITY_INSTANCE);
								if (obj && *obj == 0x04 && *(int*) (obj + 0x10) == *(int*) (building + 1) &&
									!(*(unsigned int*) (base + PROD_ENTITY_FLAGS) & 0x800) &&
									*(unsigned short*) (obj + 0xac) == PANEL_ROW(panel).product_id) {
									*(unsigned char*) (base + PROD_ENTITY_UPDATE) = 1;
								}
								r += 10;
							} while ((int) r < PROD_WORKER_END);
						}
						else {
							int ok;
							int rec;
							unsigned char* slot;

							ok = 1;
							item = PANEL_ROW(panel).product_id;
							rec = (int) lpObjektePROT + item * 0x40;
							slot = (unsigned char*) (item + rec);
							if (!(gm_eval_SlotVoll(entry, item, *(unsigned short*) (slot + 0x36)))) {
								unsigned char kind;

								kind = *slot;
								if (kind != '%' && kind != 0x17) {
									d2_ShowModalMessageBox(*(int*) PROD_MESSAGE_FULL, 0);
								}
								else {
									d2_ShowModalMessageBox(*(int*) PROD_MESSAGE_TYPE, 0);
								}
							}
							else {
								int k;
								unsigned short* q;

								k = 0;
								q = (unsigned short*) (slot + 0x2e);
								do {
									unsigned short val;

									val = *q;
									if (!val) {
										break;
									}
									if (val != 0xffff) {
										int got;

										got = gm_QueryEntities(((OBJECT_INSTANCE*) entry)->children, 1, 0, val);
										if (!got || ((OBJECT_INSTANCE*) got)->quantity < (int) q[-4]) {
											ok = 0;
										}
									}
									k++;
									q++;
								} while (k < 4);
								if (!(ok)) {
									d2_ShowModalMessageBox(*(int*) PROD_MESSAGE_MATERIALS, 0);
								}
								else {
									int found;

									ok = 0;
									found = he_StartHandlungSearch(2, ok, 4, 3, *(int*) (building + 1));
									do {
										if (found == ok) {
											break;
										}
										if (*(unsigned short*) (found + 0xac) == PANEL_ROW(panel).product_id) {
											goto found_row;
										}
										found = he_fn_Handlung();
									} while (found != ok);
									if (d2_DispatchTutorialEvent(
											0x20,
											(int) building,
											ok,
											PANEL_ROW(panel).product_id
										) == 1) {
										for (i = 0; i < 0x3e; i++) {
											*(int*) (tmpl + i * 4) = 0;
										}
										tmpl[0x04] = 4;
										if (*(unsigned short*) (building + 0x27) != 0xffff) {
											((HE_MESSAGE_HEADER*) tmpl)->f_8.u32 =
												*(unsigned int*) (*(unsigned short*) (building + 0x27) * 0x21c +
																  PROD_ENTITY_ID);
										}
										else {
											((HE_MESSAGE_HEADER*) tmpl)->f_8.u32 =
												*(unsigned int*) (gm_LocalPlayerSlot * 0x21c + PROD_ENTITY_ID);
										}
										v34 = *(unsigned int*) (building + 1);
										((HE_MESSAGE_HEADER*) tmpl)->game_time = *(int*) PROD_CLOCK_0;
										((HE_MESSAGE_HEADER*) tmpl)->game_time_hour.s32 = *(int*) PROD_CLOCK_4;
										((HE_MESSAGE_HEADER*) tmpl)->game_time_slice = *(int*) PROD_CLOCK_8;
										((HE_MESSAGE_HEADER*) tmpl)->game_time_tail.u16 =
											*(unsigned short*) PROD_CLOCK_12;
										*(unsigned short*) (tmpl + 0x58) = PANEL_ROW(panel).product_id;
										((HE_MESSAGE_HEADER*) tmpl)->f_c.s32 = v34;
										((HE_MESSAGE_HEADER*) tmpl)->f_10 = ok;
										((HE_MESSAGE_HEADER*) tmpl)->f_14 = ok;
										tmpl[0x36] = 1;
										*(int*) (tmpl + 0x5c) = 0xffffffff;
										*(int*) (tmpl + 0x68) = v34;
										*(int*) (tmpl + 0x6c) = ((OBJECT_INSTANCE*) entry)->entity_id.s32;
										found = cm_SendCopyEntityData(tmpl);
										if (found != -1) {
											do {
												if (cm_GetCommandStatus(found)) {
													break;
												}
												main_RunFrameLoop((void*) ok, 0x20007);
											} while (1);
										}
										found = cm_GetCommandResult(found);
										d2_DispatchTutorialInput(0x20, ok, ok, ok);
									}
								found_row:
									d3snd_PlayWorkerOrderVoice();
									r = (int*) PROD_WORKER_IDS;
									do {
										if (*r == 0xffff) {
											break;
										}
										if (r[4] != ok) {
											slot = (unsigned char*) *r;
											((void (*)(void*, int, int, int)) he_AssignActionSlot)(
												building,
												*(int*) PROD_PLAYER_SELECTION,
												(int) slot,
												found
											);
											*(unsigned char*) (*r * 0x21c + PROD_ENTITY_UPDATE) = 0;
										}
										r += 10;
									} while ((int) r < PROD_WORKER_END);
									if (found != ok && *(int*) (found + 0x70) == ok) {
										*(unsigned int*) (found + 0x70) = 1;
									}
								}
							}
						}
					}
				}
			}
		}
		if (io_RightButtonReleased) {
			any = 0;
			r = (int*) PROD_WORKER_SELECTED;
			while (!any) {
				if ((int) r >= PROD_WORKER_SELECTED_END || r[-4] == 0xffff) {
					break;
				}
				if (*r) {
					any = 1;
				}
				r += 10;
			}
			if (any) {
				r = (int*) PROD_WORKER_IDS;
				do {
					int slot;

					slot = *r;
					if (slot == 0xffff) {
						break;
					}
					r += 10;
					*(unsigned char*) (slot * 0x21c + PROD_ENTITY_UPDATE) = 0;
				} while ((int) r < PROD_WORKER_END);
			}
			else if (d2_CanCloseWindowDuringTutorial() == 1) {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		{
			OBJECT_INSTANCE* shop;
			int* cell;

			shop = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) limit)->children, 1, 5);
			if (shop) {
				cell = &PANEL_ROW(count).product_id;
				do {
					int k;

					if (shop->quantity > 1) {
						int dup;

						dup = 1;
						for (k = 0; dup && k < count; k++) {
							if (PANEL_ROW(k).product_id == shop->type.u16) {
								dup = 0;
							}
						}
						if (dup && (int) cell < PROD_ROW_LAST + 1) {
							count++;
							*cell = shop->type.u16;
							cell += 0x16;
						}
					}
					shop = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
				} while (shop);
			}
			{
				int p;
				int k;
				int got;

				for (p = 0; p < count; p++) {
					PANEL_ROW(p).producible = 0x7fffffff;
					for (k = 0; k < 4; k++) {
						PANEL_ROW(p).ingredient_ids[k] = PANEL_PROTO(p).ingredient_ids[k];
						PANEL_ROW(p).ingredient_amounts[k] = PANEL_PROTO(p).ingredient_amounts[k];
						if (PANEL_ROW(p).ingredient_ids[k] != 0) {
							got = gm_QueryEntities(
								((OBJECT_INSTANCE*) entry)->children,
								1,
								0,
								PANEL_ROW(p).ingredient_ids[k]
							);
							if (got == 0) {
								PANEL_ROW(p).producible = 0;
							}
							else {
								PANEL_ROW(p).producible =
									(PANEL_ROW(p).producible <
									 gm_GetMsgField(entry, got) / PANEL_PROTO(p).ingredient_amounts[k])
										? PANEL_ROW(p).producible
										: gm_GetMsgField(entry, got) / PANEL_PROTO(p).ingredient_amounts[k];
							}
						}
					}
					PANEL_ROW(p).producible = PANEL_PROTO(p).value_036 * PANEL_ROW(p).producible;
					got = gm_QueryEntities(((OBJECT_INSTANCE*) entry)->children, 1, 0, PANEL_ROW(p).product_id);
					if (got) {
						PANEL_ROW(p).stock = gm_GetMsgField(entry, got);
					}
					else {
						PANEL_ROW(p).stock = 0;
					}
				}
			}
			itoa(count, list, 10);
			d2_SetLabelText(listControl, list);
			((D2_GUI_CONTROL*) d2_Controls)[listControl].value_06c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[listControl].width = 0x30;
			d2_RenderProduktionStockRows(window, 2, count, entry, 0);
			if (idx) {
				d2_SetForm(window, 2);
				PROD_WINDOW(d2_CurrentWindowId).offset =
					PROD_WINDOW(d2_CurrentWindowId).step * (signed char) building[0x59];
				idx = 0;
			}
			d2_SyncWareProduktionSlotGrid(building, entry);
			d2_RefreshWorkshopInventoryGrids(window, 1, 0, building);
		}
	} while (main_RunFrameLoop((void*) d2_RunProduktionDialog, 0x677c7));
	d2_SetForm(window, 2);
	building[0x59] = (PROD_WINDOW(d2_CurrentWindowId).scroll + PROD_WINDOW(d2_CurrentWindowId).offset) /
					 PROD_WINDOW(d2_CurrentWindowId).step;
	d2_DestroyForm(window);
	d2_RestoreHudAfterDialog();
	d2_DispatchTutorialInput(0x1f, 0, 1, 0);
	return 0;
}
