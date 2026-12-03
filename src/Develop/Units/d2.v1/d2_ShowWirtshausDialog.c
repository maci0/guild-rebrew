#if defined(REBREW_GOLD)
#define WIRT_ENTITY_BASE 0x770b80
#define WIRT_ENTITY_ACTIVE 0x770b88
#define WIRT_INTRO_FORM 0x62b7c8
#define WIRT_GAME_FORM 0x62b7b0
#define WIRT_FRAME_CALLBACK 0x598250
#define WIRT_CHOICE_ID 0x5fe710
#define WIRT_EMPTY_TEXT 0x602548
#elif defined(REBREW_GOLDDE)
#define WIRT_ENTITY_BASE 0x79cd40
#define WIRT_ENTITY_ACTIVE 0x79cd48
#define WIRT_INTRO_FORM 0x654a80
#define WIRT_GAME_FORM 0x654a68
#define WIRT_FRAME_CALLBACK 0x5862b0
#define WIRT_CHOICE_ID 0x627b78
#define WIRT_EMPTY_TEXT 0x62b800
#else
#define WIRT_ENTITY_BASE 0x7f4ca0
#define WIRT_ENTITY_ACTIVE 0x7f4ca8
#define WIRT_INTRO_FORM 0x6aa908
#define WIRT_GAME_FORM 0x6aa8f0
#define WIRT_FRAME_CALLBACK 0x5a1430
#define WIRT_CHOICE_ID 0x67d370
#define WIRT_EMPTY_TEXT 0x6811b0
#endif

/* Wirtshaus dialog routine (WIRT_FRAME_CALLBACK). Opens locations\wirtshaus\WSIntro and
 * builds the dialog from the player record at g_774970, then polls the modal
 * choice loop. Chosen action opens the guest/order subdialog, runs the Wirtshaus
 * action helpers (0x5a0cd0, 0x492d60, 0x493000) and formats the result lines.
 * Stack slots are bound to the native frame offsets (frame 0x390). */
extern int d2_DialogCloseRequested; extern int io_RightButtonReleased; extern int d2_DialogButtonAction;
extern int d2_CurrentWindowId; extern unsigned char gm_ActiveTownIndex; extern unsigned short gm_LocalPlayerSlot; extern unsigned short gm_GameTimeHour; extern char gm_EntityIdField[];
#include <math.h>
#include <string.h>

float __cdecl gm_RandomFloat01(void);
int __cdecl d3_FreeObjectAnimation();
int __cdecl d3_SetNodePosition();
int __cdecl d3_SetObjectRotation();
int __cdecl CompareVector3WithinTolerance();
int __cdecl d2_ClearWindowChildren();
int __cdecl d2_LoadForm();
int __cdecl d2_SetFormVisibility();
int __cdecl d2_CenterDialogWindows();
int __cdecl d2_DestroyForm();
int __cdecl d2_GetWindowListItem();
int __cdecl d2_SetForm();
int __cdecl d2_SetOverlayAnimation();
int __cdecl gm_ResolveWirtshausOffer();
int __cdecl gm_IsDiceStageValid();
int __cdecl gm_ExecuteDiceStage();
int __cdecl ai_EvalBlackjackAction();
int __cdecl gm_UpdateDiceGameState();
int __cdecl cm_RequestTransferCurrencyNoKill();
int __cdecl gm_NextEntityQueryMatch();
int __cdecl gm_QueryEntities();
int __cdecl gm_StartFilteredEntitySearch();
int __cdecl gm_GetEntityTableEntry();
int __cdecl gm_AmountToUnits(int a,unsigned char b);
int __cdecl gm_CalcPersonWealth(unsigned short a);
int __cdecl io_AppendText(char*, ...);
int __cdecl io_FormatTextBuffer();
int __cdecl d3_AnimateCameraToStoredTransform();
int __cdecl sv_ResetSelectionState();
int __cdecl d2_InitWindowBounds();
int __cdecl main_RunFrameLoop();
int __cdecl d2_ShowWirtshausRules();
int __cdecl d2_ShowWirtshausDiceStep();
int __cdecl d2_ShowWirtshausRoundResult();
void __cdecl d3_EndCameraAndUiMode(void);

