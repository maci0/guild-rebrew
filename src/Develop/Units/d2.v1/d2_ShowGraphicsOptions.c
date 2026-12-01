/* Gold native settings/labels and two-button UI verified at 0x005d6120. */
#if defined(REBREW_GOLD)
#define GFX_OPTIONS_FRAME_FLAGS (0x760638)
#define GFX_OPTIONS_FORM (0x62daf8)
#define GFX_OPTIONS_WINDOW_ID (0x6ed938)
#define GFX_OPTIONS_RESOLUTION (0x6f2f94)
#define GFX_OPTIONS_CONTROL1_SETTING (0x6f35c4)
#define GFX_OPTIONS_CONTROL2_SETTING (0x6f35c5)
#define GFX_OPTIONS_CONTROL5_SETTING (0x6f35c6)
#define GFX_OPTIONS_CONTROL6_SETTING (0x6f35c7)
#define GFX_OPTIONS_CONTROL4_SETTING (0x6f35c8)
#define GFX_OPTIONS_CONTROL8_SETTING (0x6f35c9)
#define GFX_OPTIONS_CONTROL3_SETTING (0x6f35ca)
#define GFX_OPTIONS_CONTROL7_SETTING (0x6f35cc)
#define GFX_OPTIONS_RESOLUTION_LOCK (0x6f25ac)
#define GFX_OPTIONS_ACCEPT_TEXT (0x1441448)
#define GFX_OPTIONS_CANCEL_TEXT (0x144144c)
#define GFX_OPTIONS_ADVANCED_TEXT (0x0)
#define GFX_OPTIONS_CLOSE_INPUT (0x14673a0)
#define GFX_OPTIONS_CLOSE_KEY (0x1468410)
#define GFX_OPTIONS_CLOSE_STATE (0x6f22a0)
#define GFX_OPTIONS_SELECTED_ACTION (0x5fe710)
#define GFX_OPTIONS_RESET_STATE (0x6f25a0)
#define GFX_OPTIONS_RELOAD_STATE (0x6f259c)
#define GFX_OPTIONS_APPLY_STATE (0x6f25a4)
#define GFX_OPTIONS_COMMON_STEP0 (0x1441380)
#define GFX_OPTIONS_COMMON_STEP1 (0x1441384)
#define GFX_OPTIONS_COMMON_STEP2 (0x1441388)
#define GFX_OPTIONS_RESOLUTION_STEP0 (0x144138c)
#define GFX_OPTIONS_RESOLUTION_STEP1 (0x1441390)
#define GFX_OPTIONS_RESOLUTION_STEP2 (0x1441394)
#define GFX_OPTIONS_TOGGLE_STEP0 (0x14413ac)
#define GFX_OPTIONS_TOGGLE_STEP1 (0x14413b0)
#define GFX_OPTIONS_LABEL0 (0x144135c)
#define GFX_OPTIONS_LABEL1 (0x1441360)
#define GFX_OPTIONS_LABEL2 (0x1441364)
#define GFX_OPTIONS_LABEL3 (0x1441368)
#define GFX_OPTIONS_LABEL4 (0x144136c)
#define GFX_OPTIONS_LABEL5 (0x1441370)
#define GFX_OPTIONS_LABEL6 (0x1441374)
#define GFX_OPTIONS_LABEL7 (0x1441378)
#define GFX_OPTIONS_LABEL8 (0x144137c)
#define GFX_OPTIONS_BUTTON_COUNT 2
#define GFX_OPTIONS_HAS_ADVANCED 0
#define GFX_OPTIONS_HIDE_CONTROL3 0
#define GFX_OPTIONS_RESOLUTION_LIMIT (*(unsigned char*) 0x631227 ? 2 : (*(unsigned char*) 0x631226 ? 1 : 0))
#elif defined(REBREW_GOLDDE)
#define GFX_OPTIONS_FRAME_FLAGS (0x78c7f8)
#define GFX_OPTIONS_FORM (0x656ddc)
#define GFX_OPTIONS_WINDOW_ID (0x71b834)
#define GFX_OPTIONS_RESOLUTION (0x71e46c)
#define GFX_OPTIONS_CONTROL1_SETTING (0x71f784)
#define GFX_OPTIONS_CONTROL2_SETTING (0x71f785)
#define GFX_OPTIONS_CONTROL5_SETTING (0x71f786)
#define GFX_OPTIONS_CONTROL6_SETTING (0x71f787)
#define GFX_OPTIONS_CONTROL4_SETTING (0x71f788)
#define GFX_OPTIONS_CONTROL8_SETTING (0x71f789)
#define GFX_OPTIONS_CONTROL3_SETTING (0x71f78a)
#define GFX_OPTIONS_CONTROL7_SETTING (0x71f78c)
#define GFX_OPTIONS_RESOLUTION_LOCK (0x71da84)
#define GFX_OPTIONS_ACCEPT_TEXT (0x1451508)
#define GFX_OPTIONS_CANCEL_TEXT (0x145150c)
#define GFX_OPTIONS_ADVANCED_TEXT (0x656dd4)
#define GFX_OPTIONS_CLOSE_INPUT (0x14737e0)
#define GFX_OPTIONS_CLOSE_KEY (0x1474850)
#define GFX_OPTIONS_CLOSE_STATE (0x71d770)
#define GFX_OPTIONS_SELECTED_ACTION (0x627b78)
#define GFX_OPTIONS_RESET_STATE (0x71da78)
#define GFX_OPTIONS_RELOAD_STATE (0x71da74)
#define GFX_OPTIONS_APPLY_STATE (0x71da7c)
#define GFX_OPTIONS_LABEL0 (0x145141c)
#define GFX_OPTIONS_LABEL1 (0x1451420)
#define GFX_OPTIONS_LABEL2 (0x1451424)
#define GFX_OPTIONS_LABEL3 (0x1451428)
#define GFX_OPTIONS_LABEL4 (0x145142c)
#define GFX_OPTIONS_LABEL5 (0x1451430)
#define GFX_OPTIONS_LABEL6 (0x1451434)
#define GFX_OPTIONS_LABEL7 (0x1451438)
#define GFX_OPTIONS_LABEL8 (0x145143c)
#define GFX_OPTIONS_COMMON_STEP0 (0x1451440)
#define GFX_OPTIONS_RESOLUTION_STEP0 (0x145144c)
#define GFX_OPTIONS_COMMON_STEP1 (0x1451444)
#define GFX_OPTIONS_RESOLUTION_STEP1 (0x1451450)
#define GFX_OPTIONS_COMMON_STEP2 (0x1451448)
#define GFX_OPTIONS_RESOLUTION_STEP2 (0x1451454)
#define GFX_OPTIONS_TOGGLE_STEP0 (0x145146c)
#define GFX_OPTIONS_TOGGLE_STEP1 (0x1451470)
#else
#define GFX_OPTIONS_FRAME_FLAGS (0x7e46ac)
#define GFX_OPTIONS_FORM (0x6ad2d4)
#define GFX_OPTIONS_WINDOW_ID (0x772514)
#define GFX_OPTIONS_RESOLUTION (0x77534c)
#define GFX_OPTIONS_CONTROL1_SETTING (0x776664)
#define GFX_OPTIONS_CONTROL2_SETTING (0x776665)
#define GFX_OPTIONS_CONTROL5_SETTING (0x776666)
#define GFX_OPTIONS_CONTROL6_SETTING (0x776667)
#define GFX_OPTIONS_CONTROL4_SETTING (0x776668)
#define GFX_OPTIONS_CONTROL8_SETTING (0x776669)
#define GFX_OPTIONS_CONTROL3_SETTING (0x77666a)
#define GFX_OPTIONS_CONTROL7_SETTING (0x77666c)
#define GFX_OPTIONS_RESOLUTION_LOCK (0x774964)
#define GFX_OPTIONS_ACCEPT_TEXT (0x14ac5a8)
#define GFX_OPTIONS_CANCEL_TEXT (0x14ac5ac)
#define GFX_OPTIONS_ADVANCED_TEXT (0x6ad2cc)
#define GFX_OPTIONS_CLOSE_INPUT (0x14ce8e0)
#define GFX_OPTIONS_CLOSE_KEY (0x14cf950)
#define GFX_OPTIONS_CLOSE_STATE (0x774654)
#define GFX_OPTIONS_SELECTED_ACTION (0x67d370)
#define GFX_OPTIONS_RESET_STATE (0x774958)
#define GFX_OPTIONS_RELOAD_STATE (0x774954)
#define GFX_OPTIONS_APPLY_STATE (0x77495c)
#define GFX_OPTIONS_LABEL0 (0x14ac4bc)
#define GFX_OPTIONS_LABEL1 (0x14ac4c0)
#define GFX_OPTIONS_LABEL2 (0x14ac4c4)
#define GFX_OPTIONS_LABEL3 (0x14ac4c8)
#define GFX_OPTIONS_LABEL4 (0x14ac4cc)
#define GFX_OPTIONS_LABEL5 (0x14ac4d0)
#define GFX_OPTIONS_LABEL6 (0x14ac4d4)
#define GFX_OPTIONS_LABEL7 (0x14ac4d8)
#define GFX_OPTIONS_LABEL8 (0x14ac4dc)
#define GFX_OPTIONS_COMMON_STEP0 (0x14ac4e0)
#define GFX_OPTIONS_RESOLUTION_STEP0 (0x14ac4ec)
#define GFX_OPTIONS_COMMON_STEP1 (0x14ac4e4)
#define GFX_OPTIONS_RESOLUTION_STEP1 (0x14ac4f0)
#define GFX_OPTIONS_COMMON_STEP2 (0x14ac4e8)
#define GFX_OPTIONS_RESOLUTION_STEP2 (0x14ac4f4)
#define GFX_OPTIONS_TOGGLE_STEP0 (0x14ac50c)
#define GFX_OPTIONS_TOGGLE_STEP1 (0x14ac510)
#endif

