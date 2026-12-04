extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int d2_CurrentWindowId;
extern int d2_DialogCloseRequested;
extern char gm_InWorldHud;
extern char io_LastKeyScancode;
extern int io_RightButtonReleased;
extern int main_LoopFlags;
extern unsigned int io_OptScrollSpeed;
extern unsigned char io_OptInvertMouse;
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

extern unsigned char io_OptCameraSpeed;
extern unsigned int io_OptGameSpeed;
extern unsigned char io_OptHelpEvents;
extern unsigned char io_OptHints;
extern unsigned int io_OptMouseSpeed;
extern unsigned char io_OptPanelHelp;
extern unsigned char io_OptPanelMode;
extern unsigned char io_OptShowCursorTxt;
extern unsigned char io_OptShowGebInfo;
extern char str_menu_options_game[18];
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5c4a70: addresses read from its body (D18) */
#define ADDR_774714 0x71d830
#define ADDR_14AC4F8 0x1451458
#else
#define ADDR_774714 0x774714
#define ADDR_14AC4F8 0x14ac4f8
#endif
/* ADDRESS: GOLDTL 0x005e3520 */
/* ADDRESS: GOLDDE 0x005c4a70 */
void __cdecl d2_ShowGameOptions(void)
{
  int v1, sel0, sel1, selection[2];
  unsigned int v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16;
  v1 = 0;
  v16 = *(unsigned int *) &main_LoopFlags & ~0x2000;
  v3 = d2_LoadForm(0,0,str_menu_options_game);
  d2_UpdateViewportCenter(v16);
  d2_PositionFormWindows(v3,1);
  d2_CenterForm(v3,2);
  d2_SetForm(v3,0);
  d2_InitWindowBounds(*(unsigned int *) &d2_CurrentWindowId);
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
  d2_SetElementValue(v4,0,0xa0,io_OptGameSpeed);
  d2_SetValueGaugeFlags(v4,0x882);
  d2_SetValueGaugeLabel(v4,*(unsigned int *)(ADDR_14AC4F8 + 0x80));
  d2_SetElementValue(v5,0,500,io_OptMouseSpeed);
  d2_SetValueGaugeFlags(v5,0x882);
  d2_SetValueGaugeLabel(v5,*(unsigned int *)(ADDR_14AC4F8 + 0x84));
  d2_SetElementValue(v6,0,100,io_OptScrollSpeed);
  d2_SetValueGaugeFlags(v6,0x882);
  d2_SetValueGaugeLabel(v6,*(unsigned int *)(ADDR_14AC4F8 + 0x88));
  d2_SetElementValue(v7,0,100,*(unsigned int *)&io_OptCameraSpeed & 0xff);
  d2_SetValueGaugeFlags(v7,0x882);
  d2_SetValueGaugeLabel(v7,*(unsigned int *)(ADDR_14AC4F8 + 0x8c));
  d2_SetElementValue(v8,0,1,*(unsigned int *) &io_OptInvertMouse & 0xff);
  d2_SetValueGaugeFlags(v8,0x82);
  d2_SetValueGaugeLabel(v8,*(unsigned int *)(ADDR_14AC4F8 + 0x90));
  d2_SetValueGaugeStepLabels(v8,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetSlotVisibility(v8,0);
  d2_SetElementValue(v9,0,1,io_OptShowCursorTxt);
  d2_SetValueGaugeFlags(v9,0x82);
  d2_SetValueGaugeLabel(v9,*(unsigned int *)(ADDR_14AC4F8 + 0x94));
  d2_SetValueGaugeStepLabels(v9,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetElementValue(v10,0,1,io_OptShowGebInfo);
  d2_SetValueGaugeFlags(v10,0x82);
  d2_SetValueGaugeLabel(v10,*(unsigned int *)(ADDR_14AC4F8 + 0x98));
  d2_SetValueGaugeStepLabels(v10,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetElementValue(v11,0,4,*(unsigned int *)&io_OptPanelMode & 0xff);
  d2_SetValueGaugeFlags(v11,0x82);
  d2_SetValueGaugeLabel(v11,*(unsigned int *)(ADDR_14AC4F8 + 0x9c));
  d2_SetValueGaugeStepLabels(v11,5,*(unsigned int *)(ADDR_14AC4F8 + 0x00),*(unsigned int *)(ADDR_14AC4F8 + 0x04),
    *(unsigned int *)(ADDR_14AC4F8 + 0x08),*(unsigned int *)(ADDR_14AC4F8 + 0x0c),*(unsigned int *)(ADDR_14AC4F8 + 0x10));
  d2_SetElementValue(v12,0,1,io_OptHelpEvents);
  d2_SetValueGaugeFlags(v12,0x82);
  d2_SetValueGaugeLabel(v12,*(unsigned int *)(ADDR_14AC4F8 + 0xa0));
  d2_SetValueGaugeStepLabels(v12,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetSlotVisibility(v12,0);
  d2_SetElementValue(v14,0,1,*(unsigned int *)&io_OptPanelHelp & 0xff);
  d2_SetValueGaugeFlags(v14,0x82);
  d2_SetValueGaugeLabel(v14,*(unsigned int *)(ADDR_14AC4F8 + 0xac));
  d2_SetValueGaugeStepLabels(v14,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetElementValue(v13,0,1,io_OptHints);
  d2_SetValueGaugeFlags(v13,0x82);
  d2_SetValueGaugeLabel(v13,*(unsigned int *)(ADDR_14AC4F8 + 0xa8));
  d2_SetValueGaugeStepLabels(v13,2,*(unsigned int *)(ADDR_14AC4F8 + 0x14),*(unsigned int *)(ADDR_14AC4F8 + 0x18));
  d2_SetForm(v3,3);
  d2_CreateButtonRow(*(unsigned int *) &d2_CurrentWindowId,0,&selection[0],2,*(unsigned int *)(ADDR_14AC4F8 + 0xb0),*(unsigned int *)(ADDR_14AC4F8 + 0xb4));
  sel0 = selection[0];
  sel1 = selection[1];
  if (main_RunFrameLoop((void *)d2_ShowGameOptions,v16)) {
    do {
      if ((*(unsigned int *) &io_RightButtonReleased) || (*(unsigned char *) &io_LastKeyScancode == 1))
        *(unsigned int *) &d2_DialogCloseRequested = 1;
      if (d2_DialogButtonAction != -1) {
        v15 = *(unsigned int *) &d2_CurrentElementId;
        if (v15 == sel0) {
          v1 = 1;
          *(unsigned int *) &d2_DialogCloseRequested = 1;
        }
        else if (v15 == sel1) {
          *(unsigned int *) &d2_DialogCloseRequested = 1;
        }
      }
    } while (main_RunFrameLoop((void *)d2_ShowGameOptions,v16));
    if (v1) {
      io_OptGameSpeed = d2_GetControlValue(v4);
      io_OptCameraSpeed = d2_GetControlValue(v7);
      io_OptMouseSpeed = d2_GetControlValue(v5);
      io_OptScrollSpeed = d2_GetControlValue(v6);
      io_OptInvertMouse = 0;
      io_OptShowCursorTxt = d2_GetControlValue(v9);
      io_OptShowGebInfo = d2_GetControlValue(v10);
      io_OptHelpEvents = d2_GetControlValue(v12);
      io_OptHints = d2_GetControlValue(v13);
      io_OptPanelHelp = d2_GetControlValue(v14);
      v16 = d2_GetControlValue(v11);
      if (v16 != (*(unsigned int *)&io_OptPanelMode & 0xff)) {
        io_OptPanelMode = d2_GetControlValue(v11);
        d2_SetFormVisibility(v3,0);
        if (*(unsigned char *) &gm_InWorldHud) {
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