#define v13 ((int *)(frame + 0x04))
#define v14 (*(unsigned int *)(frame + 0x00))
#define v18 (*(char *)(frame + 0x64))
#define v19 (*(char *)(frame + 0x170))
#define v20 (*(char *)(frame + 0x27c))
#define v21 ((int *)(frame + 0x30))
#define v22 ((int *)(frame + 0x58))
#define v32 (*(unsigned int *)(frame + 0x28))
#define v33 (*(unsigned int *)(frame + 0x4c))
#define v34 (*(unsigned int *)(frame + 0x54))
#define v35 (*(unsigned int *)(frame + 0x164))
#define v36 (*(unsigned int *)(frame + 0x168))
#define v37 (*(unsigned int *)(frame + 0x16c))
#define v38 (*(unsigned int *)(frame + 0x270))
#define v39 (*(unsigned int *)(frame + 0x274))
#define v40 (*(unsigned int *)(frame + 0x278))
#define v41 (*(unsigned int *)(frame + 0x35c))
#define v42 (*(int *)(frame + 0x360))
#define v43 (*(int *)(frame + 0x364))
#define v44 (*(int *)(frame + 0x368))
#define v45 (*(int *)(frame + 0x36c))
#define v46 (*(int *)(frame + 0x370))
#define v47 (*(unsigned int *)(frame + 0x374))

