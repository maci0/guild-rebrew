#include "Develop/DieGildeAddOn/game/he_message_header.h"
#if defined(REBREW_GOLDDE)
#define PROD_WORKER_IDS 0x78b450
#define PROD_WORKER_END 0x78b950
#define PROD_WORKER_SELECTED 0x78b460
#define PROD_WORKER_SELECTED_END 0x78b960
#define PROD_ENTITY_INSTANCE 0x79cebc
#define PROD_ENTITY_FLAGS 0x79cf08
#define PROD_ENTITY_UPDATE 0x79cec8
#define PROD_ENTITY_ID 0x79cd44
#define PROD_CLOCK_0 0x79cca0
#define PROD_CLOCK_4 0x79cca4
#define PROD_CLOCK_8 0x79cca8
#define PROD_CLOCK_12 0x79ccac
#define PROD_PLAYER_SELECTION 0x71d7e8
#define PROD_ROWS 0x7214e0
#define PROD_ROW_CONTROL 0x721514
#define PROD_ROW_LAST 0x721a5f
#define PROD_ROW_STOCK 0x721530
#define PROD_MESSAGE_FULL 0x144a57c
#define PROD_MESSAGE_TYPE 0x144a578
#define PROD_MESSAGE_MATERIALS 0x144a580
#define PROD_WINDOW_OFFSET 0xfbb5f8
#define PROD_WINDOW_SCROLL 0xfbb600
#define PROD_WINDOW_LIMIT 0xfbb614
#else
#define PROD_WORKER_IDS 0x7e30d0
#define PROD_WORKER_END 0x7e35d0
#define PROD_WORKER_SELECTED 0x7e30e0
#define PROD_WORKER_SELECTED_END 0x7e35e0
#define PROD_ENTITY_INSTANCE 0x7f4e1c
#define PROD_ENTITY_FLAGS 0x7f4e68
#define PROD_ENTITY_UPDATE 0x7f4e28
#define PROD_ENTITY_ID 0x7f4ca4
#define PROD_CLOCK_0 0x7f4c00
#define PROD_CLOCK_4 0x7f4c04
#define PROD_CLOCK_8 0x7f4c08
#define PROD_CLOCK_12 0x7f4c0c
#define PROD_PLAYER_SELECTION 0x7746cc
#define PROD_ROWS 0x779160
#define PROD_ROW_CONTROL 0x779194
#define PROD_ROW_LAST 0x7796df
#define PROD_ROW_STOCK 0x7791b0
#define PROD_MESSAGE_FULL 0x14a561c
#define PROD_MESSAGE_TYPE 0x14a5618
#define PROD_MESSAGE_MATERIALS 0x14a5620
#define PROD_WINDOW_OFFSET 0x1016198
#define PROD_WINDOW_SCROLL 0x10161a0
#define PROD_WINDOW_LIMIT 0x10161b4
#endif
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
extern int d2_DialogButtonAction, io_RightButtonReleased, d2_CurrentElementId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* Runs the town trade/settlement dialog: opens the window, collects the shop
   list, draws the goods rows and processes input until the player closes it. */
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct { unsigned char kind; unsigned char unknown01[0x24c]; } BUILDING_ROW;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern char str_Handel_Handel_PRODUKTION[25];

