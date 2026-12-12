#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* Reconstructed from native disassembly; stack slots bound to the native frame offsets. */

#include <math.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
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

#define v23 (*(int *)(frame + 0x1c))
#define v28 (*(int *)(frame + 0x0))
#define v29 (*(int *)(frame + 0x8))
#define v30 (*(int *)(frame + 0x20))
#define v31 (*(char *)(frame + 0x40))
#define v32 (*(unsigned int *)(frame + 0x44))
#define v33 (*(unsigned int *)(frame + 0x48))
#define v34 (*(unsigned int *)(frame + 0x64))
#define v35 (*(unsigned int *)(frame + 0x68))
#define v36 (*(unsigned int *)(frame + 0x6c))
#define v37 (*(unsigned short *)(frame + 0x70))
#define v38 (*(char *)(frame + 0x72))
#define v39 (*(unsigned int *)(frame + 0x94))
#define v40 (*(unsigned int *)(frame + 0x98))
#define v41 (*(unsigned int *)(frame + 0x9c))
#define v42 (*(char *)(frame + 0x138))
#define v43 (*(unsigned int *)(frame + 0x13c))
#define v44 (*(unsigned int *)(frame + 0x140))
#define v45 (*(unsigned int *)(frame + 0x15c))
#define v46 (*(unsigned int *)(frame + 0x160))
#define v47 (*(unsigned int *)(frame + 0x164))
#define v48 (*(unsigned short *)(frame + 0x168))
#define v49 (*(char *)(frame + 0x16a))
#define v50 (*(unsigned int *)(frame + 0x18c))
#define v51 (*(unsigned int *)(frame + 0x190))
#define v52 (*(unsigned int *)(frame + 0x194))
#define v53 (*(char *)(frame + 0x230))
#define v54 (*(unsigned int *)(frame + 0x234))
#define v55 (*(unsigned int *)(frame + 0x238))
#define v56 (*(unsigned int *)(frame + 0x254))
#define v57 (*(unsigned int *)(frame + 0x258))
#define v58 (*(unsigned int *)(frame + 0x25c))
#define v59 (*(unsigned short *)(frame + 0x260))
#define v60 (*(char *)(frame + 0x262))
#define v61 (*(unsigned int *)(frame + 0x284))
#define v62 (*(unsigned int *)(frame + 0x288))
#define v18 (*(int *)(frame + 0x4))
#define v6 (*(int *)(frame + 0x14))
#define v7 (*(int *)(frame + 0x18))
#define v26 ((char *)(frame + 0x324))
#define v2 a0

