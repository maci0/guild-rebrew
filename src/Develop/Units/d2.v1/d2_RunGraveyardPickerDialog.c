/* Graveyard picker and the three functions that fill its lists, in native order.
 * MSVC 6 keeps fields of the local dialog state in registers over these calls
 * only when the callees are defined above the dialog. */

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* Gold view of a control record; the member names follow the T&L record. */
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width; /* 0x014 */
	char pad16[0x28 - 0x16];
	int value_038; /* 0x028 */
	int value_03c; /* 0x02c */
	char pad30[0x4c - 0x30];
	int value_05c; /* 0x04c */
	char pad50[0x5c - 0x50];
	int value_06c; /* 0x05c */
	char pad60[0x1c0 - 0x60];
	int flags_1d0; /* 0x1c0 */
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object; /* 0x2e8 */
} D2_CONTROL_TL;             /* SIZE 0x2ec */
#endif

typedef struct SlotItem {
	int id;
	int flag;
} SlotItem;

typedef struct DialogEntry {
	int btn; /* 0x00 focus widget handle */
	SlotItem* item;
	int id;
	unsigned char kind;
	char pad_0d[3];
} DialogEntry; /* SIZE 0x10 */

typedef struct DialogRow {
	int btn; /* 0x00 focus widget handle */
	char* item;
	int id;
} DialogRow; /* SIZE 0x0c */

/* State of the picker, filled by the three populate functions. */
typedef struct DialogState {
	int handle; /* 0x000 */
	int title_window;
	int slot; /* 0x008 */
	int trade_window;
	int font;  /* 0x010 */
	int owner; /* 0x014 */
	int trade_scrollbar;
	int detail_window;
	int ids[4];              /* 0x020 */
	int type;                /* 0x030 */
	DialogEntry entries[16]; /* 0x034 */
	int selected;            /* 0x134 */
	int button;              /* 0x138 */
	DialogRow rows[8];       /* 0x13c */
	int row;                 /* 0x19c */
} DialogState;               /* SIZE 0x1a0 */

/* A chosen object with its id. */
typedef struct {
	char* item;
	int id;
} PickRef;

typedef struct {
	PickRef first;      /* 0x00 building slot */
	unsigned char kind; /* 0x08 slot index of the first object */
	char pad09[3];
	PickRef second; /* 0x0c hire candidate, or none with id -1 */
} PickResult;       /* SIZE 0x14 */

extern char* lpObjektePROT;
extern const int d2_GraveSlotIconIds[4];
extern const int d2_GraveSlotObjektIds[4];
extern const int he_GraveSlotTextIds[];
extern char* txt_TextEntries[];

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int io_FormatTextBuffer(void*, ...);
void d2_SetElementEnabled(int, int);
void d2_SetElementFont(int, int);
void d2_SetElementWidth(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void d2_UpdateWindowScroll(int);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_FormatWorkerFullName(void*, void*);
void d2_FormatCandidateRolePair(char*, char*);
void d2_DrawSegmentedBar(int, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int he_HasActiveGrabpflege(char*, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_InitWindowBounds(int);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
void* gv_FindSlotEntryFiltered(
	void* predicate_context,
	void* building_record,
	void* slot_cursor,
	int (*predicate)(void*, void*),
	int kind
);
extern const int d2_GraveyardActiveSlotIcons[4];

typedef struct SpinWindow {
	int field_00;
	char pad_04[24];
	int field_1c;
	char pad_20[932];
} SpinWindow;

extern SpinWindow g_f8f368[];
#else
int d2_AddElementToWindow(int, int, int, int);
void* gv_FindSlotEntryFiltered(int, char*, void*, void*, int);
extern const int d2_GraveyardActiveSlotIcons[4];
extern int d2_WindowMetricsView[1];
#endif

/* ADDRESS: GOLDTL 0x0058b030 */
/* ADDRESS: GOLD 0x005829f0 */
/* ADDRESS: GOLDDETL 0x00570cf0 */
/* ADDRESS: GOLDDE 0x00582730 */
void d2_InitGraveyardSelectionList(char* a, DialogState* d)
{
	char* s;
	int i;

	s = *(char**) (a + 0x65);
	d2_SetForm(d->handle, 6);
	io_AppendText(str_dollar_C);
	for (i = 0; i < 4; i++) {
		d->ids[i] = d2_AddElementToWindow(6 + i * 0x6c, 0, d2_GraveSlotIconIds[i], d->font);
		((D2_CONTROL_TL*) d2_Controls)[d->ids[i]].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[d->ids[i]].flags_1d0 = 3;
		((D2_CONTROL_TL*) d2_Controls)[d->ids[i]].associated_object =
			(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_GraveSlotObjektIds[i]];
	}
	d2_SetElementEnabled(d->ids[1], (unsigned char) s[0x19]);
	d2_SetElementEnabled(d->ids[2], (unsigned char) s[0x1a]);
	d2_SetElementEnabled(d->ids[3], (unsigned char) s[0x1b]);
	if (d->type == 3 && s[0x1b] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[3]].value_03c = 1;
	}
	else if (d->type == 2 && s[0x1a] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[2]].value_03c = 1;
	}
	else if (d->type == 1 && s[0x19] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[1]].value_03c = 1;
	}
	else {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[0]].value_03c = 1;
		d->type = 0;
	}
	((D2_CONTROL_TL*) d2_Controls)[d->ids[d->type]].value_038 = 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00582b80 */