/* ADDRESS: GOLDTL 0x005a1430 */
/* ADDRESS: GOLDDE 0x005862b0 */
void __cdecl d2_ShowWirtshausDialog(void)
{
	unsigned int *  v1;
	int *  v10;
	int v11;
	int *  v12;
	int v15;
	int v16;
	int v17;
	unsigned int *  v23;
	int *  v24;
	float v26;
	unsigned short *  v4;
	unsigned int playerSlot;
	unsigned int windowId;
	int v7;
	int v8;
	unsigned int v9;
	int v2;
	int v3;
	int v25;
	int v28;
	int v29;
	int v30;
	int v31;
	unsigned char frame[0x37c];
  playerSlot = (*(unsigned short *)&gm_LocalPlayerSlot);
  v14 = 0;
  v3 = playerSlot * 0x21c + WIRT_ENTITY_BASE;
  v11 = 0x15;
  v24 = v13;
  while (v11) {
    v12 = &v24[1];
    *v24 = 0;
    v11 -= 1;
    v24 = v12;
  }
  v28 = -1;
  v30 = -1;
  v29 = -1;
  v11 = gm_AmountToUnits(gm_CalcPersonWealth((unsigned short)playerSlot),(*(unsigned char *)&gm_ActiveTownIndex));
  v7 = gm_GetEntityTableEntry(v3);
  windowId = d2_LoadForm(0,0,(char *)WIRT_INTRO_FORM);
  d2_SetForm(windowId,0);
  d2_InitWindowBounds((*(int *)&d2_CurrentWindowId));
  d2_CenterDialogWindows(windowId);
  d2_SetForm(windowId,1);
  d2_SetOverlayAnimation(0,0);
  io_AppendText((char*) (0x1874));
  if ((gm_RandomFloat01() < *(float *)(v7 + 0x5c)) && ((*(unsigned short *)&gm_GameTimeHour) > 0xb) && (v11 >= 10000)) {
    d2_SetForm(windowId,2);
    io_AppendText((char*) (0x1876));
    d2_SetForm(windowId,3);
    v29 = d2_GetWindowListItem(windowId,3,io_AppendText((char*) (0x1877)));
    v28 = d2_GetWindowListItem(windowId,3,io_AppendText((char*) (0x1878)));
    v30 = d2_GetWindowListItem(windowId,3,io_AppendText((char*) (0x1879)));
    *(float *)(v7 + 0x5c) = *(float *)(v7 + 0x5c) * 0.66f - 0.1f;
  }
  else {
    d2_SetForm(windowId,2);
    io_AppendText((char*) (0x1875));
    if ((*(unsigned short *)&gm_GameTimeHour) > 0xb) {
      *(float *)(v7 + 0x5c) = *(float *)(v7 + 0x5c) * 0.66f - 0.02f;
    }
  }
  /* Phase 2: modal choice poll (0x5a1536-0x5a15f0). */
  v2 = 1;
  (*(int *)&d2_DialogButtonAction) = -1;
  do {
    if (io_RightButtonReleased) {
      d2_DialogCloseRequested = 1;
      v2 = 1;
    }
    else if ((*(int *)&d2_DialogButtonAction) != -1) {
      if ((*(int *)WIRT_CHOICE_ID) == v30) {
        d2_DialogCloseRequested = 1;
        v2 = 1;
      }
      else if ((*(int *)WIRT_CHOICE_ID) == v28) {
        d2_DialogCloseRequested = 1;
        v2 = 0;
      }
      else if ((*(int *)WIRT_CHOICE_ID) == v29) {
        d2_SetFormVisibility(windowId,0);
        d2_ShowWirtshausRules();
        d2_SetFormVisibility(windowId,1);
      }
    }
  } while (main_RunFrameLoop(WIRT_FRAME_CALLBACK,0x677c7));
  /* Phase 3: guest/order subdialog opened from the Wirtshaus menu. */
  if ((!v2) && (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE))) {
    d2_SetForm(windowId,3);
    io_AppendText((char*) (WIRT_EMPTY_TEXT));
    v11 = d2_GetWindowListItem(windowId,3,io_AppendText((char*) (0x187a)));
    v7 = d2_GetWindowListItem(windowId,3,io_AppendText((char*) (0x187b)));
    v8 = d2_GetWindowListItem(windowId,3,io_AppendText((char*) (0x187c)));
    (*(int *)&d2_DialogButtonAction) = -1;
    do {
      if ((*(int *)&d2_DialogButtonAction) != -1) {
        v9 = 1;
        if ((*(int *)WIRT_CHOICE_ID) == v11) {
        }
        else if ((*(int *)WIRT_CHOICE_ID) == v7) {
          v9 = 2;
        }
        else if ((*(int *)WIRT_CHOICE_ID) == v8) {
          v9 = 4;
        }
        gm_ResolveWirtshausOffer(v3,&v14,v9);
        d2_DialogCloseRequested = 1;
      }
    } while (main_RunFrameLoop(WIRT_FRAME_CALLBACK,0x777c7));
    if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
      d2_SetForm(windowId,2);
      io_AppendText((char*) (WIRT_EMPTY_TEXT));
      if (v13[2] == v3) {
        io_AppendText((char*) (0x187e),v14);
      }
      else {
        io_AppendText((char*) (0x187d),v14);
      }
      d2_SetForm(windowId,3);
      io_AppendText((char*) (WIRT_EMPTY_TEXT));
      io_AppendText((char*) (0x187f));
      (*(int *)&d2_DialogButtonAction) = -1;
      do {
        if ((*(int *)&d2_DialogButtonAction) == 2)
          d2_DialogCloseRequested = 1;
      } while (main_RunFrameLoop(WIRT_FRAME_CALLBACK,0x777c7));
      if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
        d2_DestroyForm(windowId);
        v22[1] = 2;
        v22[0] = -1;
        v22[2] = 0;
        v18 = 0;
        v2 = 1;
        memset((char *)v22 + 0xd, 0, 0xff);
        v35 = 0xffffffff;
        v36 = 3;
        v37 = 0;
        v19 = 0;
        memset((char *)&v35 + 0xd, 0, 0xff);
        v38 = 0xffffffff;
        v39 = 4;
        v40 = 0;
        v20 = 0;
        memset((char *)&v38 + 0xd, 0, 0xff);
        io_FormatTextBuffer(&v18,0x1880,v13[0]);
        io_FormatTextBuffer(&v19,0x1881,v13[0]);
        io_FormatTextBuffer(&v20,0x1882);
        if (v3 == v13[2]) {
          v12 = &v13[2];
          v24 = v21;
          v25 = 1;
        }
        else {
          v24 = &v13[2];
          v12 = v21;
          v25 = 0;
        }
        windowId = d2_LoadForm(0,0,(char *)WIRT_GAME_FORM);
        d2_SetForm(windowId,0);
        d2_InitWindowBounds((*(int *)&d2_CurrentWindowId));
        d2_CenterDialogWindows(windowId);
        d2_SetForm(windowId,1);
        d2_SetOverlayAnimation(0,0);
        io_AppendText((char*) (0x1874));
        v32 = 0;
        v33 = 0;
        if (v25) {
          d2_ShowWirtshausDiceStep(&v14,v12,1,windowId,3,0x96,0);
        }
        else {
          d2_ShowWirtshausDiceStep(&v14,v24,1,windowId,2,0x96,0);
        }
        if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
          gm_ExecuteDiceStage(&v14,v13[2],1);
          gm_UpdateDiceGameState(&v14);
          if (v25) {
            d2_ShowWirtshausDiceStep(&v14,v12,1,windowId,3,0x14,1);
          }
          else {
            d2_ShowWirtshausDiceStep(&v14,v24,1,windowId,2,0x14,1);
          }
          if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
            if (v25) {
              d2_ShowWirtshausDiceStep(&v14,v24,1,windowId,2,0x96,0);
            }
            else {
              d2_ShowWirtshausDiceStep(&v14,v12,1,windowId,3,0x96,0);
            }
            if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
              gm_ExecuteDiceStage(&v14,v21[0],1);
              gm_UpdateDiceGameState(&v14);
              if (v25) {
                d2_ShowWirtshausDiceStep(&v14,v24,1,windowId,2,0x14,1);
              }
              else {
                d2_ShowWirtshausDiceStep(&v14,v12,1,windowId,3,0x14,1);
              }
              if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
                if ((v13[1] != 5) && (v13[1] != 6)) {
                  if (!v25) {
                    v9 = ai_EvalBlackjackAction(&v14,*v24);
                    d2_ShowWirtshausDiceStep(&v14,v24,v9,windowId,2,0x96,0);
                    if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
                      gm_ExecuteDiceStage(&v14,*v24,v9);
                      gm_UpdateDiceGameState(&v14);
                      d2_ShowWirtshausDiceStep(&v14,v24,v9,windowId,2,0x14,1);
                      if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) goto label_5a1b81;
                    }
                    goto label_532ef0;
                  }
