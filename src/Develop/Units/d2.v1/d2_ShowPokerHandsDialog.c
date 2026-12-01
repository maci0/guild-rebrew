#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern s_1015f4c d2_WindowMetricsView[];

extern int d2_CurrentWindowId, d2_DialogButtonAction;
int __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char *, ...);
void __cdecl d2_CreateButtonRow(int, int, int *, int, ...);
int __cdecl d2_CreateWindowScrollbar(int, int, int, int, int, int *, int *, int *);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl d2_ShowTxt(int, int, char *, int);
void __cdecl d2_SetElementFont(int, int);
int __cdecl main_RunFrameLoop(void *, int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLDDE)
#define POKER_FORM 0x65710c
#define POKER_BUTTON_TEXT 0x145aba4
#define POKER_WINDOW_METRIC 0xfbb3ac
#define POKER_WINDOW_EXTENT 0xfbb5f4
#define POKER_QUIT_FLAG 0x14737e0
#define POKER_WINDOW_CLOSE 0x71d770
#define POKER_CLICK_ID 0x627b78
#define POKER_TEXT_0 0x145ab7c
#define POKER_TEXT_1 0x145ab80
#define POKER_TEXT_2 0x145ab84
#define POKER_TEXT_3 0x145ab88
#define POKER_TEXT_4 0x145ab8c
#define POKER_TEXT_5 0x145ab90
#define POKER_TEXT_6 0x145ab94
#define POKER_TEXT_7 0x145ab98
#else
#define POKER_FORM 0x6ad604
#define POKER_BUTTON_TEXT 0x14b5c44
#define POKER_WINDOW_METRIC 0x1015f4c
#define POKER_WINDOW_EXTENT 0x1016194
#define POKER_QUIT_FLAG 0x14ce8e0
#define POKER_WINDOW_CLOSE 0x774654
#define POKER_CLICK_ID 0x67d370
#define POKER_TEXT_0 0x14b5c1c
#define POKER_TEXT_1 0x14b5c20
#define POKER_TEXT_2 0x14b5c24
#define POKER_TEXT_3 0x14b5c28
#define POKER_TEXT_4 0x14b5c2c
#define POKER_TEXT_5 0x14b5c30
#define POKER_TEXT_6 0x14b5c34
#define POKER_TEXT_7 0x14b5c38
#endif

/* ADDRESS: GOLDTL 0x005e7e30 */
/* ADDRESS: GOLDDE 0x005c90e0 */
void __cdecl d2_ShowPokerHandsDialog(void)
{
  int v2, v3, v4, v5, v6, v7, v8;
  v2 = d2_LoadForm(0,0,(char *)POKER_FORM);
  if (v2 == -1)
    return;
  d2_SetOverlayAnimation(0,0);
  d2_CenterDialogWindows(v2);
  d2_SetForm(v2,1);
  io_AppendText((char *)0x423e);
  d2_SetForm(v2,3);
  d2_CreateButtonRow((d2_CurrentWindowId),0,&v4,1,(*(char **)POKER_BUTTON_TEXT));
  d2_SetForm(v2,2);
  v8 = *(int *)((d2_CurrentWindowId) * 0x3cc + POKER_WINDOW_METRIC) - 0xd2;
  v3 = (d2_CurrentWindowId);
  d2_SetForm(v2,4);
  d2_CreateWindowScrollbar(0,0,(d2_CurrentWindowId),v3,0x35,&v7,&v6,&v5);
  d2_SetForm(v2,2);
  io_AppendText((char *)0x4247);
  io_AppendText((char *)0x4248);
  v3 = d2_AddElementToWindow(5,0xa0,0x779,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0xa0,0x77a,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0xa0,0x77f,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_060 = 1;
  v3 = d2_AddElementToWindow(0x65,0xa0,0x784,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_060 = 1;
  v3 = d2_AddElementToWindow(0x85,0xa0,0x78a,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_060 = 1;
  v3 = d2_ShowTxt(0xcb,0xc9,(*(char **)POKER_TEXT_0),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  v3 = d2_AddElementToWindow(5,0x10d,0x779,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0x10d,0x77a,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0x10d,0x785,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x65,0x10d,0x786,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x85,0x10d,0x78a,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_060 = 1;
  v3 = d2_ShowTxt(0xcb,0x136,(*(char **)POKER_TEXT_1),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  v3 = d2_AddElementToWindow(5,0x17a,0x781,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0x17a,0x782,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0x17a,0x783,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x65,0x17a,0x777,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_060 = 1;
  v3 = d2_AddElementToWindow(0x85,0x17a,0x77b,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_060 = 1;
  v3 = d2_ShowTxt(0xcb,0x1a3,(*(char **)POKER_TEXT_2),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  v3 = d2_AddElementToWindow(5,0x1e7,0x775,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0x1e7,0x77a,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0x1e7,0x77f,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x65,0x1e7,0x782,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x85,0x1e7,0x786,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_ShowTxt(0xcb,0x210,(*(char **)POKER_TEXT_3),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  v3 = d2_AddElementToWindow(5,0x254,0x781,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0x254,0x782,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0x254,0x783,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x65,0x254,0x789,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x85,0x254,0x78a,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_ShowTxt(0xcb,0x27d,(*(char **)POKER_TEXT_4),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  v3 = d2_AddElementToWindow(5,0x2c1,0x777,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0x2c1,0x77b,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0x2c1,0x783,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x65,0x2c1,0x787,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x85,0x2c1,0x78b,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_ShowTxt(0xcb,0x2ea,(*(char **)POKER_TEXT_5),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  v3 = d2_AddElementToWindow(5,0x32e,0x789,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0x32e,0x78a,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0x32e,0x78b,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x65,0x32e,0x78c,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x85,0x32e,0x77b,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_060 = 1;
  v3 = d2_ShowTxt(0xcb,0x357,(*(char **)POKER_TEXT_6),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  v3 = d2_AddElementToWindow(5,0x39b,0x778,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x25,0x39b,0x77c,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x45,0x39b,0x780,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x65,0x39b,0x784,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_AddElementToWindow(0x85,0x39b,0x788,(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].value_03c = 1;
  v3 = d2_ShowTxt(0xcb,0x3c4,(*(char **)POKER_TEXT_7),(d2_CurrentWindowId));
  ((D2_CONTROL_TL *)d2_Controls)[v3].width = v8;
  d2_SetElementFont(v3,0x54);
  d2_DialogButtonAction = 1;
  *(int *)((char*) &d2_WindowMetricsView[d2_CurrentWindowId] + 0x248) += 8;
  do {
    if ((*(int *)POKER_QUIT_FLAG))
      (*(int *)POKER_WINDOW_CLOSE) = 1;
    if ((d2_DialogButtonAction != -1) && ((*(int *)POKER_CLICK_ID) == v4))
      (*(int *)POKER_WINDOW_CLOSE) = 1;
  } while (main_RunFrameLoop((void *)d2_ShowPokerHandsDialog,0x777c7));
  d2_DestroyForm(v2);
}