/* ADDRESS: GOLDDE 0x005828c0 */
void d2_PopulateBuildingSlotList(char* building, DialogState* st, int type)
{
	int saved;
	int id1;
	int id2;
	int count;
	SlotItem* item;
	DialogEntry* de;

	saved = 0;
	if (type == st->type) {
		saved = g_f8f368[st->slot].field_00;
	}
	d2_SetForm(st->handle, 2);
	io_AppendText("$C");
	d2_SetForm(st->handle, 4);
	io_AppendText("$C");
	d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &id2, &id1, &type);
	item = (SlotItem*) gv_FindSlotEntryFiltered(0, building, 0, 0, st->type);
	count = 0;
	if (item != 0) {
		de = st->entries;
		do {
			de->item = item;
			de->id = item->id;
			de->kind = gm_GetEntitySlotIndex(*(int*) (building + 0x65), item);
			if (item->flag == -1) {
				de->btn = d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveSlotIconIds[st->type], st->slot);
			}
			else {
				de->btn = d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveyardActiveSlotIcons[st->type], st->slot);
			}
			if (he_HasActiveGrabpflege(building, item->id, de->kind)) {
				d2_AddElementToWindow(0xf, count * 0x35 + 9, 0x7de, st->slot);
			}
			((D2_CONTROL_TL*) d2_Controls)[de->btn].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[de->btn].flags_1d0 = 3;
			item = (SlotItem*) gv_FindSlotEntryFiltered(0, building, item, 0, st->type);
			count++;
			de++;
		} while (item != 0);
	}
	if (st->selected >= count) {
		st->selected = 0;
	}
	((D2_CONTROL_TL*) d2_Controls)[st->selected].value_03c = 1;
	((D2_CONTROL_TL*) d2_Controls)[st->entries[st->selected].btn].value_038 = 1;
	if (count < 16) {
		int* clear_p;
		int clear_n;
		clear_p = &st->entries[count].id;
		clear_n = 16 - count;
		do {
			clear_p[-1] = 0;
			*clear_p = 0xff;
			*(unsigned char*) (clear_p + 1) = 0xff;
			clear_p[-2] = -1;
			clear_p += 4;
			clear_n--;
		} while (clear_n != 0);
	}
	g_f8f368[st->slot].field_00 = saved;
	g_f8f368[st->slot].field_1c = 0x35;
	d2_UpdateWindowScroll(st->slot);
}
#else
/* ADDRESS: GOLDTL 0x0058b1f0 */
/* ADDRESS: GOLDDETL 0x00570eb0 */
void d2_PopulateBuildingSlotList(char* building, DialogState* st, unsigned int type)
{
	int saved;
	int id1;
	int id2;
	int i;
	int count = 0;
	SlotItem* item;
	DialogEntry* de;

	saved = 0;
	if (type == st->type) {
		saved = d2_Windows[st->slot].x258;
	}
	d2_SetForm(st->handle, 2);
	io_AppendText(str_dollar_C);
	d2_SetForm(st->handle, 4);
	io_AppendText(str_dollar_C);
	d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &id2, &id1, (int*) &type);
	for (item = gv_FindSlotEntryFiltered(0, building, 0, 0, st->type), count = 0; item != 0;
		 item = gv_FindSlotEntryFiltered(0, building, item, 0, st->type), count++) {
		st->entries[count].item = item;
		st->entries[count].id = item->id;
		st->entries[count].kind = gm_GetEntitySlotIndex(*(int*) (building + 0x65), (int*) item);
		if (item->flag == -1) {
			st->entries[count].btn =
				d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveSlotIconIds[st->type], st->slot);
		}
		else {
			st->entries[count].btn =
				d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveyardActiveSlotIcons[st->type], st->slot);
		}
		if (he_HasActiveGrabpflege(building, item->id, st->entries[count].kind)) {
			d2_AddElementToWindow(0xf, count * 0x35 + 9, 0x7de, st->slot);
		}
		((D2_CONTROL_TL*) d2_Controls)[st->entries[count].btn].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[st->entries[count].btn].flags_1d0 = 3;
	}
	if (st->selected >= count) {
		st->selected = 0;
	}
	((D2_CONTROL_TL*) d2_Controls)[st->selected].value_03c = 1;
	((D2_CONTROL_TL*) d2_Controls)[st->entries[st->selected].btn].value_038 = 1;
	for (i = count; i < 16; i++) {
		de = &st->entries[i];
		de->item = 0;
		de->id = 0xff;
		de->kind = 0xff;
		de->btn = -1;
	}
	d2_Windows[st->slot].x258 = saved;
	d2_Windows[st->slot].x274 = 0x35;
	d2_UpdateWindowScroll(st->slot);
}
#endif

