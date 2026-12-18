#if defined(REBREW_GOLD)
#include "Develop/client_types.h"

/* SIZE 0xf8 */
struct ProfessionChoiceMessage {
	int f0;
	char b4;
	char pad5[3];
	int request_handle;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int actor_handle;
	char stat_id;
	char pad5d[3];
	int wealth_amount;
	char pad64[0x94];
};

typedef struct ProfessionActorView {
	unsigned short id;
	short pad2;
	int handle;
} ProfessionActorView;

typedef struct ProfessionRequestView {
	unsigned short id;
	short pad2;
	int handle;
	char pad8;
	unsigned char female;
} ProfessionRequestView;

typedef struct ProfessionLayoutView {
	char pad0[0x1d978];
	short item_width;
} ProfessionLayoutView;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

extern char* g_143a97c[];

int d2_LoadForm(int x, int y, char* form_name);
void d2_CenterTopLevelWindows(int k);
int d2_SetForm(int form_index, int window_index);
int io_AppendText(char* format_selector, ...);
int d2_AddElementToWindow(int x, int y, int id, int win);
int main_RunFrameLoop(void* handler_fn, int flags);
int gm_GetRangeStatId(int range, int level);
void cm_SendCopyEntityData(struct ProfessionChoiceMessage* packet);
void d2_FreeWindowSlot(int index);

#define PROFESSION_FORM "privillegien\\CHOOSEPROFESSION2"
#define PROFESSION_WIDTH (d2_Windows[d2_CurrentWindowId].width)
#define PROFESSION_HEIGHT (d2_Windows[d2_CurrentWindowId].height)
#define PROFESSION_CONTROL ((char*) d2_Controls + control_id * 0x2ec)
#define PROFESSION_SHOWN (*(int*) (PROFESSION_CONTROL + 0x4c))
#define PROFESSION_FLAGS (*(int*) (PROFESSION_CONTROL + 0x1c0))
#define PROFESSION_TEXT (PROFESSION_CONTROL + 0xbc)
#define PROFESSION_COLOR (*(int*) (PROFESSION_CONTROL + 0x1bc))
/* ADDRESS: GOLD 0x005cf3b0 */
int d2_ShowChooseProfessionDialog2(void* actor, void* request)
{
	ProfessionActorView* actor_view = actor;
	ProfessionRequestView* request_view = request;
	int column_width;
	int wealth_amount;
	int form_index;
	int row_height;
	struct ProfessionChoiceMessage message;
	int item_inset;
	int control_id;
	char* text_dest;
	char* text_src;
	int action_index;
	char text_byte;
	int item_number;
	int clicked;

	wealth_amount = (gm_CalcPersonWealth(actor_view->id) * 0.015f);
	form_index = d2_LoadForm(0, 0, PROFESSION_FORM);
	d2_CenterTopLevelWindows(form_index);
	d2_SetForm(form_index, 0);
	column_width = (PROFESSION_WIDTH - 0x40) / 5;
	row_height = (PROFESSION_HEIGHT - 0x84) / 3;
	item_inset = (column_width - ((ProfessionLayoutView*) d2_FileObjTable)->item_width) / 2;
	io_AppendText((char*) (0x1a9a), (request_view->female != 0) + 0x1aa0, request_view->id, wealth_amount);
	for (item_number = 1; item_number <= 15; item_number++) {
		control_id = d2_AddElementToWindow(
			(item_number - 1) % 5 * column_width + item_inset + 0x20,
			(item_number - 1) / 5 * row_height + item_inset + 0x64,
			item_number - 1 + 0x5a2,
			d2_CurrentWindowId
		);
		PROFESSION_SHOWN = 1;
		PROFESSION_FLAGS = 3;
		text_src = g_143a97c[item_number - 1];
		text_dest = PROFESSION_TEXT;
		do {
			text_byte = *text_src++;
			*text_dest++ = text_byte;
		} while (text_byte != 0);
		PROFESSION_COLOR = 0x56;
	}
	clicked = 0;
	while (main_RunFrameLoop(d2_ShowChooseProfessionDialog2, main_LoopFlags) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (io_LeftButtonPressed != 0) {
			clicked = 1;
			for (action_index = 0; action_index <= 15; action_index++) {
				if (d2_DialogButtonAction == action_index + 0x5a2) {
					message.b36 = 0x12;
					message.request_handle = request_view->handle;
					message.b4 = 0x5e;
					message.fc = -1;
					message.actor_handle = actor_view->handle;
					message.stat_id = gm_GetRangeStatId(action_index + 1, clicked);
					message.wealth_amount = wealth_amount;
					cm_SendCopyEntityData(&message);
					d2_DialogCloseRequested = clicked;
					break;
				}
			}
		}
	}
	d2_FreeWindowSlot(form_index);
	return clicked;
}
#else
#if defined(REBREW_GOLD)
#include "Develop/client_types.h"

