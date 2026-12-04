#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_training_rows.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[16];
#include "Develop/DieGildeAddOn/game/client_data.h"
/*
 * Open the trade-goods dialogue for the object a0 and run its modal loop.
 * Creates (or reuses) the dialog slot, fills the four product rows and the
 * container list, then dispatches clicks until the dialog closes.
 */

extern char* g_item_def_table; /* 0x0099ec10 */
extern int g_14aba94;          /* 0x014aba94 */
extern int g_14aba98;          /* 0x014aba98 */
extern int g_14aba9c;          /* 0x014aba9c */
extern int g_14abaa0;          /* 0x014abaa0 */
extern int io_LeftButtonClicked;          /* 0x014ce8cc */
extern int io_RightButtonReleased;          /* 0x014ce8e0 */
extern int d2_HoveredWindow;          /* 0x0100f894 */
extern int d2_DialogButtonAction;          /* 0x0100f1dc */
#ifndef REBREW_GOLD
extern char* d2_Controls;          /* 0x01015ea0 */
#endif
extern int d2_CurrentElementId;           /* 0x0067d370 */
extern int d2_CurrentWindowId;           /* 0x00772514 */
extern unsigned char gm_ActiveTownIndex; /* 0x00773d75 */
#include "Develop/Units/d2.v1/client_dialog_state.h"           /* 0x00774654 */
extern int d2_TrainingRowCount;           /* 0x00775334 */
extern int main_LoopFlags;           /* 0x007e46ac */
extern char s_6ac7b0[];        /* 0x006ac7b0 */