#if defined(REBREW_GOLD)
#define HIRE_ROW_LIMIT rowCount
#define HIRE_WIDTH(n) (d2_Windows[(n)].width)
#define HIRE_HEIGHT(n) (d2_Windows[(n)].height)
#define HIRE_SCROLL(n) (d2_Windows[(n)].scroll)
#else
#define HIRE_ROW_LIMIT count
#define HIRE_WIDTH(n) (*(int*) ((n) * 0x3cc + (char*) d2_WindowMetricsView))
#define HIRE_HEIGHT(n) (*(int*) ((n) * 0x3cc + (char*) d2_WindowMetricsView + 4))
#define HIRE_SCROLL(n) (*(unsigned int*) ((n) * 0x3cc + (char*) d2_WindowMetricsView + 0x24c))
#endif
#define HIRE_BTN_TEXT_ADDR ((int) txt_TextEntries + 0x10bc4)
#define HIRE_CONTROL_WIDTH(n) (((D2_CONTROL_TL*) d2_Controls)[(n)].width)

/* ADDRESS: GOLD 0x00582e00 */
/* ADDRESS: GOLDTL 0x0058b440 */
/* ADDRESS: GOLDDETL 0x00571100 */
/* ADDRESS: GOLDDE 0x00582b40 */
void d2_PopulateHireCandidateRows(
	unsigned int unused_graveyard,
	unsigned int* dialog_state,
	int previous_group_index,
	int picker_mode
)
{
	char scroll_down_control[4];
	char scroll_up_control[4];
	char scroll_count_label[4];
	int* selected_group;
	int rowIndex;
	unsigned int saved_scroll;
	int rowCount;
	int candidate_control_value;
	int* candidate_row_record_slot;
	unsigned int* state;
	unsigned int* candidate_row_cursor;
	unsigned int action_button_id;
	int window_control_or_row_index;
	int text_y;
	int row_x_or_label_id;
	int i;
#if !defined(REBREW_GOLD)
	int count;
#endif
	ENTITY_SLOT* linked_entity;

	state = dialog_state;
	saved_scroll = 0;
	selected_group = (int*) dialog_state[dialog_state[0x4d] * 4 + 0xe];
	HIRE_ROW_LIMIT = ((int*) gm_PowerOfTwoMasks)[*selected_group];
	text_y = 0;
	for (rowIndex = 0; rowIndex < HIRE_ROW_LIMIT; rowIndex++) {
		if (*(int*) (selected_group[4] + rowIndex * 0x44) != -1) {
			dialog_state[text_y * 3 + 0x50] = selected_group[4] + rowIndex * 0x44;
			dialog_state[text_y * 3 + 0x51] = *(unsigned int*) (selected_group[4] + rowIndex * 0x44);
			dialog_state[text_y * 3 + 0x4f] = 0xffffffff;
			text_y++;
		}
	}
	rowCount = text_y;
	for (i = text_y; i < 8; i++) {
		dialog_state[i * 3 + 0x50] = 0;
		dialog_state[i * 3 + 0x51] = 0xffffffff;
		dialog_state[i * 3 + 0x4f] = 0xffffffff;
	}
	dialog_state[0x4e] = 0xffffffff;
	if (previous_group_index == (int) dialog_state[0x4d]) {
		saved_scroll = HIRE_SCROLL(dialog_state[3]);
	}
	d2_SetForm(*dialog_state, 3);
	io_AppendText(str_dollar_C);
	d2_SetForm(*state, 5);
	io_AppendText(str_dollar_C);
	d2_SetForm(*state, 7);
	io_AppendText(str_dollar_C);
	d2_CreateWindowScrollbar(
		0,
		0,
		state[6],
		state[3],
		HIRE_HEIGHT(state[3]),
		(int*) scroll_down_control,
		(int*) scroll_up_control,
		(int*) scroll_count_label
	);
	d2_SetForm(*state, 3);
	rowIndex = 0;
	if (rowCount > 0) {
		char display_text[256];
		char candidate_role_text[256];

		candidate_control_value = picker_mode == 0;
		candidate_row_record_slot = (int*) &state[0x50];
		do {
			window_control_or_row_index = state[3];
			text_y = (HIRE_WIDTH(window_control_or_row_index) - (int) *(short*) ((int) d2_FileObjTable + 0x2399c)) / 2;
			candidate_row_record_slot[-1] = d2_AddElementToWindow(
				text_y,
				HIRE_HEIGHT(window_control_or_row_index) * rowIndex + 2,
				0x6c7,
				window_control_or_row_index
			);
			window_control_or_row_index = d2_AddElementToWindow(
				text_y + 2,
				HIRE_HEIGHT(state[3]) * rowIndex + 4,
				*(unsigned int*) (*candidate_row_record_slot + 0x3c),
				state[3]
			);
			candidate_row_record_slot[-1] = window_control_or_row_index;
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[window_control_or_row_index].value_05c) =
				candidate_control_value;
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[candidate_row_record_slot[-1]].flags_1d0) = 3;
			d2_FormatWorkerFullName((void*) *candidate_row_record_slot, display_text);
			d2_FormatCandidateRolePair((char*) *candidate_row_record_slot, candidate_role_text);
			text_y = HIRE_HEIGHT(state[3]) * rowIndex + 0x38;
			window_control_or_row_index = d2_ShowTxt(0, text_y, display_text, state[3]);
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[window_control_or_row_index].value_06c) = 1;
			HIRE_CONTROL_WIDTH(window_control_or_row_index) = HIRE_WIDTH(state[3]);
			d2_SetElementFont(window_control_or_row_index, 0x54);
			text_y += 0xd;
			window_control_or_row_index = d2_ShowTxt(0, text_y, candidate_role_text, state[3]);
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[window_control_or_row_index].value_06c) = 1;
			HIRE_CONTROL_WIDTH(window_control_or_row_index) = HIRE_WIDTH(state[3]);
			d2_SetElementFont(window_control_or_row_index, 0x54);
			text_y += 0x12;
			i = 0;
			do {
				io_FormatTextBuffer(display_text, "%s:", i + 0x16b7);
				row_x_or_label_id = d2_ShowTxt(0x28, text_y, display_text, state[3]);
				HIRE_CONTROL_WIDTH(row_x_or_label_id) = 300;
				d2_SetElementFont(row_x_or_label_id, 0x54);
				d2_DrawSegmentedBar(0xa0, text_y, *(unsigned char*) (*candidate_row_record_slot + 0x24 + i), 0x4df);
				i++;
				text_y += 0xd;
			} while (i < 5);
			rowIndex += 1;
			candidate_row_record_slot = &candidate_row_record_slot[3];
		} while (rowIndex < rowCount);
	}
	HIRE_SCROLL(state[3]) = saved_scroll;
	d2_SetForm(*state, 7);
	io_AppendText(str_dollar_C);
	if (selected_group[1] == -1) {
		char display_text[256];

		display_text[0] = 0;
		io_FormatTextBuffer(display_text, 0x4100, *(int*) (*selected_group * 4 + (char*) he_GraveSlotTextIds));
		io_AppendText("$Z%s", (int) display_text);
	}
	else {
		char display_text[256];

		linked_entity = gm_LookupEntityRecordById(selected_group[1]);
		display_text[0] = 0;
		if (linked_entity) {
			io_FormatTextBuffer(display_text, "%1N3", linked_entity->entity_index.u16);
		}
		else {
			window_control_or_row_index = 0;
			if (rowCount > 0) {
				candidate_row_cursor = &state[0x50];
				do {
					if (*(int*) *candidate_row_cursor == selected_group[1]) {
						d2_FormatWorkerFullName((void*) state[window_control_or_row_index * 3 + 0x50], display_text);
						break;
					}
					window_control_or_row_index += 1;
					candidate_row_cursor = &candidate_row_cursor[3];
				} while (window_control_or_row_index < rowCount);
			}
		}
		io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4101, (int) display_text);
		io_FormatTextBuffer(display_text, "AD %i", *(unsigned short*) ((char*) selected_group + 10) + 0x578);
		io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4102, (int) display_text);
		io_FormatTextBuffer(
			display_text,
			"%i %%",
			(int) (((float) *(unsigned char*) ((char*) selected_group + 0xc) / 255.0f) * 100.0f)
		);
		io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4103, (int) display_text);
		if (picker_mode == 1) {
			window_control_or_row_index = d2_CurrentWindowId;
			action_button_id = d2_AddWindowTextButton(
				(HIRE_WIDTH(window_control_or_row_index) - 0xb4) / 2,
				HIRE_HEIGHT(window_control_or_row_index) - 0x21,
				0xbf,
				*(int*) HIRE_BTN_TEXT_ADDR,
				window_control_or_row_index
			);
			state[0x4e] = action_button_id;
			d2_SetElementWidth(action_button_id, 0xb4);
		}
	}
	HIRE_SCROLL(state[3]) = saved_scroll;
	d2_UpdateWindowScroll(state[3]);
	return;
}

