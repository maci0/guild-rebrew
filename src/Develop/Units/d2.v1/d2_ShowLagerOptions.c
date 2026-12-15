#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* Reconstructed from native disassembly; stack slots bound to the native frame offsets. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <math.h>
extern char str_Handel_Handel_Lageroptionen[28];

int d2_SetControlText();
int d2_LoadForm();
int d2_CenterDialogWindows();
int d2_DestroyForm();
int d2_SetSlotVisibility();
int d2_SetElementEnabled();
int d2_SetForm();
int d2_SetOverlayAnimation();
int cm_GetCommandStatus();
int cm_RequestMoveCredits();
int cm_SendCopyEntityData();
int gm_QueryEntities();
int gm_GetEntityTableEntry();
int gm_SumQueryEntryValues();
int io_AppendText(char*, ...);
int io_FormatTextBuffer();
int d2_CheckOwnerBlocked();
int gm_CheckEntityStock();
int d2_ShowModalMessageBox();
int d3_EndCameraAndUiMode();
int d2_CreateButtonRow();
int d2_DrawPanelFrame();
int cm_StepCommandQueue();
int main_RunFrameLoop();
int he_fn_Handlung();
int he_StartHandlungSearch();
int d2_DispatchTutorialInput();
int d2_CanCloseWindowDuringTutorial();
int d2_ResetBuildingUiSlots();
int d2_SyncWareProduktionSlotGrid();
int d2_RefreshWorkshopInventoryGrids();
int d2_SyncProduktionSlotGrid();
int d2_RunRoomSlotDialog();

#define v23 (*(int*) (frame + 0x1c))
#define v28 (*(int*) (frame + 0x0))
#define v29 (*(int*) (frame + 0x8))
#define v30 (*(int*) (frame + 0x20))
#define v31 (*(char*) (frame + 0x40))
#define v32 (*(unsigned int*) (frame + 0x44))
#define v33 (*(unsigned int*) (frame + 0x48))
#define v34 (*(unsigned int*) (frame + 0x64))
#define v35 (*(unsigned int*) (frame + 0x68))
#define v36 (*(unsigned int*) (frame + 0x6c))
#define v37 (*(unsigned short*) (frame + 0x70))
#define v38 (*(char*) (frame + 0x72))
#define v39 (*(unsigned int*) (frame + 0x94))
#define v40 (*(unsigned int*) (frame + 0x98))
#define v41 (*(unsigned int*) (frame + 0x9c))
#define v42 (*(char*) (frame + 0x138))
#define v43 (*(unsigned int*) (frame + 0x13c))
#define v44 (*(unsigned int*) (frame + 0x140))
#define v45 (*(unsigned int*) (frame + 0x15c))
#define v46 (*(unsigned int*) (frame + 0x160))
#define v47 (*(unsigned int*) (frame + 0x164))
#define v48 (*(unsigned short*) (frame + 0x168))
#define v49 (*(char*) (frame + 0x16a))
#define v50 (*(unsigned int*) (frame + 0x18c))
#define v51 (*(unsigned int*) (frame + 0x190))
#define v52 (*(unsigned int*) (frame + 0x194))
#define v53 (*(char*) (frame + 0x230))
#define v54 (*(unsigned int*) (frame + 0x234))
#define v55 (*(unsigned int*) (frame + 0x238))
#define v56 (*(unsigned int*) (frame + 0x254))
#define v57 (*(unsigned int*) (frame + 0x258))
#define v58 (*(unsigned int*) (frame + 0x25c))
#define v59 (*(unsigned short*) (frame + 0x260))
#define v60 (*(char*) (frame + 0x262))
#define v61 (*(unsigned int*) (frame + 0x284))
#define v62 (*(unsigned int*) (frame + 0x288))
#define v18 (*(int*) (frame + 0x4))
#define v6 (*(int*) (frame + 0x14))
#define v7 (*(int*) (frame + 0x18))
#define v26 ((char*) (frame + 0x324))
#define v2 buildingRecord

