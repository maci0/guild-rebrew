/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
extern int io_MouseWheelDown, io_MouseWheelUp, d2_CurrentElementId, d2_HoverWheelWindow, io_LeftButtonPressed,
	io_LeftButtonClicked;
#if !defined(REBREW_GOLD)
extern D2_RADIO_GROUP g_102cbc4[8];
#endif
void d2_SelectRadioGroup(int, int);
int io_SetMouseCursorPos(int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#if defined(REBREW_GOLD)
extern char io_LastKeyScancode;
extern int tp_d2_SelectedControl;

/* Gold keeps the groups after a flags word at d2_RadioGroups. */
#define g_102cbc4 ((D2_RADIO_GROUP*) (d2_RadioGroups + 4))

typedef struct RadioCtrlGold {
	int id;
	int pad04;
	int value_008;
	void* data;
	short x;
	short y;
	short width;
	short height;
	int kind;
	char pad1c[0x1c0 - 0x1c];
	int flags_1c0;
	char pad1c4[0x2ec - 0x1c4];
} RadioCtrlGold;

typedef RadioCtrlGold RADIO_CONTROL;
#define RADIO_HALF 0.5f
#else
typedef D2_CONTROL_TL RADIO_CONTROL;
#define RADIO_HALF 0.5
#endif

extern int d2_RadioGroupCursorInit, d2_RadioGroupLastMouseX, d2_RadioGroupLastMouseY;
#define RADIO_MOUSE_STATE ((int) &d2_RadioGroupCursorInit)
#define RADIO_LAST_CURSOR_X ((int) &d2_RadioGroupLastMouseX)
#define RADIO_LAST_CURSOR_Y ((int) &d2_RadioGroupLastMouseY)

/* ADDRESS: GOLD 0x0046c6b0 */
/* ADDRESS: GOLDTL 0x00469630 */
/* ADDRESS: GOLDDETL 0x0045cf50 */
/* ADDRESS: GOLDDE 0x0046c6c0 */
void d2_UpdateRadioGroup(int groupIndex)
{
	int sel;
	int count;
	int i;
	RADIO_CONTROL* alt;
	int id;
	char key;

	count = g_102cbc4[groupIndex].count;
	if (count <= 0) {
		return;
	}
	sel = g_102cbc4[groupIndex].sel;
	if (*(int*) RADIO_MOUSE_STATE) {
		goto scan;
	}
	if (*(int*) RADIO_LAST_CURSOR_X != (int) io_ActiveCursorX ||
		*(int*) RADIO_LAST_CURSOR_Y != (int) io_ActiveCursorY) {
		*(int*) RADIO_MOUSE_STATE = 1;
	scan:
		if (!tp_d2_SelectedControl) {
			for (i = 0; i < count; i++) {
				if (g_102cbc4[groupIndex].ids[i] == d2_CurrentElementId &&
					(!(*(unsigned char*) (groupIndex * 0x8c + (unsigned long) &d2_RadioGroups) & 1) ||
					 io_LeftButtonClicked)) {
					sel = i;
				}
			}
			if (sel == g_102cbc4[groupIndex].sel) {
				*(int*) RADIO_MOUSE_STATE = 0;
			}
		}
	}
	key = io_LastKeyScancode;
	if (key == (char) 0xc8 || (io_MouseWheelDown && d2_HoverWheelWindow == -1)) {
		sel--;
		*(int*) RADIO_MOUSE_STATE = 0;
		*(int*) RADIO_LAST_CURSOR_X = io_ActiveCursorX;
		*(int*) RADIO_LAST_CURSOR_Y = io_ActiveCursorY;
		if (sel < 0) {
			sel = count - 1;
		}
		sel %= count;
		if (io_MouseWheelDown) {
			id = g_102cbc4[groupIndex].ids[sel];
			alt = &((RADIO_CONTROL*) d2_Controls)[id];
			io_SetMouseCursorPos((alt->width * RADIO_HALF + alt->x), (alt->height * RADIO_HALF + alt->y));
		}
	}
	else if (key == (char) 0xd0 || (io_MouseWheelUp && d2_HoverWheelWindow == -1)) {
		sel++;
		*(int*) RADIO_MOUSE_STATE = 0;
		*(int*) RADIO_LAST_CURSOR_X = io_ActiveCursorX;
		*(int*) RADIO_LAST_CURSOR_Y = io_ActiveCursorY;
		if (sel < 0) {
			sel = count - 1;
		}
		sel %= count;
		if (io_MouseWheelUp) {
			id = g_102cbc4[groupIndex].ids[sel];
			alt = &((RADIO_CONTROL*) d2_Controls)[id];
			io_SetMouseCursorPos((alt->width * RADIO_HALF + alt->x), (alt->height * RADIO_HALF + alt->y));
		}
	}
	if (sel != -1) {
		if (sel < 0) {
			sel = g_102cbc4[groupIndex].count - 1;
		}
		sel %= g_102cbc4[groupIndex].count;
		if (sel != g_102cbc4[groupIndex].sel || !*(int*) RADIO_MOUSE_STATE) {
			d2_SelectRadioGroup(groupIndex, sel);
		}
		if (io_LastKeyScancode != 0x1c) {
			return;
		}
		io_LeftButtonPressed = 1;
		io_LastKeyScancode = 0;
		id = g_102cbc4[groupIndex].ids[sel];
		d2_CurrentElementId = id;
		alt = &((RADIO_CONTROL*) d2_Controls)[id];
#if defined(REBREW_GOLD)
		if (alt->kind == 9) {
			if ((char) alt->flags_1c0 & 0x10) {
				d2_DialogButtonAction = 1;
			}
			else {
				d2_DialogButtonAction = 0;
			}
		}
#else
		if (alt->kind == d2_CONTROL_TEXT_BUTTON) {
			d2_DialogButtonAction = (*(unsigned char*) &alt->flags_1d0 & 0x10) ? 1 : 2;
		}
#endif
		else {
			d2_DialogButtonAction = alt->value_008;
		}
		return;
	}
	if (g_102cbc4[groupIndex].sel != -1) {
		d2_SelectRadioGroup(groupIndex, -1);
	}
}