#define GRAVEYARD_PICKER_CALLBACK ((int) d2_RunGraveyardPickerDialog)

/* Stores an object and its id in the first (place 0) or second place of the
 * result. Inferred: the clients hold no separate copy, but choosing the place by
 * an inline argument gives the native code of both result blocks. */
__inline static void d2_SetPick(PickResult* result, int place, char* item)
{
	PickRef* ref = place ? &result->second : &result->first;

	ref->item = item;
	ref->id = *(int*) item;
}

/* ADDRESS: GOLDTL 0x0058bb10 */
/* ADDRESS: GOLD 0x00583500 */
/* ADDRESS: GOLDDETL 0x005717d0 */
/* ADDRESS: GOLDDE 0x00583240 */
void d2_RunGraveyardPickerDialog(
	PickResult* result,
	char* graveyard,
	int titleId,
	int mode,
	void (*callback)(char*, PickResult*)
)
{
	DialogState st;
	PickResult rec;
	PickResult rec1;
	unsigned int start;
	unsigned int deadline;
	int dlg;
	int saved;
	int cur;
	int i;
	int refresh; /* 4: grave types, 2: building slots, 1: candidates */
	int found;
	int* ip;
	start = gm_GameTicks;
	if (result != 0) {
		result->first.item = 0;
		result->second.item = 0;
	}
	dlg = d2_LoadForm(0, 0, "Locations\\Friedhof\\Graves");
	st.handle = dlg;
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	st.title_window = d2_CurrentWindowId;
	io_AppendText("$C$Z%s", titleId);
	d2_SetForm(dlg, 2);
	st.slot = d2_CurrentWindowId;
	d2_SetForm(dlg, 3);
	st.trade_window = d2_CurrentWindowId;
	d2_SetForm(dlg, 6);
	st.font = d2_CurrentWindowId;
	d2_SetForm(dlg, 4);
	st.owner = d2_CurrentWindowId;
	d2_SetForm(dlg, 5);
	st.trade_scrollbar = d2_CurrentWindowId;
	d2_SetForm(dlg, 7);
	st.detail_window = d2_CurrentWindowId;
	st.type = 0;
	st.selected = 0;
	st.row = 0;
	d2_InitGraveyardSelectionList(graveyard, &st);
	d2_PopulateBuildingSlotList(graveyard, &st, -1);
	d2_PopulateHireCandidateRows((unsigned int) graveyard, (unsigned int*) &st, -1, mode);
	d2_DialogButtonAction = -1;
	deadline = start + 0x96;
	do {
		refresh = 0;
		found = 0;
		saved = st.type;
		cur = st.selected;
		if ((unsigned int) gm_GameTicks > deadline) {
			refresh = 7;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			for (i = 0, ip = st.ids; !found && i < 4; i++, ip++) {
				if (d2_CurrentElementId == *ip && i != st.type) {
					st.type = i;
					st.selected = 0;
					cur = -1;
					found = 1;
					refresh |= 7;
				}
			}
			for (i = 0; !found && i < 16; i++) {
				if (d2_CurrentElementId == st.entries[i].btn && i != st.selected) {
					st.selected = i;
					found = 1;
					refresh |= 3;
				}
			}
			if (mode == 0) {
				for (i = 0; !found && i < 8; i++) {
					if (d2_CurrentElementId == st.rows[i].btn) {
						st.row = i;
						found = 1;
						if (result != 0) {
							d2_SetPick(result, 0, (char*) st.entries[st.selected].item);
							result->kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), result->first.item);
							d2_SetPick(result, 1, st.rows[i].item);
						}
						if (callback != 0) {
							d2_SetPick(&rec, 0, (char*) st.entries[st.selected].item);
							rec.kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), rec.first.item);
							d2_SetPick(&rec, 1, st.rows[i].item);
							d2_SetFormVisibility(st.handle, 0);
							callback(graveyard, &rec);
							d2_SetFormVisibility(st.handle, 1);
						}
						else if (result != 0) {
							d2_DialogCloseRequested = 1;
						}
					}
				}
			}
			else if (mode == 1 && d2_CurrentElementId == st.button) {
				if (result != 0) {
					d2_SetPick(result, 0, (char*) st.entries[st.selected].item);
					result->kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), result->first.item);
					result->second.item = 0;
					result->second.id = -1;
				}
				if (callback != 0) {
					d2_SetPick(&rec1, 0, (char*) st.entries[st.selected].item);
					rec1.kind = gm_GetEntitySlotIndex(*(int*) (graveyard + 0x65), rec1.first.item);
					rec1.second.item = 0;
					rec1.second.id = -1;
					d2_SetFormVisibility(st.handle, 0);
					callback(graveyard, &rec1);
					d2_SetFormVisibility(st.handle, 1);
				}
				else if (result != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
		if (refresh & 4) {
			d2_InitGraveyardSelectionList(graveyard, &st);
		}
		if (refresh & 2) {
			d2_PopulateBuildingSlotList(graveyard, &st, saved);
		}
		if (refresh & 1) {
			d2_PopulateHireCandidateRows((unsigned int) graveyard, (unsigned int*) &st, cur, mode);
		}
	} while (main_RunFrameLoop((void*) GRAVEYARD_PICKER_CALLBACK, 0x677c7) != 0);
	d2_DestroyForm(st.handle);
}