/* SIZE 0xf8 */
struct ProfessionChoiceMessage {
	int f0;
	char b4;
	char pad5[3];
	int request_handle;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int actor_handle;
	char stat_id;
	char pad5d[3];
	int wealth_amount;
	char pad64[0x94];
};

typedef struct ProfessionActorView {
	unsigned short id;
	short pad2;
	int handle;
} ProfessionActorView;

typedef struct ProfessionRequestView {
	unsigned short id;
	short pad2;
	int handle;
	char pad8;
	unsigned char female;
} ProfessionRequestView;

#include "Develop/Units/d2.v1/d2_window_view.h"

typedef struct ProfessionLayoutView {
	char pad0[0x1d978];
	short item_width;
} ProfessionLayoutView;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
int d2_LoadForm(int x, int y, char* form_name);
void d2_CenterDialogWindows(int form_index);
int d2_SetForm(int form_index, int window_index);
int io_AppendText(char* format_selector, ...);
int d2_AddElementToWindow(int x, int y, int id, int win);
int main_RunFrameLoop(void* handler_fn, int flags);
int gm_GetRangeStatId(int range, int level);
void cm_SendCopyEntityData(struct ProfessionChoiceMessage* packet);
void d2_DestroyForm(int form_index);

extern char str_privillegien_CHOOSEPROFESSION2[];
#define PROFESSION_FORM str_privillegien_CHOOSEPROFESSION2
#define PROFESSION_WIDTH (*(short*) (0xf8f128 + d2_CurrentWindowId * 0x3c4))
#define PROFESSION_HEIGHT (*(short*) (0xf8f12a + d2_CurrentWindowId * 0x3c4))
#define PROFESSION_CONTROL ((char*) d2_Controls + control_id * 0x2ec)
#define PROFESSION_SHOWN (*(int*) (PROFESSION_CONTROL + 0x4c))
#define PROFESSION_FLAGS (*(int*) (PROFESSION_CONTROL + 0x1c0))
#define PROFESSION_TEXT (PROFESSION_CONTROL + 0xbc)
#define PROFESSION_COLOR (*(int*) (PROFESSION_CONTROL + 0x1bc))
#define PROFESSION_TEXT_TABLE ((char**) 0x143a97c)

int d2_ShowChooseProfessionDialog2(void* actor, void* request)
{
	ProfessionActorView* actor_view = actor;
	ProfessionRequestView* request_view = request;
	int column_width;
	int wealth_amount;
	int form_index;
	int row_height;
	struct ProfessionChoiceMessage message;
	int item_inset;
	int control_id;
	char* text_dest;
	char* text_src;
	int action_index;
	char text_byte;
	int item_number;
	int clicked;
	char** text_cursor;

	wealth_amount = (gm_CalcPersonWealth(actor_view->id) * 0.015f);
	form_index = d2_LoadForm(0, 0, PROFESSION_FORM);
	d2_CenterDialogWindows(form_index);
	d2_SetForm(form_index, 0);
	column_width = (PROFESSION_WIDTH - 0x40) / 5;
	row_height = (PROFESSION_HEIGHT - 0x84) / 3;
	item_inset = (column_width - ((ProfessionLayoutView*) d2_FileObjTable)->item_width) / 2;
	io_AppendText((char*) (0x1a9a), (request_view->female != 0) + 0x1aa0, request_view->id, wealth_amount);
	text_cursor = PROFESSION_TEXT_TABLE;
	for (item_number = 1; item_number <= 15;) {
		control_id = d2_AddElementToWindow(
			(item_number - 1) % 5 * column_width + item_inset + 0x20,
			(item_number - 1) / 5 * row_height + item_inset + 0x64,
			item_number - 1 + 0x5a2,
			d2_CurrentWindowId
		);
		PROFESSION_SHOWN = 1;
		PROFESSION_FLAGS = 3;
		text_src = *text_cursor;
		text_dest = PROFESSION_TEXT;
		do {
			text_byte = *text_src++;
			*text_dest++ = text_byte;
		} while (text_byte != 0);
		item_number++;
		PROFESSION_COLOR = 0x56;
		text_cursor++;
	}
	clicked = 0;
	while (main_RunFrameLoop(d2_ShowChooseProfessionDialog2, main_LoopFlags) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (io_LeftButtonPressed != 0) {
			clicked = 1;
			for (action_index = 0; action_index <= 15; action_index++) {
				if (d2_DialogButtonAction == action_index + 0x5a2) {
					message.b36 = 0x12;
					message.request_handle = request_view->handle;
					message.b4 = 0x5e;
					message.fc = -1;
					message.actor_handle = actor_view->handle;
					message.stat_id = gm_GetRangeStatId(action_index + 1, clicked);
					message.wealth_amount = wealth_amount;
					cm_SendCopyEntityData(&message);
					d2_DialogCloseRequested = clicked;
					break;
				}
			}
		}
	}
	d2_DestroyForm(form_index);
	return clicked;
}
#else
#include "Develop/client_types.h"