int __cdecl d2_CheckOwnerBlocked(int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl d2_ShowModalMessageBox(int, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_ResetTrainingRows(int);
int __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl d2_ResetBuildingUiSlots(void);
int __cdecl d2_DrawPanelFrame(int, int, int);
int __cdecl d2_GetFormWindow(int, int);
int __cdecl d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int __cdecl d2_SyncWareProduktionSlotGrid(int, int);
int __cdecl d2_RefreshWorkshopInventoryGrids(int, int, int, int);
int __cdecl d2_SyncProduktionSlotGrid(int, int);
int __cdecl d2_GetControlValue(int);
WEAPON_SPEC* __cdecl gm_LookupWeaponSpec(int);
int* __cdecl gm_GetEquippedCombatGear(int);
int __cdecl gm_CheckBuildingCategoryForItem(void*, int);
int __cdecl cm_SendSellObjekt(int, int, int, int, char, int);
int __cdecl d2_CreateGuiWindow(int, int, int, ...);
void __cdecl cm_StepCommandQueue(void);
void __cdecl d2_ClearSelectedControl(void);
int __cdecl ch_UpdateHeldObjectAttachment(int);
int __cdecl d2_UpdateTrainingRows(int, int);
int __cdecl d2_SetLabelText(int, char*);
int __cdecl d2_DestroyForm(int);
int __cdecl main_RunFrameLoop(int, int);
int __cdecl __itoa(int, char*, int);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x005c72f0 */
/* ADDRESS: GOLDDE 0x005a9190 */
void __cdecl d2_RunEquipmentDialog(int objectArg)
{
	int v7;
	int v8;
	int v9buf[1];
	int v10[1];
	char v11[256];
	int v13;
	int v14;
	int v15;
	int v16;
	int v17;
	int v18;
	int v19;
	int v20;
	int v21;
	int v22;
	int v23;
	int v24;
	int v25; int selected;
	OBJECT_INSTANCE* p;
	char* def;
	char* list;
	int* p4;
	int* rec;
	int win;

	v7 = objectArg;
	v15 = 0;
	v8 = -1;
	if (d2_CheckOwnerBlocked(objectArg) != 0) {
		return;
	}
	v18 = (main_LoopFlags & 0x10000) != 0 ? 0x7d6c6 : 0x677c7;


	p = gm_QueryEntities(*(int*) (v7 + 0x5d), 2, 0, 0x2a, 6);
	if (p == 0) {
		p = gm_QueryEntities(*(int*) (v7 + 0x5d), 2, 0, 0x116, 6);
	}
	if (p == 0) {
		d2_ShowModalMessageBox(g_14aba98, 0);
		return;
	}
	win = d2_LoadForm(0, 0, s_6ac7b0);
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 3);
	io_AppendText((char*) (0x19db));
	d2_ResetTrainingRows(v7);
	d2_SetOverlayAnimation(0, 0);
	d2_ResetBuildingUiSlots();
	d2_SetForm(win, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x72f, 0);
	d2_CreateWindowScrollbar(0x270, 0x15c, d2_CurrentWindowId,
			d2_GetFormWindow(win, 2), 0x78, v10, v9buf, &v8);
	((D2_CONTROL_TL*) (d2_Controls))[v8].font = 0x54;
	def = g_item_def_table + (unsigned int) p->type.u16 * 0x41;
	v16 = win * 0xaf;
label_5c7466:
	v7 = objectArg;
	if (p->type.u16 != 0x116 && *def != 0x11) {
		if (*def == 0x05) {
			v15 = d2_SyncWareProduktionSlotGrid(objectArg, (int) p);
			d2_RefreshWorkshopInventoryGrids(win, 1, 1, v7);
		}
	} else {
		v15 = d2_SyncProduktionSlotGrid(objectArg, (int) p);
		d2_DrawProduktionSlotGrid(win, 1, 1, v7, (int) p);
	}
	if (d2_DialogButtonAction != -1 && v15 != 0) {
		v7 = 0;
		p4 = (int*) ((int) d2_TrainingRows + 0x8);
		for (;;) {
			if (p4[-2] != 0 && *p4 == d2_CurrentElementId) {
				selected = d2_TrainingRows[v7].entity;
				if (selected != 0) {
					cm_BeginCommandSync();
					d2_ClearSelectedControl();
					for (v7 = 0; v7 < 16; v7++) {
						if (d2_StockUiSlots[v7].x10 != -1 && d2_GetControlValue(d2_StockUiSlots[v7].x10) != 0) {
							if (gm_LookupWeaponSpec(d2_StockUiSlots[v7].x0) != 0) {
								if (*gm_GetEquippedCombatGear(selected) != 0) {
									d2_ShowModalMessageBox(g_14aba9c, 4);
									continue;
								}
								v13 = d2_StockUiSlots[v7].x0;
								if (gm_CheckBuildingCategoryForItem((void*) selected, v13) != 0) {
									cm_SendSellObjekt(*(int*) (selected + 4), p->entity_id.s32,
											v13, 1, gm_ActiveTownIndex, 0);
									d2_CreateGuiWindow(d2_StockUiSlots[v7].x10, 0, d2_StockUiSlots[v7].x30,
											d2_GetControlValue(d2_StockUiSlots[v7].x10) - 1, 0);
									break;
								}
								d2_ShowModalMessageBox(g_14abaa0, 4);
								break;
							} else {
								d2_ShowModalMessageBox(g_14aba94, 0);
								break;
							}
						}
					}
					for (v7 = 0; v7 < 8; v7++) {
						if (d2_TradeCartUiSlots[v7].x10 != -1 && d2_GetControlValue(d2_TradeCartUiSlots[v7].x10) != 0) {
							if (gm_LookupWeaponSpec(d2_TradeCartUiSlots[v7].x0) != 0) {
								v13 = d2_TradeCartUiSlots[v7].x0;
								if (gm_CheckBuildingCategoryForItem((void*) selected, v13) != 0) {
									cm_SendSellObjekt(*(int*) (selected + 4), p->entity_id.s32,
											v13, 1, gm_ActiveTownIndex, 0);
									d2_CreateGuiWindow(d2_TradeCartUiSlots[v7].x10, 0, d2_TradeCartUiSlots[v7].x30,
											d2_GetControlValue(d2_TradeCartUiSlots[v7].x10) - 1, 0);
									break;
								}
								d2_ShowModalMessageBox(g_14abaa0, 0);
								break;
							} else {
								d2_ShowModalMessageBox(g_14aba94, 0);
								break;
							}
						}
					}
					cm_EndCommandSync();
					while (cm_AreQueuedCommandsDone() == 0) {
						cm_StepCommandQueue();
					}
					ch_UpdateHeldObjectAttachment(selected);
				}
				break;
			}
			p4 += 0x10;
			v7 += 1;
			if ((int) p4 >= (int) d2_TrainingRows + 0x808) {
				break;
			}
		}
	}
	v7 = d2_UpdateTrainingRows(win, 2);
	if (d2_HoveredWindow == d2_Forms[win].wins[1] && v7 != 0 && io_LeftButtonClicked != 0) {
		cm_BeginCommandSync();
		p4 = (int*) ((int) d2_TrainingRows + 0x0);
		do {
			if (*p4 != 0) {
				int* q;
				int n;
				q = &p4[4];
				n = 6;
				do {
					if (*q != -1 && d2_GetControlValue(*q) != 0) {
						cm_SendSellObjekt(p->entity_id.s32, *(int*) (*p4 + 4),
								q[1], 1,
								gm_ActiveTownIndex,
								0);
					}
					q += 2;
					n -= 1;
				} while (n != 0);
			}
			p4 += 0x10;
		} while ((int) p4 < ((int) d2_TrainingRows + 0x800));
		cm_EndCommandSync();
		v7 = cm_AreQueuedCommandsDone();
		while (v7 == 0) {
			cm_StepCommandQueue();
			v7 = cm_AreQueuedCommandsDone();
		}
		p4 = (int*) ((int) d2_TrainingRows + 0x0);
		do {
			if (*p4 != 0) {
				ch_UpdateHeldObjectAttachment(*p4);
			}
			p4 += 0x10;
		} while ((int) p4 < ((int) d2_TrainingRows + 0x800));
	}
	__itoa(d2_TrainingRowCount, v11, 10);
	d2_SetLabelText(v8, v11);
	if (io_RightButtonReleased != 0) {
		if (CountDisplayCounters() == 0) {
			d2_DialogCloseRequested = 1;
		} else {
			int* q;
			ResetDisplayCounters();
			q = (int*) ((int) d2_StockUiSlots + 0x10);
			do {
				v7 = *q;
				if (v7 != -1 && d2_GetControlValue(v7) != 0) {
					d2_CreateGuiWindow(*q, 0, q[8], 0, 0);
				}
				q += 0xe;
			} while ((int) q < ((int) d2_StockUiSlots + 0x390));
			q = (int*) ((int) d2_TradeCartUiSlots + 0x10);
			do {
				v7 = *q;
				if (v7 != -1 && d2_GetControlValue(v7) != 0) {
					d2_CreateGuiWindow(*q, 0, q[8], 0, 0);
				}
				q += 0xe;
			} while ((int) q < ((int) d2_TradeCartUiSlots + 0x1d0));
			p4 = (int*) ((int) d2_TrainingRows + 0x10);
			do {
				if (p4[-4] != 0) {
					int* q2;
					int n;
					v7 = 6;
					q2 = p4;
					do {
						if (*q2 != -1) {
							d2_CreateGuiWindow(*q2, 0, 0, 0);
						}
						q2 += 2;
						v7 -= 1;
					} while (v7 != 0);
				}
				p4 += 0x10;
			} while ((int) p4 < (int) d2_TrainingRows + 0x810);
		}
	}
	v7 = main_RunFrameLoop((int) d2_RunEquipmentDialog, v18);
	if (v7 != 0) {
		goto label_5c7466;
	}
	d2_DestroyForm(win);
	d3_EndCameraAndUiMode();
}
