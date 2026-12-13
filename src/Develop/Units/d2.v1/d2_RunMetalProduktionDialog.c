#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern int d2_CurrentWindowId;
extern char* lpObjektePROT;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int d2_DialogButtonAction;
extern int he_ActivePromptActorId;
extern int d2_CurrentElementId;
extern int sv_SelectedBuilding;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
extern int d2_ProduktionCategoryFilter;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned short gm_CollectedTradeItemCount;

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
int cm_SendCopyEntityData(void*);
int cm_GetCommandResult(int);
int main_RunFrameLoop(int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void gm_CollectTradeItemsByKind(char*);
int gm_GetMsgField(int, int);
void d2_SetLabelText(int, char*);
void d2_RenderProduktionStockRows(int, int, int, int, int);
void d2_SyncWareProduktionSlotGrid(char*, int);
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
	int c28;
	int c2c;
	int c30;
	unsigned short c34;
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
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5812a0: addresses read from its body (D18) */
#define ADDR_7E35E0 0x78b960
#define ADDR_779160 0x7214e0
#define FRAME_TOKEN 0x5812a0
#else
#define ADDR_7E35E0 0x7e35e0
#define ADDR_779160 0x779160
#define FRAME_TOKEN 0x59c000
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x5812a0: paired native operands (D18) */
#define ADDR_779164 0x7214e4
#define ADDR_779174 0x7214f4 /* table delta 0x57c80, as 0x779164/0x77918c */
#define ADDR_77918C 0x72150c
#define ADDR_779194 0x721514
#define ADDR_7791B0 0x721530
#define ADDR_7796E0 0x721a60
#define ADDR_7798C0 0x721c40
#define ADDR_7E30D0 0x78b450
#define ADDR_7E30E0 0x78b460
#define ADDR_7E35D0 0x78b950
#define ADDR_7F4CA4 0x79cd44
#define ADDR_7F4E1C 0x79cebc
#define ADDR_7F4E28 0x79cec8
#define ADDR_90D520 0x8b55c0
#define ADDR_10162E8 0xfbb748
#else
#define ADDR_779164 0x779164
#define ADDR_779174 0x779174
#define ADDR_77918C 0x77918c
#define ADDR_779194 0x779194
#define ADDR_7791B0 0x7791b0
#define ADDR_7796E0 0x7796e0
#define ADDR_7798C0 0x7798c0
#define ADDR_7E30D0 0x7e30d0
#define ADDR_7E30E0 0x7e30e0
#define ADDR_7E35D0 0x7e35d0
#define ADDR_7F4CA4 0x7f4ca4
#define ADDR_7F4E1C 0x7f4e1c
#define ADDR_7F4E28 0x7f4e28
#define ADDR_90D520 0x90d520
#define ADDR_10162E8 0x10162e8
#endif
/* ADDRESS: GOLDTL 0x0059c000 */
/* ADDRESS: GOLDDE 0x005812a0 */
int d2_RunMetalProduktionDialog(char* building)
{
	Req_59c000 req;
	char buf[8];
	int v15;
	int v16;
	int item;
	int h;
	int t;
	int found;
	int i;
	int k;
	int j;
	int m;
	int* rows;
	int any;
	int count;
	int q;
	int sel;
	int* p;
	int* ep;
	int* acc;
	char* row;

	if (d2_CheckOwnerBlocked((int) building)) {
		return 0;
	}
	h = d2_LoadForm(0, 0, "Handel\\Handel_PRODUKTION");
	d2_CenterDialogWindows(h);
	d2_InitPlayerBar(building, 0);
	d2_SetForm(h, 3);
	io_AppendText((char*) (0xcb));
	d2_ResetBuildingUiSlots();
	count = 0;
	d2_SetForm(h, 0);
	sel = d2_CurrentWindowId;
	p = (int*) (sel * 0x3cc);
	*(int*) (ADDR_10162E8 + (int) p) = 0xe;
	*(int*) (ADDR_10162E8 + (int) p + 4) = 0xe;
	*(int*) (ADDR_10162E8 + (int) p + 8) = 0xe;
	*(int*) (ADDR_10162E8 + (int) p + 12) = 0xe;
	d2_DrawPanelFrame(sel, 0x70b, 0x742);
	item = d2_GetFormWindow(h, 2, 0x78, &v16, &v15, &item);
	d2_CreateWindowScrollbar(0x270, 0x15e, d2_CurrentWindowId, item);
	*(unsigned int*) (&((D2_CONTROL_TL*) (d2_Controls))[item].font) = 0x54;
	do {
		d2_SetForm(h, 2);
		t = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (!t) {
			return 0;
		}
		q = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (!q) {
			return 0;
		}
		if ((d2_DialogButtonAction != -1) && (he_ActivePromptActorId == h)) {
			any = 0;
			p = (int*) ADDR_7E30E0;
			do {
				if ((int) p >= ADDR_7E35E0) {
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
				sel = count;
				i = d2_CurrentElementId;
				k = 0;
				rows = (int*) ADDR_7798C0;
				do {
					if (i == *(int*) (ADDR_779194 + k)) {
						if (any == 0) {
							p = (int*) ADDR_7E30D0;
							do {
								if (*p == 0xffff) {
									break;
								}
								row = *(char**) (*p * 0x21c + ADDR_7F4E1C);
								if (row && (*row == 4) && (*(int*) (row + 0x10) == *(int*) (building + 1)) &&
									(*(unsigned short*) (row + 0xac) == *(unsigned int*) (ADDR_779160 + k))) {
									*(char*) (*p * 0x21c + ADDR_7F4E28) = 1;
								}
								p += 10;
							} while ((int) p < ADDR_7E35D0);
						}
						else {
							found = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (building + 1));
							ep = rows;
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
								req.f8 = *(unsigned int*) (*(unsigned short*) (building + 0x27) * 0x21c + ADDR_7F4CA4);
							}
							else {
								req.f8 = *(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA4);
							}
							m = *(unsigned int*) (building + 1);
							req.c28 = gm_GameTime;
							req.c2c = gm_GameTimeHour;
							req.c30 = gm_GameTimeSliceDword;
							req.c34 = gm_GameTimeTailWord;
							req.id = *(unsigned short*) (ADDR_779160 + k);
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
							p = (int*) ADDR_7E30D0;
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
									*(char*) (*p * 0x21c + ADDR_7F4E28) = 0;
								}
								p += 10;
							} while ((int) p < ADDR_7E35D0);
							if (!*(int*) (found + 0x70)) {
								*(int*) (found + 0x70) = 1;
								i = d2_CurrentElementId;
							}
							else {
								i = d2_CurrentElementId;
							}
						}
					}
					for (j = 0; j < 4; j++) {
						if (i == *(int*) (ADDR_779164 + k + j * 4 + 0x38)) {
							if (*(int*) (ADDR_77918C + k) == j) {
								d2_ProduktionCategoryFilter = 0;
							}
							else {
								d2_ProduktionCategoryFilter = *(int*) (ADDR_779164 + k + j * 4);
							}
						}
					}
					k += 0x58;
					rows += 0x16;
				} while (--sel);
			}
		}
		if (io_RightButtonReleased) {
			any = 0;
			p = (int*) ADDR_7E30E0;
			while (1) {
				if ((int) p >= ADDR_7E35E0) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					any = 1;
				}
				p += 10;
				if (any) {
					break;
				}
			}
			if (any) {
				p = (int*) ADDR_7E30D0;
				do {
					if (*p == 0xffff) {
						break;
					}
					*(char*) (*p * 0x21c + ADDR_7F4E28) = 0;
					p += 10;
				} while ((int) p < ADDR_7E35D0);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		gm_CollectTradeItemsByKind(building);
		i = 0;
		if (count < 0x10) {
			p = (int*) ADDR_90D520;
			acc = (int*) (ADDR_779160 + count * 0x58);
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
					sel = count;
					found = 1;
					m = 0;
					rows = (int*) ADDR_779160;
					while (1) {
						if (m >= sel) {
							break;
						}
						if (*rows == *p) {
							found = 0;
						}
						m++;
						rows += 0x16;
						if (!found) {
							break;
						}
					}
					if (!found) {
						goto nextcand;
					}
					if ((int) acc < ADDR_7796E0) {
						*acc = *p;
						count++;
						acc += 0x16;
					}
				}
			nextcand:
				p++;
				i++;
			} while ((int) acc < ADDR_7796E0);
		}
		if (count > 0) {
			acc = (int*) ADDR_7791B0;
			sel = count;
			do {
				*acc = 0x7fffffff;
				for (j = 0; j < 4; j++) {
					acc[-19 + j] = (unsigned short) ((OBJECT_PROTOTYPE*) lpObjektePROT)[acc[-20]].ingredient_ids[j];
					acc[-15 + j] = (unsigned short) ((OBJECT_PROTOTYPE*) lpObjektePROT)[acc[-20]].ingredient_amounts[j];
					if (!acc[-19 + j]) {
						continue;
					}
					m = gm_QueryEntities(*(unsigned int*) (q + 0x14), 1, 0, acc[-19 + j]);
					if (m == 0) {
						*acc = 0;
					}
					else {
						*acc =
							(*acc < gm_GetMsgField(q, m) / acc[-15 + j]) ? *acc : gm_GetMsgField(q, m) / acc[-15 + j];
					}
				}
				*acc = ((OBJECT_PROTOTYPE*) lpObjektePROT)[acc[-20]].value_036 * *acc;
				m = gm_QueryEntities(*(unsigned int*) (q + 0x14), 1, 0, acc[-20]);
				if (m) {
					acc[1] = gm_GetMsgField(q, m);
				}
				else {
					acc[1] = 0;
				}
				acc += 0x16;
			} while (--sel);
		}
		itoa(count, buf, 10);
		d2_SetLabelText(item, buf);
		d2_RenderProduktionStockRows(h, 2, count, q, 2);
		d2_SyncWareProduktionSlotGrid(building, q);
		d2_RefreshWorkshopInventoryGrids(h, 1, 0, building);
	} while (main_RunFrameLoop(FRAME_TOKEN, 0x677c7));
	d2_DestroyForm(h);
	d2_RestoreHudAfterDialog();
	return 0;
}