int d2_CheckOwnerBlocked(void*);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_LoadForm(int, int, char*);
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
int d2_DispatchTutorialEvent(int, void*, int, unsigned int);
int cm_SendCopyEntityData(void*);
int main_RunFrameLoop(void*, int);
int cm_GetCommandResult(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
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
/* ADDRESS: GOLDDE 0x00579f90 */
unsigned int d2_RunProduktionDialog(unsigned char* building)
{
	int window;
	int saved;
	int item;
	int entry;
	int count;
	int idx;
	int limit;
	int i;
	int n;
	volatile int row;
	int rowsLeft;
	unsigned int id;

	unsigned int v34;

	int listControl;
	int rect1;
	int rect2;
	int list[1];
	char tmpl[0xf8];

	idx = 1;
	item = d2_CheckOwnerBlocked(building);
	if (item) {
		return 0;
	}
	d2_DispatchTutorialInput(0x1f, 0, 0, 0);
	window = d2_LoadForm(0, 0, str_Handel_Handel_PRODUKTION);
	saved = window;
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
		unsigned char* prow;
		unsigned char cat;

		prow = (unsigned char*) ((int) lpGebaeudePROT + *building + *building * 0x24c);
		cat = *prow;
		if (cat == 0x13 || cat == 0x04 || cat == 0x10) {
			id = 0x72f;
		}
		else if (cat == 0x08 || cat == 0x0e) {
			id = 0x70f;
		}
		else if (cat == 0x06) {
			id = 0x713;
		}
		else if (cat == 0x16) {
			id = 0x717;
		}
		else if (cat == 0x0d || cat == 0x0c || cat == 0x0b) {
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
	*(unsigned int*) ((int) d2_Controls + 0x84 + listControl * 0x2f4) = 0x54;
	d2_SetOverlayAnimation(0, 0);
	while (1) {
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
			if (0 < count) {
				row = 0;
				rowsLeft = count;
				do {
					if (d2_CurrentElementId == *(int*) (row + PROD_ROW_CONTROL)) {
						if (!(any)) {
							int* r2;

							r2 = (int*) PROD_WORKER_IDS;
							do {
								int base;
								unsigned char* obj;

								if (*r2 == 0xffff) {
									break;
								}
								base = *r2 * 0x21c;
								obj = *(unsigned char**) (base + PROD_ENTITY_INSTANCE);
								if (obj && *obj == 0x04 && *(int*) (obj + 0x10) == *(int*) (building + 1) &&
									!(*(unsigned int*) (base + PROD_ENTITY_FLAGS) & 0x800) &&
									*(unsigned short*) (obj + 0xac) == *(unsigned int*) (row + PROD_ROWS)) {
									*(unsigned char*) (base + PROD_ENTITY_UPDATE) = 1;
								}
								r2 += 10;
							} while ((int) r2 < PROD_WORKER_END);
						}
						else {
							int ok;
							int rec;
							int handle;
							unsigned char* slot;
							int row2;

							ok = 1;
							item = *(int*) (row + PROD_ROWS);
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
										if (!got) {
											ok = 0;
										}
										else if (((OBJECT_INSTANCE*) got)->f_e < (int) q[-4]) {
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
									row2 = row;
									while (found != ok &&
										   *(unsigned short*) (found + 0xac) != *(unsigned int*) (row + PROD_ROWS)) {
										if (*(unsigned short*) (found + 0xac) == *(unsigned int*) (row2 + PROD_ROWS)) {
											goto found_row;
										}
										found = he_fn_Handlung();
									}
									if (d2_DispatchTutorialEvent(
											0x20,
											building,
											ok,
											*(unsigned int*) (row2 + PROD_ROWS)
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
										((HE_MESSAGE_HEADER*) tmpl)->f_28 = *(int*) PROD_CLOCK_0;
										((HE_MESSAGE_HEADER*) tmpl)->f_2c.s32 = *(int*) PROD_CLOCK_4;
										((HE_MESSAGE_HEADER*) tmpl)->f_30 = *(int*) PROD_CLOCK_8;
										((HE_MESSAGE_HEADER*) tmpl)->f_34.u16 = *(unsigned short*) PROD_CLOCK_12;
										*(unsigned short*) (tmpl + 0x58) = *(unsigned short*) (row2 + PROD_ROWS);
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
					row += 0x58;
					rowsLeft--;
				} while (rowsLeft);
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
			n = count;
			if (shop) {
				cell = (int*) (count * 0x58 + PROD_ROWS);
				do {
					int dup;
					int k;

					dup = shop->f_e > 1;
					if (dup) {
						for (k = 0; dup && k < count; k++) {
							if (*(int*) (PROD_ROWS + k * 0x58) == (int) shop->type.u16) {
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
				n = count;
			}
			if (0 < n) {
				int* r3;
				int rows;

				r3 = (int*) PROD_ROW_STOCK;
				rows = count;
				do {
					int* cells;
					int off;
					int got;

					cells = r3 - 0x13;
					*r3 = 0x7fffffff;
					for (off = 0x26; off < 0x2e; off += 2, cells++) {
						item = r3[-0x14];
						*cells = *(unsigned short*) (item + off + item * 0x40 + (int) lpObjektePROT + 8);
						item = r3[-0x14];
						cells[4] = *(unsigned short*) (item + off + item * 0x40 + (int) lpObjektePROT);
						if (*cells) {
							got = gm_QueryEntities(((OBJECT_INSTANCE*) entry)->children, 1, 0, *cells);
							if (!(got)) {
								*r3 = 0;
							}
							else {
								*r3 = *r3 < gm_GetMsgField(entry, got) /
												  *(unsigned short*) (r3[-0x14] + off + r3[-0x14] * 0x40 +
																	  (int) lpObjektePROT)
										  ? *r3
										  : gm_GetMsgField(entry, got) /
												*(unsigned short*) (r3[-0x14] + off + r3[-0x14] * 0x40 +
																	(int) lpObjektePROT);
							}
						}
					}
					item = r3[-0x14];
					*r3 = *(unsigned short*) (item + item * 0x40 + 0x36 + (int) lpObjektePROT) * *r3;
					got = gm_QueryEntities(((OBJECT_INSTANCE*) entry)->children, 1, 0, r3[-0x14]);
					if (got) {
						r3[1] = gm_GetMsgField(entry, got);
					}
					else {
						r3[1] = 0;
					}
					r3 += 0x16;
					rows--;
				} while (rows);
			}
			itoa(n, list, 10);
			d2_SetLabelText(listControl, list);
			window = saved;
			*(unsigned int*) ((int) d2_Controls + 0x6c + listControl * 0x2f4) = 1;
			*(unsigned int*) ((int) d2_Controls + 0x18 + listControl * 0x2f4) = 0x30;
			d2_RenderProduktionStockRows(saved, 2, n, entry, 0);
			if (idx) {
				d2_SetForm(saved, 2);
				idx = 0;
				*(int*) (d2_CurrentWindowId * 0x3cc + PROD_WINDOW_OFFSET) =
					*(int*) (d2_CurrentWindowId * 0x3cc + PROD_WINDOW_LIMIT) * (signed char) building[0x59];
			}
			d2_SyncWareProduktionSlotGrid(building, entry);
			d2_RefreshWorkshopInventoryGrids(saved, 1, 0, building);
			if (!main_RunFrameLoop((void*) d2_RunProduktionDialog, 0x677c7)) {
				d2_SetForm(saved, 2);
				building[0x59] =
					((*(int*) (d2_CurrentWindowId * 0x3cc + PROD_WINDOW_SCROLL) +
					  *(int*) (d2_CurrentWindowId * 0x3cc + PROD_WINDOW_OFFSET)) /
					 *(int*) (d2_CurrentWindowId * 0x3cc + PROD_WINDOW_LIMIT));
				d2_DestroyForm(saved);
				d2_RestoreHudAfterDialog();
				d2_DispatchTutorialInput(0x1f, 0, 1, 0);
				return 0;
			}
		}
	}
}