#if !defined(REBREW_GOLD)
#define GFX_OPTIONS_BUTTON_COUNT 3
#define GFX_OPTIONS_HAS_ADVANCED 1
#define GFX_OPTIONS_HIDE_CONTROL3 1
#define GFX_OPTIONS_RESOLUTION_LIMIT 2
#endif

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

#if defined(REBREW_GOLD)
#define d2_DialogButtonAction (*(int*) 0xf8a668)
void __cdecl d2_FreeWindowSlot(int);
void __cdecl d2_ApplyElementEnabled(int, int);
void __cdecl d2_SetElementPipeStrings(int, int, ...);
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_SetSlotVisibility d2_ApplyElementEnabled
#define d2_SetValueGaugeStepLabels d2_SetElementPipeStrings
#endif

/* ADDRESS: GOLDTL 0x005e2b60 */
/* ADDRESS: GOLDDE 0x005c40b0 */
void __cdecl d2_ShowGraphicsOptions(void)
{
  int v1, selection[GFX_OPTIONS_BUTTON_COUNT];
  unsigned char v2, v3;
  unsigned int v4, v5, v6, v7, v8, v9, v10, v11, v12, v14, v15;
  v14 = *(unsigned int *)GFX_OPTIONS_FRAME_FLAGS & ~0x2000;
  v1 = 0;
  v4 = d2_LoadForm(0,0,(char *)GFX_OPTIONS_FORM);
  d2_UpdateViewportCenter(v14);
  d2_PositionFormWindows(v4,1);
  d2_CenterForm(v4,2);
  d2_SetForm(v4,0);
  d2_InitWindowBounds(*(unsigned int *)GFX_OPTIONS_WINDOW_ID);
  d2_SetOverlayAnimation(0,0);
  d2_SetForm(v4,2);
  io_AppendText((char *)0x1c5a);
  d2_SetForm(v4,1);
  v15 = d2_GetWindowListItem(v4,1,0);
  v5 = d2_GetWindowListItem(v4,1,1);
  v6 = d2_GetWindowListItem(v4,1,2);
  v7 = d2_GetWindowListItem(v4,1,3);
  v8 = d2_GetWindowListItem(v4,1,4);
  v9 = d2_GetWindowListItem(v4,1,5);
  if (GFX_OPTIONS_HIDE_CONTROL3) d2_SetSlotVisibility(v7,0);
  v10 = d2_GetWindowListItem(v4,1,6);
  v11 = d2_GetWindowListItem(v4,1,7);
  v12 = d2_GetWindowListItem(v4,1,8);
  d2_SetElementValue(v15,0,GFX_OPTIONS_RESOLUTION_LIMIT,*(unsigned int *)GFX_OPTIONS_RESOLUTION & 0xff);
  d2_SetValueGaugeFlags(v15,0x82);
  d2_SetValueGaugeLabel(v15,*(unsigned int *)GFX_OPTIONS_LABEL0);
  d2_SetValueGaugeStepLabels(v15,3,*(unsigned int *)GFX_OPTIONS_RESOLUTION_STEP0,*(unsigned int *)GFX_OPTIONS_RESOLUTION_STEP1,*(unsigned int *)GFX_OPTIONS_RESOLUTION_STEP2);
  d2_SetElementValue(v5,0,2,*(unsigned int *)GFX_OPTIONS_CONTROL1_SETTING & 0xff);
  d2_SetValueGaugeFlags(v5,0x82);
  d2_SetValueGaugeLabel(v5,*(unsigned int *)GFX_OPTIONS_LABEL1);
  d2_SetValueGaugeStepLabels(v5,3,*(unsigned int *)GFX_OPTIONS_COMMON_STEP0,*(unsigned int *)GFX_OPTIONS_COMMON_STEP1,*(unsigned int *)GFX_OPTIONS_COMMON_STEP2);
  d2_SetElementValue(v6,0,2,*(unsigned int *)GFX_OPTIONS_CONTROL1_SETTING >> 8 & 0xff);
  d2_SetValueGaugeFlags(v6,0x82);
  d2_SetValueGaugeLabel(v6,*(unsigned int *)GFX_OPTIONS_LABEL2);
  d2_SetValueGaugeStepLabels(v6,3,*(unsigned int *)GFX_OPTIONS_COMMON_STEP0,*(unsigned int *)GFX_OPTIONS_COMMON_STEP1,*(unsigned int *)GFX_OPTIONS_COMMON_STEP2);
  d2_SetElementValue(v7,0,2,*(unsigned int *)GFX_OPTIONS_CONTROL4_SETTING >> 0x10 & 0xff);
  d2_SetValueGaugeFlags(v7,0x82);
  d2_SetValueGaugeLabel(v7,*(unsigned int *)GFX_OPTIONS_LABEL3);
  d2_SetValueGaugeStepLabels(v7,3,*(unsigned int *)GFX_OPTIONS_COMMON_STEP0,*(unsigned int *)GFX_OPTIONS_COMMON_STEP1,*(unsigned int *)GFX_OPTIONS_COMMON_STEP2);
  d2_SetElementValue(v8,0,1,*(unsigned int *)GFX_OPTIONS_CONTROL4_SETTING & 0xff);
  d2_SetValueGaugeFlags(v8,0x82);
  d2_SetValueGaugeLabel(v8,*(unsigned int *)GFX_OPTIONS_LABEL4);
  d2_SetValueGaugeStepLabels(v8,2,*(unsigned int *)GFX_OPTIONS_TOGGLE_STEP0,*(unsigned int *)GFX_OPTIONS_TOGGLE_STEP1);
  d2_SetElementValue(v9,0,1,*(unsigned int *)GFX_OPTIONS_CONTROL1_SETTING >> 0x10 & 0xff);
  d2_SetValueGaugeFlags(v9,0x82);
  d2_SetValueGaugeLabel(v9,*(unsigned int *)GFX_OPTIONS_LABEL5);
  d2_SetValueGaugeStepLabels(v9,2,*(unsigned int *)GFX_OPTIONS_COMMON_STEP0,*(unsigned int *)GFX_OPTIONS_COMMON_STEP2);
  d2_SetElementValue(v10,0,2,*(unsigned int *)GFX_OPTIONS_CONTROL1_SETTING >> 0x18);
  d2_SetValueGaugeFlags(v10,0x82);
  d2_SetValueGaugeLabel(v10,*(unsigned int *)GFX_OPTIONS_LABEL6);
  d2_SetValueGaugeStepLabels(v10,3,*(unsigned int *)GFX_OPTIONS_COMMON_STEP0,*(unsigned int *)GFX_OPTIONS_COMMON_STEP1,*(unsigned int *)GFX_OPTIONS_COMMON_STEP2);
  d2_SetElementValue(v11,0x32,100,100 - (*(unsigned int *)GFX_OPTIONS_CONTROL7_SETTING & 0xff));
  d2_SetValueGaugeFlags(v11,0x882);
  d2_SetValueGaugeLabel(v11,*(unsigned int *)GFX_OPTIONS_LABEL7);
  d2_SetElementValue(v12,0,2,*(unsigned int *)GFX_OPTIONS_CONTROL4_SETTING >> 8 & 0xff);
  d2_SetValueGaugeFlags(v12,0x82);
  d2_SetValueGaugeLabel(v12,*(unsigned int *)GFX_OPTIONS_LABEL8);
  d2_SetValueGaugeStepLabels(v12,3,*(unsigned int *)GFX_OPTIONS_COMMON_STEP0,*(unsigned int *)GFX_OPTIONS_COMMON_STEP1,*(unsigned int *)GFX_OPTIONS_COMMON_STEP2);
  if (*(unsigned char *)GFX_OPTIONS_RESOLUTION_LOCK)
    d2_SetSlotVisibility(v15,0);
  d2_SetForm(v4,3);
#if defined(REBREW_GOLD)
  d2_CreateButtonRow(*(unsigned int *)GFX_OPTIONS_WINDOW_ID, 0, &selection[0],
      2, *(unsigned int *)GFX_OPTIONS_ACCEPT_TEXT,
      *(unsigned int *)GFX_OPTIONS_CANCEL_TEXT);
#else
  d2_CreateButtonRow(*(unsigned int *)GFX_OPTIONS_WINDOW_ID, 0, &selection[0],
      3, *(unsigned int *)GFX_OPTIONS_ACCEPT_TEXT,
      *(unsigned int *)GFX_OPTIONS_CANCEL_TEXT, (char *)GFX_OPTIONS_ADVANCED_TEXT);
#endif
  if (main_RunFrameLoop((void *)d2_ShowGraphicsOptions,v14)) {
    do {
      if ((*(unsigned int *)GFX_OPTIONS_CLOSE_INPUT) || (*(unsigned char *)GFX_OPTIONS_CLOSE_KEY == 1))
        *(unsigned int *)GFX_OPTIONS_CLOSE_STATE = 1;
      if (d2_DialogButtonAction != -1) {
        if (*(unsigned int *)GFX_OPTIONS_SELECTED_ACTION != selection[0]) {
          if (*(unsigned int *)GFX_OPTIONS_SELECTED_ACTION != selection[1]) {
            if (GFX_OPTIONS_HAS_ADVANCED && *(unsigned int *)GFX_OPTIONS_SELECTED_ACTION == selection[2]) {
              d2_SetFormVisibility(v4,0);
              d2_RunAdvancedGfxOptionsDialog();
              d2_SetFormVisibility(v4,1);
              d2_SetSlotVisibility(v7,0);
              if (*(unsigned char *)GFX_OPTIONS_RESOLUTION_LOCK)
                d2_SetSlotVisibility(v15,0);
            }
          }
          else {
            *(unsigned int *)GFX_OPTIONS_CLOSE_STATE = 1;
          }
        }
        else {
          v1 = 1;
          *(unsigned int *)GFX_OPTIONS_CLOSE_STATE = 1;
        }
      }
    } while (main_RunFrameLoop((void *)d2_ShowGraphicsOptions,v14));
    if (v1) {
      v2 = d2_GetControlValue(v5);
      *(unsigned char *)GFX_OPTIONS_CONTROL1_SETTING = v2;
      v2 = d2_GetControlValue(v6);
      *(unsigned char *)GFX_OPTIONS_CONTROL2_SETTING = v2;
      v2 = d2_GetControlValue(v9);
      *(unsigned char *)GFX_OPTIONS_CONTROL5_SETTING = v2;
      v2 = d2_GetControlValue(v10);
      *(unsigned char *)GFX_OPTIONS_CONTROL6_SETTING = v2;
      v2 = d2_GetControlValue(v8);
      *(unsigned char *)GFX_OPTIONS_CONTROL4_SETTING = v2;
      v2 = d2_GetControlValue(v12);
      *(unsigned char *)GFX_OPTIONS_CONTROL8_SETTING = v2;
      v2 = d2_GetControlValue(v7);
      *(unsigned char *)GFX_OPTIONS_CONTROL3_SETTING = v2;
      v3 = d2_GetControlValue(v11);
      *(unsigned char *)GFX_OPTIONS_CONTROL7_SETTING = 100 - v3;
      io_SaveIniSettings();
      d3_ApplyGraphicsOptions();
    }
  }
  v14 = d2_GetControlValue(v15);
  if ((v14 != (*(unsigned int *)GFX_OPTIONS_RESOLUTION & 0xff)) && (v1)) {
    v2 = d2_GetControlValue(v15);
    *(unsigned char *)GFX_OPTIONS_RESOLUTION = v2;
    io_SaveIniSettings();
    *(unsigned int *)GFX_OPTIONS_RESET_STATE = 0;
    *(unsigned int *)GFX_OPTIONS_RELOAD_STATE = 1;
    *(unsigned int *)GFX_OPTIONS_APPLY_STATE = 1;
    io_LoadIniSettings();
  }
  d2_DestroyForm(v4);
}
