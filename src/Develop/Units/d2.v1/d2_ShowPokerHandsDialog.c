#if defined(REBREW_GOLD)
typedef struct {
	short width0;
	short pad0;
	int a[142];
	int field_23c;
	int b[97];
} WINMETRICS;

typedef struct {
	int a[5];
	short width;
	short pad;
	int b[5];
	int value_02c;
	int c[8];
	int value_050;
	int rest[166];
} D2CONTROL;

extern int d2_CurrentWindowId;
extern WINMETRICS g_f8f128[];
extern D2CONTROL* d2_GoldControlTable;
extern char* g_144aae4;
extern char* g_144aabc;
extern char* g_144aac0;
extern char* g_144aac4;
extern char* g_144aac8;
extern char* g_144aacc;
extern char* g_144aad0;
extern char* g_144aad4;
extern char* g_144aad8;
extern int d2_DialogButtonAction;
extern int g_14673a0;
extern int d2_DialogCloseRequested;
extern int g_5fe710;

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int d2_AddElementToWindow(int, int, int, int);
int d2_ShowTxt(int, int, char*, int);
void d2_AssignElementFont(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
/* ADDRESS: GOLD 0x005db260 */
/* ADDRESS: GOLDDE 0x005db110 */
void d2_ShowPokerHandsDialog(void)
{
	int window_id, ui_index, close_button_id, spin_text_id, upper_button_id, lower_button_id, text_width;
	window_id = d2_LoadForm(0, 0, "Locations\\zigeuner\\poker2");
	if (window_id == -1) {
		return;
	}
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(window_id);
	d2_SetForm(window_id, 1);
	io_AppendText((char*) 0x423e);
	d2_SetForm(window_id, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, &close_button_id, 1, g_144aae4);
	d2_SetForm(window_id, 2);
	text_width = g_f8f128[d2_CurrentWindowId].width0 - 0xd2;
	ui_index = d2_CurrentWindowId;
	d2_SetForm(window_id, 4);
	d2_CreateWindowScrollbar(
		0,
		0,
		d2_CurrentWindowId,
		ui_index,
		0x35,
		&lower_button_id,
		&upper_button_id,
		&spin_text_id
	);
	d2_SetForm(window_id, 2);
	io_AppendText((char*) 0x4247);
	io_AppendText((char*) 0x4248);
	ui_index = d2_AddElementToWindow(5, 0xa0, 0x779, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0xa0, 0x77a, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0xa0, 0x77f, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_050 = 1;
	ui_index = d2_AddElementToWindow(0x65, 0xa0, 0x784, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_050 = 1;
	ui_index = d2_AddElementToWindow(0x85, 0xa0, 0x78a, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0xc9, g_144aabc, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x10d, 0x779, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x10d, 0x77a, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x10d, 0x785, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x10d, 0x786, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x10d, 0x78a, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0x136, g_144aac0, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x17a, 0x781, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x17a, 0x782, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x17a, 0x783, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x17a, 0x777, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_050 = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x17a, 0x77b, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0x1a3, g_144aac4, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x1e7, 0x775, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x1e7, 0x77a, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x1e7, 0x77f, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x1e7, 0x782, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x1e7, 0x786, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x210, g_144aac8, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x254, 0x781, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x254, 0x782, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x254, 0x783, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x254, 0x789, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x254, 0x78a, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x27d, g_144aacc, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x2c1, 0x777, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x2c1, 0x77b, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x2c1, 0x783, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x2c1, 0x787, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x2c1, 0x78b, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x2ea, g_144aad0, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x32e, 0x789, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x32e, 0x78a, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x32e, 0x78b, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x32e, 0x78c, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x32e, 0x77b, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0x357, g_144aad4, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x39b, 0x778, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x39b, 0x77c, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x39b, 0x780, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x39b, 0x784, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x39b, 0x788, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x3c4, g_144aad8, d2_CurrentWindowId);
	d2_GoldControlTable[ui_index].width = text_width;
	d2_AssignElementFont(ui_index, 0x54);
	d2_DialogButtonAction = 1;
	g_f8f128[d2_CurrentWindowId].field_23c += 8;
	do {
		if (g_14673a0) {
			d2_DialogCloseRequested = 1;
		}
		if ((d2_DialogButtonAction != -1) && (g_5fe710 == close_button_id)) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowPokerHandsDialog, 0x777c7));
	d2_DestroyForm(window_id);
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern char str_Locations_zigeuner_poker2[26];
extern s_1015f4c d2_WindowMetricsView[];

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetElementFont(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLDDETL)
#define POKER_BUTTON_TEXT ((int) txt_TextEntries + 0x10924)
#define POKER_WINDOW_EXTENT 0xfbb5f4
#define POKER_TEXT_0 ((int) txt_TextEntries + 0x108fc)
#define POKER_TEXT_1 ((int) txt_TextEntries + 0x10900)
#define POKER_TEXT_2 ((int) txt_TextEntries + 0x10904)
#define POKER_TEXT_3 ((int) txt_TextEntries + 0x10908)
#define POKER_TEXT_4 ((int) txt_TextEntries + 0x1090c)
#define POKER_TEXT_5 ((int) txt_TextEntries + 0x10910)
#define POKER_TEXT_6 ((int) txt_TextEntries + 0x10914)
#define POKER_TEXT_7 ((int) txt_TextEntries + 0x10918)
#else
#define POKER_BUTTON_TEXT ((int) txt_TextEntries + 0x10924)
#define POKER_WINDOW_EXTENT 0x1016194
#define POKER_TEXT_0 ((int) txt_TextEntries + 0x108fc)
#define POKER_TEXT_1 ((int) txt_TextEntries + 0x10900)
#define POKER_TEXT_2 ((int) txt_TextEntries + 0x10904)
#define POKER_TEXT_3 ((int) txt_TextEntries + 0x10908)
#define POKER_TEXT_4 ((int) txt_TextEntries + 0x1090c)
#define POKER_TEXT_5 ((int) txt_TextEntries + 0x10910)
#define POKER_TEXT_6 ((int) txt_TextEntries + 0x10914)
#define POKER_TEXT_7 ((int) txt_TextEntries + 0x10918)
#endif

/* ADDRESS: GOLDTL 0x005e7e30 */
/* ADDRESS: GOLDDETL 0x005c90e0 */
void d2_ShowPokerHandsDialog(void)
{
	int dialog_id, content_window_or_control_id, close_button_id, scroll_count_label, scroll_up_control,
		scroll_down_control, description_width;
	dialog_id = d2_LoadForm(0, 0, str_Locations_zigeuner_poker2);
	if (dialog_id == -1) {
		return;
	}
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialog_id);
	d2_SetForm(dialog_id, 1);
	io_AppendText((char*) 0x423e);
	d2_SetForm(dialog_id, 3);
	d2_CreateButtonRow((d2_CurrentWindowId), 0, &close_button_id, 1, (*(char**) POKER_BUTTON_TEXT));
	d2_SetForm(dialog_id, 2);
	description_width = *(int*) ((d2_CurrentWindowId) * 0x3cc + (int) d2_WindowMetricsView) - 0xd2;
	content_window_or_control_id = (d2_CurrentWindowId);
	d2_SetForm(dialog_id, 4);
	d2_CreateWindowScrollbar(
		0,
		0,
		(d2_CurrentWindowId),
		content_window_or_control_id,
		0x35,
		&scroll_down_control,
		&scroll_up_control,
		&scroll_count_label
	);
	d2_SetForm(dialog_id, 2);
	io_AppendText((char*) 0x4247);
	io_AppendText((char*) 0x4248);
	content_window_or_control_id = d2_AddElementToWindow(5, 0xa0, 0x779, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0xa0, 0x77a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0xa0, 0x77f, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0xa0, 0x784, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0xa0, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0xc9, (*(char**) POKER_TEXT_0), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x10d, 0x779, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x10d, 0x77a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x10d, 0x785, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x10d, 0x786, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x10d, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0x136, (*(char**) POKER_TEXT_1), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x17a, 0x781, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x17a, 0x782, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x17a, 0x783, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x17a, 0x777, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x17a, 0x77b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0x1a3, (*(char**) POKER_TEXT_2), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x1e7, 0x775, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x1e7, 0x77a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x1e7, 0x77f, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x1e7, 0x782, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x1e7, 0x786, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0x210, (*(char**) POKER_TEXT_3), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x254, 0x781, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x254, 0x782, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x254, 0x783, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x254, 0x789, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x254, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0x27d, (*(char**) POKER_TEXT_4), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x2c1, 0x777, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x2c1, 0x77b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x2c1, 0x783, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x2c1, 0x787, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x2c1, 0x78b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0x2ea, (*(char**) POKER_TEXT_5), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x32e, 0x789, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x32e, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x32e, 0x78b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x32e, 0x78c, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x32e, 0x77b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0x357, (*(char**) POKER_TEXT_6), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x39b, 0x778, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x39b, 0x77c, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x39b, 0x780, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x39b, 0x784, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x39b, 0x788, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_ShowTxt(0xcb, 0x3c4, (*(char**) POKER_TEXT_7), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_Controls)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	d2_DialogButtonAction = 1;
	*(int*) ((char*) &d2_WindowMetricsView[d2_CurrentWindowId] + 0x248) += 8;
	do {
		if ((io_RightButtonReleased)) {
			(d2_DialogCloseRequested) = 1;
		}
		if ((d2_DialogButtonAction != -1) && ((d2_CurrentElementId) == close_button_id)) {
			(d2_DialogCloseRequested) = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowPokerHandsDialog, 0x777c7));
	d2_DestroyForm(dialog_id);
}
#endif
