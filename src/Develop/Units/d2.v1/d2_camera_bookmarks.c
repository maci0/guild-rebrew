#include "Develop/Units/d2.v1/d2_window_scrollbar.h"

#include <string.h>
extern char* txt_TextEntries[];
#pragma intrinsic(memset)

/* ADDRESS: GOLDTL 0x00591c30 */
/* ADDRESS: GOLDDETL 0x005778e0 */
/* ADDRESS: GOLDDE 0x00589400 */
void d2_ClearBookmarkSlot(char* bookmark)
{
	*(int*) (bookmark + 4) = -1;
	*(int*) (bookmark + 8) = -1;
}

typedef struct {
	char scan_code;
	char pad[3];
	int building_id;
	int entity_id;
} CAMERA_BOOKMARK_SLOT;
/* SIZE 0xc */

#include "Develop/client_types.h"
extern Slot_779d00 main_CameraBookmarks[];

/* ADDRESS: GOLDTL 0x00591c40 */
/* ADDRESS: GOLDDETL 0x005778f0 */
/* ADDRESS: GOLDDE 0x00589410 */
void d2_ResetBookmarkSlots(void)
{
	int i;

	memset(((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks), 0, sizeof(CAMERA_BOOKMARK_SLOT[11]));
	for (i = 0; i < 11; i++) {
		((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks)[i].scan_code = (i + 0x3b);
		if (i == 10) {
			((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks)[10].scan_code = 0x57;
		}
		d2_ClearBookmarkSlot((char*) &((CAMERA_BOOKMARK_SLOT*) main_CameraBookmarks)[i]);
	}
}

#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct DialogItem {
	char pad0[0x18];
	int f18;
	char pad1c[0x58];
	int f5c;
	char pad60[0x84 - 0x60];
	int f84;
	char pad88[0x1a4 - 0x88];
	int f1a4;
} DialogItem;
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
void d2_PruneBookmarkSlots(void);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
#include "Develop/Units/d2.v1/d2_form_window.h"
void d2_CreateButtonRow(int, int, int*, int, int, int);
void d2_ResetSelectionAndInput(void);
void d2_ClearRadioGroup(int);
int d2_ClearWindowChildren(int, int);
int d2_CreateRadioGroup(int, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void d2_AddToRadioGroup(int, int);
void* gm_SearchTable67(int);
void* gm_FindRecordById(int);
int io_FormatTextBuffer(char*, int, ...);
#if !defined(REBREW_GOLD)
int d2_ShowTxt(int, int, char*, int);
#endif
void d2_SelectRadioGroup(int, int);
void d2_SaveBookmarkSlot(int);
void d2_UpdateRadioGroup(int);
void d2_SetElementEnabled(int, int);
void d2_FocusBookmarkSlot(void);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#define BOOKMARK_BUILDING_IDS ((int) ((char*) main_CameraBookmarks + 4))
#define BOOKMARK_ENTITY_IDS ((int) ((char*) main_CameraBookmarks + 8))
#if defined(REBREW_GOLD)
extern char io_LastKeyScancode;
static char bookmark_form_name[] = "special\\geb_hotkeys";
#define D2_CTRL_ARR ((D2_CONTROL_GOLD*) d2_Controls)
#define BOOKMARK_FORM_NAME ((int) bookmark_form_name)
#define BOOKMARK_BUILDING_FORMAT ((int) "%2N8~ %1G")
#define BOOKMARK_ENTITY_FORMAT ((int) "%1s")
#define BOOKMARK_SAVE_TEXT_SLOT ((int) txt_TextEntries + 0x81ac)
#define BOOKMARK_CLEAR_TEXT_SLOT ((int) txt_TextEntries + 0x81a8)
#define BOOKMARK_EMPTY_TEXT_SLOT ((int) txt_TextEntries + 0x8174)
#elif defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x577b50, paired with GOLDTL operands (D18) */
static char bookmark_form_name[] = "special\\geb_hotkeys";
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (*(int*) &d2_Controls))
#define BOOKMARK_FORM_NAME ((int) bookmark_form_name)
#define BOOKMARK_BUILDING_FORMAT ((int) "%2N8~ %1G")
#define BOOKMARK_ENTITY_FORMAT ((int) "%1s")
#define BOOKMARK_SAVE_TEXT_SLOT ((int) txt_TextEntries + 0x81ac)
#define BOOKMARK_CLEAR_TEXT_SLOT ((int) txt_TextEntries + 0x81a8)
#define BOOKMARK_EMPTY_TEXT_SLOT ((int) txt_TextEntries + 0x8174)
#else
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (*(int*) &d2_Controls))
#define BOOKMARK_FORM_NAME ((int) "special\\geb_hotkeys")
#define BOOKMARK_BUILDING_FORMAT ((int) "%2N8~ %1G")
#define BOOKMARK_ENTITY_FORMAT ((int) "%1s")
#define BOOKMARK_SAVE_TEXT_SLOT ((int) txt_TextEntries + 0x81ac)
#define BOOKMARK_CLEAR_TEXT_SLOT ((int) txt_TextEntries + 0x81a8)
#define BOOKMARK_EMPTY_TEXT_SLOT ((int) txt_TextEntries + 0x8174)
#endif
/* ADDRESS: GOLDTL 0x00591ea0 */
/* ADDRESS: GOLDDETL 0x00577b50 */
/* ADDRESS: GOLDDE 0x00589670 */
void d2_RunGebHotkeysDialog(void)
{
	int action_buttons[2];
	int text_control_id;
	int building_slot;
	int form_id;
	int previous_selection;
	int radio_group_id;
	int redraw;
	int item;
	int group_offset;
	int i;
	int radio_group_offset;
#if defined(REBREW_GOLD)
	BUILDING_RECORD* building = 0;
#else
	BUILDING_RECORD* building;
#endif
	unsigned short* entity_type;
	int lower_scroll_button_id;
	int upper_scroll_button_id;
	int scroll_text_id;
	char label_text[0x100];

#if defined(REBREW_GOLDDETL)
	previous_selection = -1;
	radio_group_id = -1;
#else
	radio_group_id = -1;
	previous_selection = -1;
#endif
	redraw = 1;
	d2_PruneBookmarkSlots();
	form_id = d2_LoadForm(0, 0, (char*) BOOKMARK_FORM_NAME);
	item = form_id;
	d2_CenterDialogWindows(form_id);
	d2_SetForm(form_id, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(form_id, 2);
	io_AppendText((char*) (0x205b));
	d2_SetForm(form_id, 0);
	D2_WINDOW_SCROLLBAR(
		0x214,
		0x168,
		*&d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, redraw),
		0x38,
		&lower_scroll_button_id,
		&upper_scroll_button_id,
		&scroll_text_id
	);
	d2_SetForm(form_id, 3);
	d2_CreateButtonRow(
		*&d2_CurrentWindowId,
		0,
		action_buttons,
		2,
		*(int*) BOOKMARK_SAVE_TEXT_SLOT,
		*(int*) BOOKMARK_CLEAR_TEXT_SLOT
	);
	d2_ResetSelectionAndInput();
	group_offset = -0x8c;
	do {
		if (redraw) {
			d2_SetForm(form_id, 1);
			if (radio_group_id != -1) {
				previous_selection = *(int*) ((char*) d2_RadioGroupItems + group_offset);
				d2_ClearRadioGroup(radio_group_id);
			}
			d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
			radio_group_id = d2_CreateRadioGroup(0);
			radio_group_offset = radio_group_id * 0x8c;
			group_offset = radio_group_offset;
			*(int*) ((char*) d2_RadioGroups + group_offset) = 1;
			i = 0;
			do {
				building = 0;
				entity_type = 0;
				item = d2_AddElementToWindow(0x10, (i * 0x38 + 9) - 5, i + 0x769, *&d2_CurrentWindowId);
				d2_AddToRadioGroup(radio_group_id, item);
				if (((int*) BOOKMARK_ENTITY_IDS)[i * 3 - 1] != -1) {
					building = gm_SearchTable67(((int*) BOOKMARK_ENTITY_IDS)[i * 3 - 1]);
				}
				if (((int*) BOOKMARK_ENTITY_IDS)[i * 3] != -1) {
					entity_type = gm_FindRecordById(((int*) BOOKMARK_ENTITY_IDS)[i * 3]);
				}
				if (building != 0) {
					d2_AddElementToWindow(0x60, (i * 0x38 + 9) - 9, building->type.u8 + 0x427, *&d2_CurrentWindowId);
					building_slot = building->slot_index.u16;
					io_FormatTextBuffer(label_text, BOOKMARK_BUILDING_FORMAT, building_slot, building);
					text_control_id = d2_ShowTxt(0x9c, i * 0x38 + 9, label_text, *&d2_CurrentWindowId);
					D2_CTRL_ARR[text_control_id].width = 0x80;
					D2_CTRL_ARR[text_control_id].font = 0x54;
				}
				else {
					text_control_id =
						d2_ShowTxt(0x60, i * 0x38 + 9, *(char**) BOOKMARK_EMPTY_TEXT_SLOT, *&d2_CurrentWindowId);
					D2_CTRL_ARR[text_control_id].font = 0x53;
				}
				if (entity_type != 0 && *entity_type != 0xfd) {
					d2_AddElementToWindow(0x128, (i * 0x38 + 9) - 9, *entity_type + 0xdf, *&d2_CurrentWindowId);
					io_FormatTextBuffer(label_text, BOOKMARK_ENTITY_FORMAT, (int) *entity_type * 2 + 0x9a8);
					text_control_id = d2_ShowTxt(0x164, (i * 0x38 + 9) + 9, label_text, *&d2_CurrentWindowId);
					D2_CTRL_ARR[text_control_id].width = 0x80;
					D2_CTRL_ARR[text_control_id].font = 0x54;
				}
			} while (++i < 11);
			d2_SelectRadioGroup(radio_group_id, previous_selection);
			redraw = 0;
		}
		if (io_RightButtonReleased != 0 || *&io_LastKeyScancode == 'X' || *&io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (*&d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == action_buttons[1]) {
				if (*(int*) ((char*) d2_RadioGroupItems + group_offset) != -1) {
					d2_ClearBookmarkSlot(
						(char*) &main_CameraBookmarks[*(int*) ((char*) d2_RadioGroupItems + group_offset)]
					);
					redraw = 1;
				}
			}
			if (d2_CurrentElementId == action_buttons[0]) {
				if (*(int*) ((char*) d2_RadioGroupItems + group_offset) != -1) {
					d2_SaveBookmarkSlot(*(int*) ((char*) d2_RadioGroupItems + group_offset));
					redraw = 1;
				}
			}
		}
		d2_UpdateRadioGroup(radio_group_id);
		item = *(int*) ((char*) d2_RadioGroupItems + group_offset);
		if (item != -1 && *(int*) (item * 0xc + BOOKMARK_BUILDING_IDS) != -1) {
			d2_SetElementEnabled(action_buttons[1], 1);
		}
		else {
			d2_SetElementEnabled(action_buttons[1], 0);
		}
		if (*(int*) ((char*) d2_RadioGroupItems + group_offset) == -1) {
			d2_SetElementEnabled(action_buttons[0], 0);
		}
		else {
			d2_SetElementEnabled(action_buttons[0], 1);
		}
		d2_FocusBookmarkSlot();
	} while (main_RunFrameLoop((int) d2_RunGebHotkeysDialog, 0x657c7));
	d2_ClearRadioGroup(radio_group_id);
	d2_DestroyForm(form_id);
}
