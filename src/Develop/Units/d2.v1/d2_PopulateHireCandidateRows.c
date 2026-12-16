#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char str_dollar_C[];
void d2_FormatWorkerFullName(void*, void*);
void d2_FormatCandidateRolePair(char*, char*);
int d2_EqualizeWindowButtonWidths(int x, int y, char* text, int window_id);
void d2_DrawSegmentedBar(int, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementWidth(int, int);
void d2_UpdateWindowScroll(int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void d2_SetElementFont(int, int);
#ifdef REBREW_GOLD
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int io_FormatTextBuffer(void*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_WindowMetricsView[1];
extern int he_GraveSlotTextIds[];
extern int gm_PowerOfTwoMasks[];
#if defined(REBREW_GOLD)
#define HIRE_BTN_TEXT_ADDR 0x144ad84
#elif defined(REBREW_GOLDDE)
#define HIRE_BTN_TEXT_ADDR 0x145ae44
#else
#define HIRE_BTN_TEXT_ADDR 0x14b5ee4
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
int d2_ShowTxt(short, short, char*, int);
int d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementWidth(int, int);
#define d2_EqualizeWindowButtonWidths d2_ShowTxt
#define d2_CreateWindowScrollbar d2_AddSpinControl
#define HIRE_WIDTH(n) (d2_Windows[(n)].width)
#define HIRE_HEIGHT(n) (d2_Windows[(n)].height)
#define HIRE_SCROLL(n) (d2_Windows[(n)].scroll)
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x4c - 0x16];
	int value_05c;
	char pad50[0x5c - 0x50];
	int value_06c;
	char pad60[0x1c0 - 0x60];
	int flags_1d0;
	char pad1c4[0x2ec - 0x1c4];
} D2_CONTROL_TL;
#define HIRE_CONTROL_WIDTH(n) (((D2_CONTROL_TL*) d2_Controls)[(n)].width)
#endif
#ifndef REBREW_GOLD
#define HIRE_CONTROL_WIDTH(n) (((D2_CONTROL_TL*) d2_Controls)[(n)].width)
#define HIRE_WIDTH(n) (*(int*) ((n) * 0x3cc + (char*) d2_WindowMetricsView))
#define HIRE_HEIGHT(n) (*(int*) ((n) * 0x3cc + (char*) d2_WindowMetricsView + 4))
#define HIRE_SCROLL(n) (*(unsigned int*) ((n) * 0x3cc + (char*) d2_WindowMetricsView + 0x24c))
#endif
/* ADDRESS: GOLDTL 0x0058b440 */
/* ADDRESS: GOLDDE 0x00571100 */
void d2_PopulateHireCandidateRows(
	unsigned int unused_graveyard,
	unsigned int* dialog_state,
	int previous_group_index,
	int picker_mode
)
{
	char display_text[256];
	char candidate_role_text[256];
	char scroll_down_control[4];
	char scroll_up_control[4];
	char scroll_count_label[4];
	int* selected_group;
	int* candidate_row_record_slot;
	unsigned int* state;
	unsigned int* candidate_row_cursor;
	unsigned int action_button_id;
	unsigned int saved_scroll;
	int candidate_control_value;
	int window_control_or_row_index;
	int text_y;
	int row_x_or_label_id;
	int rowCount;
	int rowIndex;
	int i;
	int count;
	ENTITY_SLOT* linked_entity;

	state = dialog_state;
	saved_scroll = 0;
	rowCount = 0;
	selected_group = (int*) dialog_state[dialog_state[0x4d] * 4 + 0xe];
	count = *(int*) ((char*) gm_PowerOfTwoMasks + *selected_group * 4);
	if (count > 0) {
		i = 0;
		candidate_row_cursor = &dialog_state[0x51];
		do {
			if (*(int*) (selected_group[4] + i) != -1) {
				candidate_row_cursor[-2] = selected_group[4] + i;
				candidate_row_cursor += 3;
				rowCount++;
				candidate_row_cursor[-2] = *(unsigned int*) (selected_group[4] + i);
				candidate_row_cursor[-3] = 0xffffffff;
			}
			i += 0x44;
			count--;
		} while (count != 0);
	}
	if (rowCount < 8) {
		for (i = rowCount; i < 8; i++) {
			dialog_state[i * 3 + 0x50] = 0;
			dialog_state[i * 3 + 0x51] = 0xffffffff;
			dialog_state[i * 3 + 0x4f] = 0xffffffff;
		}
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
		candidate_control_value = picker_mode == 0;
		candidate_row_record_slot = (int*) &state[0x50];
		do {
			window_control_or_row_index = state[3];
			row_x_or_label_id =
				(HIRE_WIDTH(window_control_or_row_index) - (int) *(short*) ((int) d2_FileObjTable + 0x2399c)) / 2;
			candidate_row_record_slot[-1] = d2_AddElementToWindow(
				row_x_or_label_id,
				HIRE_HEIGHT(window_control_or_row_index) * rowIndex + 2,
				0x6c7,
				window_control_or_row_index
			);
			window_control_or_row_index = d2_AddElementToWindow(
				row_x_or_label_id + 2,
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
			window_control_or_row_index = d2_EqualizeWindowButtonWidths(0, text_y, display_text, state[3]);
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[window_control_or_row_index].value_06c) = 1;
			HIRE_CONTROL_WIDTH(window_control_or_row_index) = HIRE_WIDTH(state[3]);
			d2_SetElementFont(window_control_or_row_index, 0x54);
			text_y += 0xd;
			window_control_or_row_index = d2_EqualizeWindowButtonWidths(0, text_y, candidate_role_text, state[3]);
			*(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[window_control_or_row_index].value_06c) = 1;
			HIRE_CONTROL_WIDTH(window_control_or_row_index) = HIRE_WIDTH(state[3]);
			d2_SetElementFont(window_control_or_row_index, 0x54);
			text_y += 0x12;
			i = 0;
			do {
				io_FormatTextBuffer(display_text, "%s:", i + 0x16b7);
				row_x_or_label_id = d2_EqualizeWindowButtonWidths(0x28, text_y, display_text, state[3]);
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
		display_text[0] = 0;
		io_FormatTextBuffer(display_text, 0x4100, *(int*) (*selected_group * 4 + (char*) he_GraveSlotTextIds));
		io_AppendText("$Z%s", (int) display_text);
	}
	else {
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