label_5a1b81:
                  v25 = 0;
                  (*(int *)&d2_DialogButtonAction) = -1;
                  do {
                    if (v25)
                      d2_DialogCloseRequested = 1;
                    else if (v2) {
                      v2 = 0;
                      d2_SetForm(windowId,4);
                      d2_ClearWindowChildren((*(int *)&d2_CurrentWindowId),1);
                      io_AppendText((char*) (WIRT_EMPTY_TEXT));
                      v10 = v22;
                      v31 = 3;
                      do {
                        v11 = v10[1];
                        if (gm_IsDiceStageValid(&v14,v3,v11)) {
                          v9 = io_AppendText(&v10[3]);
                          *v10 = d2_GetWindowListItem(windowId,4,v9);
                        }
                        else {
                          *v10 = -1;
                        }
                        v10 = &v10[0x43];
                        v31 -= 1;
                      } while (v31);
                    }
                    else if ((*(int *)&d2_DialogButtonAction) != -1) {
                      v11 = 0;
                      v10 = v22;
                      do {
                        if ((*(int *)WIRT_CHOICE_ID) == *v10) {
                          v2 = 1;
                          d2_SetForm(windowId,4);
                          io_AppendText((char*) (WIRT_EMPTY_TEXT));
                          d2_ClearWindowChildren((*(int *)&d2_CurrentWindowId),1);
                          d2_ShowWirtshausDiceStep(&v14,v12,v22[v11 * 0x43 + 1],windowId,3,0x96,0);
                          gm_ExecuteDiceStage(&v14,v3,v22[v11 * 0x43 + 1]);
                          gm_UpdateDiceGameState(&v14);
                          d2_ShowWirtshausDiceStep(&v14,v12,v22[v11 * 0x43 + 1],windowId,3,0x14,1);
                          if ((v13[1] != 5) && (v13[1] != 6)) {
                            v9 = ai_EvalBlackjackAction(&v14,*v24);
                            d2_ShowWirtshausDiceStep(&v14,v24,v9,windowId,2,0x96,0);
                            gm_ExecuteDiceStage(&v14,*v24,v9);
                            gm_UpdateDiceGameState(&v14);
                            d2_ShowWirtshausDiceStep(&v14,v24,v9,windowId,2,0x14,1);
                            if ((v13[1] != 5) && (v13[1] != 6)) break;
                          }
                          v25 = 1;
                          break;
                        }
                        v11 += 1;
                        v10 = &v10[0x43];
                      } while (v11 < 3);
                    }
                  } while (main_RunFrameLoop(WIRT_FRAME_CALLBACK,0x777c7));
                }
                if (*(char *)((unsigned int)(*(unsigned short *)&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
                  d2_ShowWirtshausRoundResult(&v14,windowId);
                  if (((v13[1] == 5 && v3 == v13[2]) || (v13[1] == 6 && v3 == v21[0])))
                    cm_RequestTransferCurrencyNoKill(*(unsigned int *)(v3 + 4),0xffffffff,0,v34);
                  do {
                    if (io_RightButtonReleased)
                      d2_DialogCloseRequested = 1;
                  } while (main_RunFrameLoop(WIRT_FRAME_CALLBACK,0x777c7));
                }
              }
            }
          }
        }
      }
    }
  }
label_532ef0:
	d2_DestroyForm(windowId);
	d3_EndCameraAndUiMode();
}