/* Record blocks begin at 0x3c/0x134/0x22c; the 0x400-byte text buffer
   begins at 0x324. Keep the full 0x724-byte extent addressable. */

extern int gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5a05a0: addresses read from its body (D18) */
#define LAGER_ADDR(tl, de) (de)
#else
#define LAGER_ADDR(tl, de) (tl)
#endif
/* ADDRESS: GOLDTL 0x005be140 */
/* ADDRESS: GOLDDE 0x005a05a0 */
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId)
{
	unsigned int* v1;
	int v3;
	unsigned int dialogId;
	int v10;
	unsigned int v11;
	int v12;
	int v13;
	unsigned int* v14;
	unsigned int v15;
	unsigned int v19;
	OBJECT_INSTANCE* v4;
	unsigned int v8;
	int v9;
	int kind;
	unsigned char frame[0x718];
	v2 = buildingRecord;
	v3 = d2_CheckOwnerBlocked(buildingRecord);
	if (v3) {
		return;
	}
	kind = (unsigned char) *v2;
	v1 = (unsigned int*) ((*(int*) LAGER_ADDR(0x868050, 0x8100f0)) + kind);
	kind = kind + kind * 2;
	kind = kind << 4;
	kind = kind + (unsigned char) *v2;
	v3 = ownerEntityId;
	kind = kind + kind * 2;
	v18 = (int) v1 + kind * 4;
	if (!v3) {
		v3 = gm_QueryEntities(((BUILDING_RECORD*) buildingRecord)->object_list_head.u32, 1, 4, 2);
		if (v3) { /* branch-flip */
			v3 = *(int*) (v3 + 0x14);
		}
		else {
			v3 = ((BUILDING_RECORD*) buildingRecord)->object_list_head.s32;
		}
	}
	v4 = (OBJECT_INSTANCE*) gm_QueryEntities(v3, 2, 0, 0x2a, 6);
	if (((!v4) && (v4 = (OBJECT_INSTANCE*) gm_QueryEntities(v3, 2, 0, 0x116, 6), !v4)) &&
		(v4 = (OBJECT_INSTANCE*)
			 gm_QueryEntities(((BUILDING_RECORD*) buildingRecord)->object_list_head.u32, 2, 0, 0x2a, 6),
		 !v4)) {
		return;
	}
	d2_DispatchTutorialInput(0x1d, v2, 0, 0);
	dialogId = d2_LoadForm(0, 0, str_Handel_Handel_Lageroptionen);
	d2_CenterDialogWindows(dialogId);
	d2_SetForm(dialogId, 3);
	io_AppendText((char*) (0xfa));
	d2_SetForm(dialogId, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x740);
	d2_SetForm(dialogId, 4);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		&v23,
		2,
		(*(int*) LAGER_ADDR(0x14a570c, 0x144a66c)),
		(*(int*) LAGER_ADDR(0x14a5710, 0x144a670))
	);
	v29 = v23;
	v28 = v30;
	if (!((*(signed char*) LAGER_ADDR(0x7747b0, 0x71d8d0)) >= 0)) {
		d2_SetElementEnabled(v30, 0);
	}
	d2_ResetBuildingUiSlots();
	d2_SetOverlayAnimation(0, 0);
	do {
		v3 = he_StartHandlungSearch(2, 0, 0x12, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.u32);
		while (v3 && !*(int*) (v3 + 0xb0)) {
			v3 = he_fn_Handlung();
		}
		v19 = he_StartHandlungSearch(2, 0, 0x12, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.u32);
		while (v19 && !*(int*) (v19 + 0xb4)) {
			v19 = he_fn_Handlung();
		}
		v7 = he_StartHandlungSearch(2, 0, 0x13, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.u32);
		d2_SetForm(dialogId, 2);
		if (v4->type.s16 != 0x116) { /* branch-flip */
			io_AppendText((char*) (0xfe), (unsigned char) v4->f_1c.s16, *(unsigned char*) (v18 + 0x240));
			io_AppendText((char*) (0xff), 8000);
			if (v3) { /* branch-flip */
				io_AppendText((char*) (0x100), *(unsigned int*) (v3 + 0xb0));
			}
			else {
				io_AppendText((char*) (0x101));
			}
			io_AppendText((char*) (0x102), v4->f_1c.u8[1], *(unsigned char*) (v18 + 0x241));
			io_AppendText((char*) (0xff), 8000);
			if (v19) {
				io_AppendText((char*) (0x100), *(unsigned int*) (v19 + 0xb4));
			}
			else {
				io_AppendText((char*) (0x101));
			}
		}
		else {
			io_AppendText((char*) (0x104), (unsigned char) v4->f_1c.s16, *(unsigned char*) (v18 + 0x242));
			io_AppendText((char*) (0x105), 8000);
			if (v3) {
				io_AppendText((char*) (0x106), *(unsigned int*) (v3 + 0xb0));
			}
			else {
				io_AppendText((char*) (0x107));
			}
		}
		io_AppendText((char*) (0x103), v4->quantity + 0x107, 0x3200);
		if ((*(int*) LAGER_ADDR(0x100f1dc, 0xfb66d4)) != -1) {
			if (v29 == (*(int*) LAGER_ADDR(0x67d370, 0x627b78))) {
				v15 = v4->f_1c.u8[0];
				if (v3) {
					v15 += *(int*) (v3 + 0xb0);
				}
				v8 = v4->f_1c.u8[1];
				if (v19) {
					v8 += *(int*) (v19 + 0xb4);
				}
				v9 = d2_RunRoomSlotDialog((short*) v4, v2, v15, v8);
				gm_SumQueryEntryValues(
					*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) (gm_EntitySlotTable + 0x178))),
					gm_ActiveTownIndex
				);
				if (v9 == 1) {
					if (gm_CheckEntityStock(
							(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable),
							8000,
							gm_ActiveTownIndex
						)) {
						v11 = cm_RequestMoveCredits(
							0xffffffff,
							*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c +
											  ((int) (gm_EntitySlotTable + 4))),
							gm_ActiveTownIndex,
							8000
						);
						v12 = cm_GetCommandStatus(v11);
						while (!v12) {
							cm_StepCommandQueue();
							v12 = cm_GetCommandStatus(v11);
						}
						if (cm_GetCommandStatus(v11) == 1) {
							v12 = gm_GetEntityTableEntry(
								(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable)
							);
							if (v12) {
								*(int*) (v12 + 0x50) = *(int*) (v12 + 0x50) + 8000;
							}
							if (v3) {
								*(int*) (v3 + 0xb0) = *(int*) (v3 + 0xb0) + 1;
							}
							else {
								v12 = 0x3e;
								v14 = (unsigned int*) (frame + 0x3c);
								while (v12) {
									v1 = &v14[1];
									*v14 = 0;
									v12 -= 1;
									v14 = v1;
								}
								v31 = 0x12;
								v38 = 1;
								v40 = 1;
								v32 = *(unsigned int*) ((unsigned int) ((BUILDING_RECORD*) buildingRecord)
																->slot_index.u16 *
															0x21c +
														((int) (gm_EntitySlotTable + 4)));
								v41 = 0;
								v33 = ((BUILDING_RECORD*) buildingRecord)->entity_id.u32;
								v34 = (*(int*) ((int) &gm_GameTime));
								v35 = (*(int*) ((int) &gm_GameTimeHour));
								v36 = (*(int*) ((int) &gm_GameTimeSliceDword));
								v37 = (*(int*) ((int) &gm_GameTimeTailWord));
								v39 = v4->entity_id.u32;
								v14 = (unsigned int*) (frame + 0x3c);
								goto label_5be970;
							}
						}
					}
				}
				if (v9 == 2) {
					if (gm_CheckEntityStock(
							(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable),
							8000,
							gm_ActiveTownIndex
						)) {
						v11 = cm_RequestMoveCredits(
							0xffffffff,
							*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c +
											  ((int) (gm_EntitySlotTable + 4))),
							gm_ActiveTownIndex,
							8000
						);
						v12 = cm_GetCommandStatus(v11);
						while (!v12) {
							cm_StepCommandQueue();
							v12 = cm_GetCommandStatus(v11);
						}
						if (cm_GetCommandStatus(v11) == 1) {
							v12 = gm_GetEntityTableEntry(
								(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable)
							);
							if (v12) {
								*(int*) (v12 + 0x50) = *(int*) (v12 + 0x50) + 8000;
							}
							if (v19) {
								*(int*) (v19 + 0xb4) = *(int*) (v19 + 0xb4) + 1;
							}
							else {
								v12 = 0x3e;
								v14 = (unsigned int*) (frame + 0x134);
								while (v12) {
									v1 = &v14[1];
									*v14 = 0;
									v12 -= 1;
									v14 = v1;
								}
								v42 = 0x12;
								v47 = (*(int*) ((int) &gm_GameTimeSliceDword));
								v49 = 1;
								v51 = 0;
								v52 = 1;
								v43 = *(unsigned int*) ((unsigned int) ((BUILDING_RECORD*) buildingRecord)
																->slot_index.u16 *
															0x21c +
														((int) (gm_EntitySlotTable + 4)));
								v44 = ((BUILDING_RECORD*) buildingRecord)->entity_id.u32;
								v45 = (*(int*) ((int) &gm_GameTime));
								v46 = (*(int*) ((int) &gm_GameTimeHour));
								v48 = (*(int*) ((int) &gm_GameTimeTailWord));
								v50 = v4->entity_id.u32;
								v14 = (unsigned int*) (frame + 0x134);
							label_5be96f:
							label_5be970:
								cm_SendCopyEntityData(v14);
							}
						}
					}
				}
			}
			else { /* branch-flip */
				if (((v28 == (*(int*) LAGER_ADDR(0x67d370, 0x627b78))) &&
					 ((*(signed char*) LAGER_ADDR(0x7747b0, 0x71d8d0)) >= 0)) &&
					gm_CheckEntityStock(
						(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable),
						0x3200,
						gm_ActiveTownIndex
					)) {
					io_FormatTextBuffer(v26, 0x113, 0x3200);
					v13 = d2_ShowModalMessageBox(v26, 0x101);
					if (v13) {
						v11 = cm_RequestMoveCredits(
							0xffffffff,
							*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c +
											  ((int) (gm_EntitySlotTable + 4))),
							gm_ActiveTownIndex,
							0x3200
						);
						v12 = cm_GetCommandStatus(v11);
						while (!v12) {
							cm_StepCommandQueue();
							v12 = cm_GetCommandStatus(v11);
						}
						if (cm_GetCommandStatus(v11) == 1) {
							v12 = gm_GetEntityTableEntry(
								(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable)
							);
							if (v12) {
								*(int*) (v12 + 0x50) = *(int*) (v12 + 0x50) + 0x3200;
							}
							if (v7) {
								*(int*) (v7 + 0xb0) = *(int*) (v7 + 0xb0) + 1;
							}
							else {
								v12 = 0x3e;
								v14 = (unsigned int*) (frame + 0x22c);
								while (v12) {
									v1 = &v14[1];
									*v14 = 0;
									v12 -= 1;
									v14 = v1;
								}
								v53 = 0x13;
								v60 = 1;
								v62 = 1;
								v54 = *(unsigned int*) ((unsigned int) ((BUILDING_RECORD*) buildingRecord)
																->slot_index.u16 *
															0x21c +
														((int) (gm_EntitySlotTable + 4)));
								v55 = ((BUILDING_RECORD*) buildingRecord)->entity_id.u32;
								v56 = (*(int*) ((int) &gm_GameTime));
								v57 = (*(int*) ((int) &gm_GameTimeHour));
								v58 = (*(int*) ((int) &gm_GameTimeSliceDword));
								v59 = (*(int*) ((int) &gm_GameTimeTailWord));
								v61 = v4->entity_id.u32;
								v14 = (unsigned int*) (frame + 0x22c);
								goto label_5be96f;
							}
						}
					}
				}
			}
		}
		if (v4->type.s16 != 0x116) { /* branch-flip */
			v8 = *(unsigned char*) (v18 + 0x240);
			if (v3) {
				v8 -= *(int*) (v3 + 0xb0);
			}
			v15 = *(unsigned char*) (v18 + 0x241);
			if (v19) {
				v15 -= *(int*) (v19 + 0xb4);
			}
			if ((int) (unsigned char) v4->f_1c.u8[0] >= (int) v8) {
				if ((int) (unsigned char) v4->f_1c.u8[1] >= (int) v15) {
					if (v29 != -1) {
						v11 = v29 * 0x2f4;
						*(unsigned int*) (v11 + 0x60 + (*(int*) ((int) &d2_Controls))) = 1;
						*(unsigned int*) (v11 + 0x4c + (*(int*) ((int) &d2_Controls))) = 1;
					}
				}
			}
		}
		else {
			v15 = 0;
			v8 = *(unsigned char*) (v18 + 0x242);
			if (v3) {
				v8 -= *(int*) (v3 + 0xb0);
			}
			if ((int) (unsigned char) v4->f_1c.u8[0] >= (int) v8) {
				if (v29 != -1) {
					v11 = v29 * 0x2f4;
					*(unsigned int*) (v11 + 0x60 + (*(int*) ((int) &d2_Controls))) = 1;
					*(unsigned int*) (v11 + 0x4c + (*(int*) ((int) &d2_Controls))) = 1;
				}
			}
		}
		if ((3 <= v4->quantity) || (v7)) {
			if (v28 != -1) {
				v11 = v28 * 0x2f4;
				*(unsigned int*) (v11 + 0x60 + (*(int*) ((int) &d2_Controls))) = 1;
				*(unsigned int*) (v11 + 0x4c + (*(int*) ((int) &d2_Controls))) = 1;
				if (v7) {
					v11 = (*(int*) LAGER_ADDR(0x14a5714, 0x144a674));
					d2_SetControlText(v28, v11);
				}
				else {
					goto label_5bea6c;
				}
			}
		}
		else if (v28 != -1) {
			v11 = v28 * 0x2f4;
			*(unsigned int*) (v11 + 0x60 + (*(int*) ((int) &d2_Controls))) = 0;
			*(unsigned int*) (v11 + 0x4c + (*(int*) ((int) &d2_Controls))) = 0;
		label_5bea6c:
			v11 = (*(int*) LAGER_ADDR(0x14a5710, 0x144a670));
			d2_SetControlText(v28, v11);
		}
		if (((3 <= v4->quantity) && ((int) (unsigned int) v4->f_1c.u8[0] >= (int) v8)) &&
			((int) (unsigned int) v4->f_1c.u8[1] >= (int) v15)) {
			if (v28 != -1) {
				d2_SetSlotVisibility(v28, 0);
			}
			d2_SetForm(dialogId, 4);
			io_AppendText((char*) (0x112));
			v28 = -1;
			v29 = -1;
		}
		if (v4->type.s16 == 0x116) {
			d2_SyncProduktionSlotGrid(v2, (short*) v4);
			d2_DrawProduktionSlotGrid(dialogId, 1, 1, v2, (short*) v4);
		}
		else { /* branch-flip */
			d2_SyncWareProduktionSlotGrid(v2, (short*) v4);
			d2_RefreshWorkshopInventoryGrids(dialogId, 1, 0, v2);
		}
		if (((*(int*) LAGER_ADDR(0x14ce8e0, 0x14737e0))) && (d2_CanCloseWindowDuringTutorial() == 1)) {
			(*(int*) LAGER_ADDR(0x774654, 0x71d770)) = 1;
		}
		if (!main_RunFrameLoop(LAGER_ADDR(0x5be140, 0x5a05a0), 0x657c7)) {
			d3_EndCameraAndUiMode();
			d2_DestroyForm(dialogId);
			d2_DispatchTutorialInput(0x1d, v2, 1, 0);
			return;
		}
	} while (1);
}
