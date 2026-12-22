#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#endif
extern char str_menu_choose_opponents[];
extern char* d2_CurrentWindow;
extern char* g_14b5e38;
extern int g_14b5e3c;
extern int g_14b5e40;
extern int g_14b5e44;
extern int g_14b5e48;
extern int g_14b5e4c;
extern int cm_StartingBonusChoices[];
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern float flt_10_0;
extern float flt_24_0;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int sprintf(char*, const char*, ...);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* txt_TextEntries[];
#ifndef REBREW_GOLD
void d2_SetValueGaugeLabel(int, char*);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3, int label4, int label5);
#endif
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void (*)(int), int);
int d2_GetControlValue(int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_InitWindowBounds d2_UpdateWindowSpriteBounds
#define OPPONENTS_WINDOW_HEIGHT (*(short*) (d2_CurrentWindow + 0xa))
#define OPPONENTS_NAME_FORMAT "%s %c"
#define OPPONENTS_ACCEPT_ACTION 0
#else
#define OPPONENTS_WINDOW_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#define OPPONENTS_NAME_FORMAT "%s %c"
#define OPPONENTS_ACCEPT_ACTION 2
#endif

#if defined(REBREW_GOLD)
#define g_14b5e3c (*(int*) ((char*) txt_TextEntries + 0x10b1c))
#define g_14b5e40 (*(int*) ((char*) txt_TextEntries + 0x10b20))
#define g_14b5e44 (*(int*) ((char*) txt_TextEntries + 0x10b24))
#define g_14b5e48 (*(int*) ((char*) txt_TextEntries + 0x10b28))
#define g_14b5e4c (*(int*) ((char*) txt_TextEntries + 0x10b2c))
#define g_14b5e38 (*(char**) ((char*) txt_TextEntries + 0x10b18))
#endif

/* ADDRESS: GOLDDETL 0x00525680 */
/* ADDRESS: GOLDDE 0x00537040 */
void d2_RunChooseOpponentsDialog(int n)
{
	int h;
	int ids[0x10];
	char buf[0x100];
	int w;
	int x;
	int i;
	int ok;

	h = d2_LoadForm(0, 0, str_menu_choose_opponents);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x42c5));
	d2_SetForm(h, 3);
	w = (flt_10_0 / n * flt_24_0);
	x = (OPPONENTS_WINDOW_HEIGHT - w * n) / 2 + 0xe;
	for (i = 0; i < n; i++) {
		sprintf(buf, OPPONENTS_NAME_FORMAT, g_14b5e38, i + 0x41);
		ids[i] = d2_AddWindowValueGauge(0x80, x + i * w, 0xc8, 0, 0x64, 0x7b, 0x802, d2_CurrentWindowId);
		d2_SetElementValue(ids[i], 0, 4, cm_StartingBonusChoices[i]);
		d2_SetValueGaugeFlags(ids[i], 0x82);
		d2_SetValueGaugeLabel(ids[i], buf);
		d2_SetValueGaugeStepLabels(ids[i], 5, g_14b5e3c, g_14b5e40, g_14b5e44, g_14b5e48, g_14b5e4c);
	}
	d2_SetForm(h, 2);
	ok = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x7d)));
	while (main_RunFrameLoop(d2_RunChooseOpponentsDialog, 0xc6) != 0) {
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1 ||
			(d2_DialogButtonAction == OPPONENTS_ACCEPT_ACTION && d2_CurrentElementId == ok)) {
			d2_DialogCloseRequested = 1;
		}
	}
	for (i = 0; i < n; i++) {
		cm_StartingBonusChoices[i] = d2_GetControlValue(ids[i]);
	}
	d2_DestroyForm(h);
}