/* Record blocks begin at 0x3c/0x134/0x22c; the 0x400-byte text buffer
   begins at 0x324. Keep the full 0x724-byte extent addressable. */

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5a05a0: addresses read from its body (D18) */
#define LAGER_ADDR(tl,de) (de)
#define ADDR_7F4C08 0x79cca8
#define ADDR_1015EA0 0xfbb300
#else
#define LAGER_ADDR(tl,de) (tl)
#define ADDR_7F4C08 0x7f4c08
#define ADDR_1015EA0 0x1015ea0
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x5a05a0: paired native operands (D18) */
#define ADDR_7F4C00 0x79cca0
#define ADDR_7F4C04 0x79cca4
#define ADDR_7F4C0C 0x79ccac
#define ADDR_7F4CA0 0x79cd40
#define ADDR_7F4CA4 0x79cd44
#define ADDR_7F4E18 0x79ceb8
#else
#define ADDR_7F4C00 0x7f4c00
#define ADDR_7F4C04 0x7f4c04
#define ADDR_7F4C0C 0x7f4c0c
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_7F4CA4 0x7f4ca4
#define ADDR_7F4E18 0x7f4e18
#endif
/* ADDRESS: GOLDTL 0x005be140 */
/* ADDRESS: GOLDDE 0x005a05a0 */
void d2_ShowLagerOptions(unsigned char *a0,int a1)
{
	unsigned int *  v1;
	int v3;
	unsigned int dialogId;
	int v10;
	unsigned int v11;
	int v12;
	int v13;
	unsigned int *  v14;
	unsigned int v15;
	unsigned int v16;
	unsigned int v17;
	unsigned int v19;
	unsigned int v20;
	unsigned int v21;
	unsigned int v22;
	OBJECT_INSTANCE* v4;
	unsigned int v8;
	int v9;
	int kind;
	unsigned char frame[0x724];
  v2 = a0;
  v3 = d2_CheckOwnerBlocked(a0);
  if (v3)
    return;
  kind = (unsigned int)*v2;
  v18 = (*(int *)LAGER_ADDR(0x868050, 0x8100f0)) + kind;
  kind = kind + kind * 2;
  kind = (kind << 4) + (unsigned int)*v2;
  kind = kind + kind * 2;
  v18 = v18 + kind * 4;
  v3 = a1;
  if (!a1) {
    v3 = gm_QueryEntities(((BUILDING_RECORD*) a0)->f_5d.u32,1,4,2);
    if (v3) /* branch-flip */
      v3 = *(int *)(v3 + 0x14);
    else {
      v3 = ((BUILDING_RECORD*) a0)->f_5d.s32;
    }
  }
  v4 = (OBJECT_INSTANCE*) gm_QueryEntities(v3,2,0,0x2a,6);
  if (((!v4) && (v4 = (OBJECT_INSTANCE*) gm_QueryEntities(v3,2,0,0x116,6), !v4)) && (v4 = (OBJECT_INSTANCE*) gm_QueryEntities(((BUILDING_RECORD*) a0)->f_5d.u32,2,0,0x2a,6), !v4))
    return;
  d2_DispatchTutorialInput(0x1d,v2,0,0);
  dialogId = d2_LoadForm(0,0,str_Handel_Handel_Lageroptionen);
  d2_CenterDialogWindows(dialogId);
  d2_SetForm(dialogId,3);
  io_AppendText((char*) (0xfa));
  d2_SetForm(dialogId,0);
  d2_DrawPanelFrame(d2_CurrentWindowId,0x70b,0x740);
  d2_SetForm(dialogId,4);
  d2_CreateButtonRow(d2_CurrentWindowId,0,&v23,2,(*(int *)LAGER_ADDR(0x14a570c, 0x144a66c)),(*(int *)LAGER_ADDR(0x14a5710, 0x144a670)));
  v29 = v23;
  v28 = v30;
  if ((*(signed char *)LAGER_ADDR(0x7747b0, 0x71d8d0)) < 0)
    d2_SetElementEnabled(v30,0);
  d2_ResetBuildingUiSlots();
  d2_SetOverlayAnimation(0,0);
  do {
    v3 = he_StartHandlungSearch(2,0,0x12,3,((BUILDING_RECORD*) a0)->entity_id.u32);
    while ((v3 && (!*(int *)(v3 + 0xb0)))) {
      v3 = he_fn_Handlung();
    }
    v6 = he_StartHandlungSearch(2,0,0x12,3,((BUILDING_RECORD*) a0)->entity_id.u32);
    while ((v6 && (!*(int *)(v6 + 0xb4)))) {
      v6 = he_fn_Handlung();
    }
    v7 = he_StartHandlungSearch(2,0,0x13,3,((BUILDING_RECORD*) a0)->entity_id.u32);
    d2_SetForm(dialogId,2);
    if (v4->type.s16 != 0x116) { /* branch-flip */
      io_AppendText((char*) (0xfe),(unsigned char)v4->f_1c.s16,*(unsigned char *)(v18 + 0x240));
      io_AppendText((char*) (0xff),8000);
      if (v3) /* branch-flip */
        io_AppendText((char*) (0x100),*(unsigned int *)(v3 + 0xb0));
      else {
        io_AppendText((char*) (0x101));
      }
      io_AppendText((char*) (0x102),v4->f_1c.u8[1],*(unsigned char *)(v18 + 0x241));
      io_AppendText((char*) (0xff),8000);
      if (v6) /* branch-flip */
        io_AppendText((char*) (0x100),*(unsigned int *)(v6 + 0xb4));
      else {
        v11 = 0x101;
label_5be43c:
        io_AppendText((char*) v11);
      }
    }
    else {
      io_AppendText((char*) (0x104),(unsigned char)v4->f_1c.s16,*(unsigned char *)(v18 + 0x242));
      io_AppendText((char*) (0x105),8000);
      if (!v3) {
        v11 = 0x107;
        goto label_5be43c;
      }
      io_AppendText((char*) (0x106),*(unsigned int *)(v3 + 0xb0));
    }
    io_AppendText((char*) (0x103),v4->f_e + 0x107,0x3200);
    if ((*(int *)LAGER_ADDR(0x100f1dc, 0xfb66d4)) != -1) {
      if (!((*(int *)LAGER_ADDR(0x67d370, 0x627b78)) != v29)) {
        v15 = v4->f_1c.u8[0];
        if (v3)
          v15 += *(int *)(v3 + 0xb0);
        v8 = v4->f_1c.u8[1];
        if (v6)
          v8 += *(int *)(v6 + 0xb4);
        v9 = d2_RunRoomSlotDialog((short *) v4,v2,v15,v8);
        gm_SumQueryEntryValues(*(unsigned int *)((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4E18),gm_ActiveTownIndex);
        if (v9 != 1) { /* branch-flip */
          if ((v9 == 2) && (v11 = gm_ActiveTownIndex, v15 = gm_LocalPlayerSlot, gm_CheckEntityStock(v15 * 0x21c + ADDR_7F4CA0,8000,v11))) {
            v11 = cm_RequestMoveCredits(0xffffffff,*(unsigned int *)((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA4),gm_ActiveTownIndex,8000);
            v12 = cm_GetCommandStatus(v11);
            while (!v12) {
              cm_StepCommandQueue();
              v12 = cm_GetCommandStatus(v11);
            }
            if (cm_GetCommandStatus(v11) == 1) {
              v12 = gm_GetEntityTableEntry((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA0);
              if (v12)
                *(int *)(v12 + 0x50) = *(int *)(v12 + 0x50) + 8000;
              if (!v6) {
                v11 = ((BUILDING_RECORD*) a0)->entity_id.u32;
                v12 = 0x3e;
                v14 = (unsigned int *)(frame + 0x134);
                while (v12) {
                  v1 = &v14[1];
                  *v14 = 0;
                  v12 -= 1;
                  v14 = v1;
                }
                v42 = 0x12;
                v47 = (*(int *)ADDR_7F4C08);
                v14 = (unsigned int *)(frame + 0x134);
                v49 = 1;
                v51 = 0;
                v52 = 1;
                v43 = *(unsigned int *)((unsigned int)((BUILDING_RECORD*) a0)->slot_index.u16 * 0x21c + ADDR_7F4CA4);
                v45 = (*(int *)ADDR_7F4C00);
                v46 = (*(int *)ADDR_7F4C04);
                v50 = v4->entity_id.u32;
                v48 = (*(int *)ADDR_7F4C0C);
                v44 = v11;
                goto label_5be970;
              }
              *(int *)(v6 + 0xb4) = *(int *)(v6 + 0xb4) + 1;
            }
          }
        }
        else {
          v10 = gm_CheckEntityStock((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA0,8000,gm_ActiveTownIndex);
          if (v10) {
            v11 = cm_RequestMoveCredits(0xffffffff,*(unsigned int *)((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA4),gm_ActiveTownIndex,8000);
            v12 = cm_GetCommandStatus(v11);
            while (!v12) {
              cm_StepCommandQueue();
              v12 = cm_GetCommandStatus(v11);
            }
            if (cm_GetCommandStatus(v11) == 1) {
              v12 = gm_GetEntityTableEntry((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA0);
              if (v12)
                *(int *)(v12 + 0x50) = *(int *)(v12 + 0x50) + 8000;
              if (v3) /* branch-flip */
                *(int *)(v3 + 0xb0) = *(int *)(v3 + 0xb0) + 1;
              else {
                v12 = 0x3e;
                v14 = (unsigned int *)(frame + 0x3c);
                while (v12) {
                  v1 = &v14[1];
                  *v14 = 0;
                  v12 -= 1;
                  v14 = v1;
                }
                v31 = 0x12;
                v38 = 1;
                v40 = 1;
                v41 = 0;
                v33 = ((BUILDING_RECORD*) a0)->entity_id.u32;
                v32 = *(unsigned int *)((unsigned int)((BUILDING_RECORD*) a0)->slot_index.u16 * 0x21c + ADDR_7F4CA4);
                v34 = (*(int *)ADDR_7F4C00);
                v35 = (*(int *)ADDR_7F4C04);
                v39 = v4->entity_id.u32;
                v36 = (*(int *)ADDR_7F4C08);
                v37 = (*(int *)ADDR_7F4C0C);
                v14 = (unsigned int *)(frame + 0x3c);
label_5be96f:
label_5be970:
                cm_SendCopyEntityData(v14);
              }
            }
          }
        }
      } else { /* branch-flip */
        if ((((*(int *)LAGER_ADDR(0x67d370, 0x627b78)) == v28) && (0 <= (*(signed char *)LAGER_ADDR(0x7747b0, 0x71d8d0)))) && (v11 = gm_ActiveTownIndex,
             v15 = gm_LocalPlayerSlot, gm_CheckEntityStock(v15 * 0x21c + ADDR_7F4CA0,0x3200,v11))) {
          io_FormatTextBuffer(v26,0x113,0x3200);
          v13 = d2_ShowModalMessageBox(v26,0x101);
          if (v13) {
            v11 = cm_RequestMoveCredits(0xffffffff,*(unsigned int *)((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA4),gm_ActiveTownIndex,0x3200);
            v12 = cm_GetCommandStatus(v11);
            while (!v12) {
              cm_StepCommandQueue();
              v12 = cm_GetCommandStatus(v11);
            }
            if (cm_GetCommandStatus(v11) == 1) {
              v12 = gm_GetEntityTableEntry((unsigned int)gm_LocalPlayerSlot * 0x21c + ADDR_7F4CA0);
              if (v12)
                *(int *)(v12 + 0x50) = *(int *)(v12 + 0x50) + 0x3200;
              if (!v7) {
                v12 = 0x3e;
                v14 = (unsigned int *)(frame + 0x22c);
                while (v12) {
                  v1 = &v14[1];
                  *v14 = 0;
                  v12 -= 1;
                  v14 = v1;
                }
                v53 = 0x13;
                v60 = 1;
                v62 = 1;
                v55 = ((BUILDING_RECORD*) a0)->entity_id.u32;
                v54 = *(unsigned int *)((unsigned int)((BUILDING_RECORD*) a0)->slot_index.u16 * 0x21c + ADDR_7F4CA4);
                v56 = (*(int *)ADDR_7F4C00);
                v57 = (*(int *)ADDR_7F4C04);
                v61 = v4->entity_id.u32;
                v58 = (*(int *)ADDR_7F4C08);
                v59 = (*(int *)ADDR_7F4C0C);
                v14 = (unsigned int *)(frame + 0x22c);
                goto label_5be96f;
              }
              *(int *)(v7 + 0xb0) = *(int *)(v7 + 0xb0) + 1;
            }
          }
        }
      }
    }
    if (v4->type.s16 != 0x116) { /* branch-flip */
      v8 = *(unsigned char *)(v18 + 0x240);
      if (v3)
        v8 -= *(int *)(v3 + 0xb0);
      v15 = *(unsigned char *)(v18 + 0x241);
      if (v6)
        v15 -= *(int *)(v6 + 0xb4);
      if (((int)v8 <= (int)(unsigned int)v4->f_1c.u8[0]) && ((int)v15 <= (int)(unsigned int)v4->f_1c.u8[1])) {
label_5bea02:
        if (v29 != -1) {
          *(unsigned int *)(v29 * 0x2f4 + 0x60 + (*(int *)ADDR_1015EA0)) = 1;
          *(unsigned int *)(v29 * 0x2f4 + 0x4c + (*(int *)ADDR_1015EA0)) = 1;
        }
      }
    }
    else {
      v15 = 0;
      v8 = *(unsigned char *)(v18 + 0x242);
      if (v3)
        v8 -= *(int *)(v3 + 0xb0);
      if ((int)v8 <= (int)(unsigned int)v4->f_1c.u8[0]) goto label_5bea02;
    }
    if ((3 <= v4->f_e) || (v7)) {
      if (v28 != -1) {
        *(unsigned int *)(v28 * 0x2f4 + 0x60 + (*(int *)ADDR_1015EA0)) = 1;
        *(unsigned int *)(v28 * 0x2f4 + 0x4c + (*(int *)ADDR_1015EA0)) = 1;
        if (!v7) goto label_5bea6c;
        v11 = (*(int *)LAGER_ADDR(0x14a5714, 0x144a674));
        d2_SetControlText(v28,v11); /* crossjump-dupe */
      }
    }
    else if (v28 != -1) {
      *(unsigned int *)(v28 * 0x2f4 + 0x60 + (*(int *)ADDR_1015EA0)) = 0;
      *(unsigned int *)(v28 * 0x2f4 + 0x4c + (*(int *)ADDR_1015EA0)) = 0;
label_5bea6c:
      v11 = (*(int *)LAGER_ADDR(0x14a5710, 0x144a670));
      d2_SetControlText(v28,v11);
    }
    if (((3 <= v4->f_e) && ((int)v8 <= (int)(unsigned int)v4->f_1c.u8[0])) && ((int)v15 <= (int)(unsigned int)v4->f_1c.u8[1])) {
      if (v28 != -1)
        d2_SetSlotVisibility(v28,0);
      d2_SetForm(dialogId,4);
      io_AppendText((char*) (0x112));
      v28 = -1;
      v29 = -1;
    }
    if (v4->type.s16 == 0x116) {
      d2_SyncProduktionSlotGrid(v2,(short *) v4);
      d2_DrawProduktionSlotGrid(dialogId,1,1,v2,(short *) v4);
    } else { /* branch-flip */
      d2_SyncWareProduktionSlotGrid(v2,(short *) v4);
      d2_RefreshWorkshopInventoryGrids(dialogId,1,0,v2);
    }
    if (((*(int *)LAGER_ADDR(0x14ce8e0, 0x14737e0))) && (d2_CanCloseWindowDuringTutorial() == 1))
      (*(int *)LAGER_ADDR(0x774654, 0x71d770)) = 1;
    if (!main_RunFrameLoop(LAGER_ADDR(0x5be140, 0x5a05a0),0x657c7)) {
      d3_EndCameraAndUiMode();
      d2_DestroyForm(dialogId);
      d2_DispatchTutorialInput(0x1d,v2,1,0);
      return;
    }
  } while( 1 );
}