/* SIZE 0xf8 */
struct ProfessionChoiceMessage {
	int f0;
	char b4;
	char pad5[3];
	int request_handle;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int actor_handle;
	char stat_id;
	char pad5d[3];
	int wealth_amount;
	char pad64[0x94];
};

typedef struct ProfessionActorView {
	unsigned short id;
	short pad2;
	int handle;
} ProfessionActorView;

typedef struct ProfessionRequestView {
	unsigned short id;
	short pad2;
	int handle;
	char pad8;
	unsigned char female;
} ProfessionRequestView;

#include "Develop/Units/d2.v1/d2_window_view.h"

typedef struct ProfessionLayoutView {
	char pad0[0x1d978];
	short item_width;
} ProfessionLayoutView;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_14a5adc[15];
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
int d2_LoadForm(int x, int y, char* form_name);
void d2_CenterDialogWindows(int form_index);
int d2_SetForm(int form_index, int window_index);
int io_AppendText(char* format_selector, ...);
int d2_AddElementToWindow(int x, int y, int id, int win);
int main_RunFrameLoop(void* handler_fn, int flags);
int gm_GetRangeStatId(int range, int level);
void cm_SendCopyEntityData(struct ProfessionChoiceMessage* packet);
void d2_DestroyForm(int form_index);

#define PROFESSION_FORM "privillegien\\CHOOSEPROFESSION2"
#define PROFESSION_WIDTH (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width)
#define PROFESSION_HEIGHT (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].height)
#define PROFESSION_SHOWN (((D2_CONTROL_TL*) d2_Controls)[control_id].value_05c)
#define PROFESSION_FLAGS (((D2_CONTROL_TL*) d2_Controls)[control_id].flags_1d0)
#define PROFESSION_TEXT (((char*) &((D2_CONTROL_TL*) d2_Controls)[control_id] + 0xcc))
#define PROFESSION_COLOR (((D2_CONTROL_TL*) d2_Controls)[control_id].value_1cc)
/* ADDRESS: GOLDDETL 0x005bce80 */
/* ADDRESS: GOLDTL 0x005db8e0 */
int d2_ShowChooseProfessionDialog2(void* actor, void* request)
{
	ProfessionActorView* actor_view = actor;
	ProfessionRequestView* request_view = request;
	int column_width;
	int wealth_amount;
	int form_index;
	int row_height;
	struct ProfessionChoiceMessage message;
	int item_inset;
	int control_id;
	char* text_dest;
	char* text_src;
	int action_index;
	char text_byte;
	int item_number;
	int clicked;

	wealth_amount = (gm_CalcPersonWealth(actor_view->id) * 0.015f);
	form_index = d2_LoadForm(0, 0, PROFESSION_FORM);
	d2_CenterDialogWindows(form_index);
	d2_SetForm(form_index, 0);
	column_width = (PROFESSION_WIDTH - 0x40) / 5;
	row_height = (PROFESSION_HEIGHT - 0x84) / 3;
	item_inset = (column_width - ((ProfessionLayoutView*) d2_FileObjTable)->item_width) / 2;
	io_AppendText((char*) (0x1a9a), (request_view->female != 0) + 0x1aa0, request_view->id, wealth_amount);
	for (item_number = 1; item_number <= 15; item_number++) {
		control_id = d2_AddElementToWindow(
			(item_number - 1) % 5 * column_width + item_inset + 0x20,
			(item_number - 1) / 5 * row_height + item_inset + 0x64,
			item_number - 1 + 0x5a2,
			d2_CurrentWindowId
		);
		PROFESSION_SHOWN = 1;
		PROFESSION_FLAGS = 3;
		text_src = g_14a5adc[item_number - 1];
		text_dest = PROFESSION_TEXT;
		do {
			text_byte = *text_src++;
			*text_dest++ = text_byte;
		} while (text_byte != 0);
		PROFESSION_COLOR = 0x56;
	}
	clicked = 0;
	while (main_RunFrameLoop(d2_ShowChooseProfessionDialog2, main_LoopFlags) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (io_LeftButtonPressed != 0) {
			clicked = 1;
			for (action_index = 0; action_index <= 15; action_index++) {
				if (d2_DialogButtonAction == action_index + 0x5a2) {
					message.b36 = 0x12;
					message.request_handle = request_view->handle;
					message.b4 = 0x5e;
					message.fc = -1;
					message.actor_handle = actor_view->handle;
					message.stat_id = gm_GetRangeStatId(action_index + 1, clicked);
					message.wealth_amount = wealth_amount;
					cm_SendCopyEntityData(&message);
					d2_DialogCloseRequested = clicked;
					break;
				}
			}
		}
	}
	d2_DestroyForm(form_index);
	return clicked;
}
#endif
#endif
