extern int d2_DialogButtonAction;
int __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_UpdateViewportCenter(int);
void __cdecl d2_PositionFormWindows(int, int);
void __cdecl d2_CenterForm(int, int);
int __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_SetSlotVisibility(int, int);
void __cdecl d2_SetElementValue(int, ...);
void __cdecl d2_SetValueGaugeFlags(int, int);
void __cdecl d2_SetValueGaugeLabel(int, int);
void __cdecl d2_SetValueGaugeStepLabels(int, int, ...);
void __cdecl d2_CreateButtonRow(int, int, int *, int, ...);
int __cdecl main_RunFrameLoop(void *, int);
void __cdecl d2_SetFormVisibility(int, int);
void __cdecl d2_RunAdvancedGfxOptionsDialog(void);
int __cdecl d2_GetControlValue(int);
void __cdecl io_SaveIniSettings(void);
void __cdecl d3_ApplyGraphicsOptions(void);
void __cdecl io_LoadIniSettings(void);
void __cdecl d2_DestroyForm(int);

void __cdecl gm_ApplyGameSettings(void);
void __cdecl d2_DestroyAllHudPanels(void);
void __cdecl d2_InitHudPanels(char *);
int __cdecl d2_GetHudThemeResourceId(void);
void __cdecl d2_EnterMenuScreen(void);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5c4a70: addresses read from its body (D18) */
#define ADDR_7E46AC 0x78c7f8
#define ADDR_6AD30C 0x656e14
#define ADDR_772514 0x71b834
#define ADDR_7766A8 0x71f7c8
#define ADDR_7766B0 0x71f7d0
#define ADDR_7766B4 0x71f7d4
#define ADDR_7766AC 0x71f7cc
#define ADDR_7766B8 0x71f7d8
#define ADDR_7766BA 0x71f7da
#define ADDR_7766BB 0x71f7db
#define ADDR_776708 0x71f828
#define ADDR_776709 0x71f829
#define ADDR_77670C 0x71f82c
#define ADDR_77670B 0x71f82b
#define ADDR_774654 0x71d770
#define ADDR_67D370 0x627b78
#define ADDR_774964 0x71da84
#define ADDR_774714 0x71d830
#define ADDR_14AC4F8 0x1451458
#define ADDR_14CE8E0 0x14737e0
#define ADDR_14CF950 0x1474850
#else
#define ADDR_7E46AC 0x7e46ac
#define ADDR_6AD30C 0x6ad30c
#define ADDR_772514 0x772514
#define ADDR_7766A8 0x7766a8
#define ADDR_7766B0 0x7766b0
#define ADDR_7766B4 0x7766b4
#define ADDR_7766AC 0x7766ac
#define ADDR_7766B8 0x7766b8
#define ADDR_7766BA 0x7766ba
#define ADDR_7766BB 0x7766bb
#define ADDR_776708 0x776708
#define ADDR_776709 0x776709
#define ADDR_77670C 0x77670c
#define ADDR_77670B 0x77670b
#define ADDR_774654 0x774654
#define ADDR_67D370 0x67d370
#define ADDR_774964 0x774964
#define ADDR_774714 0x774714
#define ADDR_14AC4F8 0x14ac4f8
#define ADDR_14CE8E0 0x14ce8e0
#define ADDR_14CF950 0x14cf950
#endif
/* ADDRESS: GOLDTL 0x005e3520 */
/* ADDRESS: GOLDDE 0x005c4a70 */
void __cdecl d2_ShowGameOptions(void)
{
  int v1, sel0, sel1, selection[2];
  unsigned int v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16;
  v1 = 0;
  v16 = *(unsigned int *)ADDR_7E46AC & ~0x2000;
  v3 = d2_LoadForm(0,0,(char *)ADDR_6AD30C);
  d2_UpdateViewportCenter(v16);
  d2_PositionFormWindows(v3,1);
  d2_CenterForm(v3,2);
  d2_SetForm(v3,0);
  d2_InitWindowBounds(*(unsigned int *)ADDR_772514);
  d2_SetOverlayAnimation(0,0);
  d2_SetForm(v3,2);
  io_AppendText((char *)0x1c59);
  d2_SetForm(v3,1);
  v4 = d2_GetWindowListItem(v3,1,0);
  v5 = d2_GetWindowListItem(v3,1,1);
  v6 = d2_GetWindowListItem(v3,1,2);
  v7 = d2_GetWindowListItem(v3,1,3);
  v8 = d2_GetWindowListItem(v3,1,4);
  v9 = d2_GetWindowListItem(v3,1,5);
  v10 = d2_GetWindowListItem(v3,1,6);
  v11 = d2_GetWindowListItem(v3,1,9);
  v12 = d2_GetWindowListItem(v3,1,10);
  v13 = d2_GetWindowListItem(v3,1,0xb);
  v14 = d2_GetWindowListItem(v3,1,0xc);
  d2_SetElementValue(v4,0,0xa0,*(unsigned int *)ADDR_7766A8);
  d2_SetValueGaugeFlags(v4,0x882);
  d2_SetValueGaugeLabel(v4,*(unsigned int *)(ADDR_14AC4F8 + 0x80));
  d2_SetElementValue(v5,0,500,*(unsigned int *)ADDR_7766B0);
  d2_SetValueGaugeFlags(v5,0x882);
  d2_SetValueGaugeLabel(v5,*(unsigned int *)(ADDR_14AC4F8 + 0x84));
  d2_SetElementValue(v6,0,100,*(unsigned int *)ADDR_7766B4);
  d2_SetValueGaugeFlags(v6,0x882);
  d2_SetValueGaugeLabel(v6,*(unsigned int *)(ADDR_14AC4F8 + 0x88));
  d2_SetElementValue(v7,0,100,*(unsigned int *)ADDR_7766AC & 0xff);
  d2_SetValueGaugeFlags(v7,0x882);
  d2_SetValueGaugeLabel(v7,*(unsigned int *)(ADDR_14AC4F8 + 0x8c));
  d2_SetElementValue(v8,0,1,*(unsigned int *)ADDR_7766B8 & 0xff);
  d2_SetValueGaugeFlags(v8,0x82);
  d2_SetValueGaugeLabel(v8,*(unsigned int *)(ADDR_14AC4F8 + 0x90));
  d2_SetValueGaugeStepLabels(v8,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetSlotVisibility(v8,0);
  d2_SetElementValue(v9,0,1,*(unsigned char *)ADDR_7766BA);
  d2_SetValueGaugeFlags(v9,0x82);
  d2_SetValueGaugeLabel(v9,*(unsigned int *)(ADDR_14AC4F8 + 0x94));
  d2_SetValueGaugeStepLabels(v9,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetElementValue(v10,0,1,*(unsigned char *)ADDR_7766BB);
  d2_SetValueGaugeFlags(v10,0x82);
  d2_SetValueGaugeLabel(v10,*(unsigned int *)(ADDR_14AC4F8 + 0x98));
  d2_SetValueGaugeStepLabels(v10,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetElementValue(v11,0,4,*(unsigned int *)ADDR_776708 & 0xff);
  d2_SetValueGaugeFlags(v11,0x82);
  d2_SetValueGaugeLabel(v11,*(unsigned int *)(ADDR_14AC4F8 + 0x9c));
  d2_SetValueGaugeStepLabels(v11,5,*(unsigned int *)(ADDR_14AC4F8 + 0x00),*(unsigned int *)(ADDR_14AC4F8 + 0x04),
    *(unsigned int *)(ADDR_14AC4F8 + 0x08),*(unsigned int *)(ADDR_14AC4F8 + 0x0c),*(unsigned int *)(ADDR_14AC4F8 + 0x10));
  d2_SetElementValue(v12,0,1,*(unsigned char *)ADDR_776709);
  d2_SetValueGaugeFlags(v12,0x82);
  d2_SetValueGaugeLabel(v12,*(unsigned int *)(ADDR_14AC4F8 + 0xa0));
  d2_SetValueGaugeStepLabels(v12,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetSlotVisibility(v12,0);
  d2_SetElementValue(v14,0,1,*(unsigned int *)ADDR_77670C & 0xff);
  d2_SetValueGaugeFlags(v14,0x82);
  d2_SetValueGaugeLabel(v14,*(unsigned int *)(ADDR_14AC4F8 + 0xac));
  d2_SetValueGaugeStepLabels(v14,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetElementValue(v13,0,1,*(unsigned char *)ADDR_77670B);
  d2_SetValueGaugeFlags(v13,0x82);
  d2_SetValueGaugeLabel(v13,*(unsigned int *)(ADDR_14AC4F8 + 0xa8));
  d2_SetValueGaugeStepLabels(v13,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetForm(v3,3);
  d2_CreateButtonRow(*(unsigned int *)ADDR_772514,0,&selection[0],2,*(unsigned int *)(ADDR_14AC4F8 + 0xb0),*(unsigned int *)(ADDR_14AC4F8 + 0xb4));
  sel0 = selection[0];
  sel1 = selection[1];
  if (main_RunFrameLoop((void *)d2_ShowGameOptions,v16)) {
    do {
      if ((*(unsigned int *)ADDR_14CE8E0) || (*(unsigned char *)ADDR_14CF950 == 1))
        *(unsigned int *)ADDR_774654 = 1;
      if (d2_DialogButtonAction != -1) {
        v15 = *(unsigned int *)ADDR_67D370;
        if (v15 == sel0) {
          v1 = 1;
          *(unsigned int *)ADDR_774654 = 1;
        }
        else if (v15 == sel1) {
          *(unsigned int *)ADDR_774654 = 1;
        }
      }
    } while (main_RunFrameLoop((void *)d2_ShowGameOptions,v16));
    if (v1) {
      *(unsigned int *)ADDR_7766A8 = d2_GetControlValue(v4);
      *(unsigned char *)ADDR_7766AC = (unsigned char)d2_GetControlValue(v7);
      *(unsigned int *)ADDR_7766B0 = d2_GetControlValue(v5);
      *(int *)ADDR_7766B4 = d2_GetControlValue(v6);
      *(unsigned char *)ADDR_7766B8 = 0;
      *(unsigned char *)ADDR_7766BA = (unsigned char)d2_GetControlValue(v9);
      *(unsigned char *)ADDR_7766BB = (unsigned char)d2_GetControlValue(v10);
      *(unsigned char *)ADDR_776709 = (unsigned char)d2_GetControlValue(v12);
      *(unsigned char *)ADDR_77670B = (unsigned char)d2_GetControlValue(v13);
      *(unsigned char *)ADDR_77670C = (unsigned char)d2_GetControlValue(v14);
      v16 = d2_GetControlValue(v11);
      if (v16 != (*(unsigned int *)ADDR_776708 & 0xff)) {
        *(unsigned char *)ADDR_776708 = (unsigned char)d2_GetControlValue(v11);
        d2_SetFormVisibility(v3,0);
        if (*(unsigned char *)ADDR_774964) {
          d2_DestroyAllHudPanels();
          d2_InitHudPanels((char *)d2_GetHudThemeResourceId());
          d2_EnterMenuScreen();
          *(unsigned int *)ADDR_774714 = 1;
        }
      }
      io_SaveIniSettings();
      gm_ApplyGameSettings();
    }
  }
  d2_DestroyForm(v3);
}
