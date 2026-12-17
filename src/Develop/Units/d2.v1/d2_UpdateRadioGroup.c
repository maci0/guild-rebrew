/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
#if !defined(REBREW_GOLD)
extern D2_RADIO_GROUP g_102cbc4[8];
extern int io_MouseWheelDown, io_MouseWheelUp, d2_CurrentElementId, d2_HoverWheelWindow, io_LeftButtonPressed,
	io_LeftButtonClicked;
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

typedef struct D2_RADIO_GROUP_GOLD {
	int flags;
	int count;
	int sel;
	int ids[32];
} D2_RADIO_GROUP_GOLD;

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
#endif

extern int d2_RadioGroupCursorInit, d2_RadioGroupLastMouseX, d2_RadioGroupLastMouseY;
#define RADIO_MOUSE_STATE ((int) &d2_RadioGroupCursorInit)
#define RADIO_LAST_CURSOR_X ((int) &d2_RadioGroupLastMouseX)
#define RADIO_LAST_CURSOR_Y ((int) &d2_RadioGroupLastMouseY)

/* ADDRESS: GOLD 0x0046c6b0 */
/* ADDRESS: GOLDTL 0x00469630 */
/* ADDRESS: GOLDDETL 0x0045cf50 */
void d2_UpdateRadioGroup(int groupIndex)
{
#if defined(REBREW_GOLD)
	D2_RADIO_GROUP_GOLD* grp;
	int count;
	int sel;
	int i;
	int id;
	RadioCtrlGold* el;
	char key;

	grp = (D2_RADIO_GROUP_GOLD*) d2_RadioGroups;
	count = grp[groupIndex].count;
	if (count <= 0) {
		return;
	}
	sel = grp[groupIndex].sel;
	if (*(int*) 0x5fe75c) {
		goto scan;
	}
	if (*(int*) 0x633f10 != (int) io_ActiveCursorX || *(int*) 0x633f14 != (int) io_ActiveCursorY) {
		*(int*) 0x5fe75c = 1;
	scan:
		if (!tp_d2_SelectedControl) {
			for (i = 0; i < count; i++) {
				if (grp[groupIndex].ids[i] == d2_CurrentElementId &&
					(!((unsigned char) grp[groupIndex].flags & 1) || *(int*) 0x146738c)) {
					sel = i;
				}
			}
			if (sel == grp[groupIndex].sel) {
				*(int*) 0x5fe75c = 0;
			}
		}
	}
	key = io_LastKeyScancode;
	if (key == (char) 0xc8 || (*(int*) 0x14673c4 && *(int*) 0x5fe730 == -1)) {
		sel--;
		*(int*) 0x5fe75c = 0;
		*(int*) 0x633f10 = io_ActiveCursorX;
		*(int*) 0x633f14 = io_ActiveCursorY;
		if (sel < 0) {
			sel = count - 1;
		}
		sel %= count;
		if (*(int*) 0x14673c4) {
			id = grp[groupIndex].ids[sel];
			el = &((RadioCtrlGold*) d2_Controls)[id];
			io_SetMouseCursorPos((el->width * 0.5f + el->x), (el->height * 0.5f + el->y));
		}
	}
	else if (key == (char) 0xd0 || (*(int*) 0x14673c0 && *(int*) 0x5fe730 == -1)) {
		sel++;
		*(int*) 0x5fe75c = 0;
		*(int*) 0x633f10 = io_ActiveCursorX;
		*(int*) 0x633f14 = io_ActiveCursorY;
		if (sel < 0) {
			sel = count - 1;
		}
		sel %= count;
		if (*(int*) 0x14673c0) {
			id = grp[groupIndex].ids[sel];
			el = &((RadioCtrlGold*) d2_Controls)[id];
			io_SetMouseCursorPos((el->width * 0.5f + el->x), (el->height * 0.5f + el->y));
		}
	}
	if (sel != -1) {
		if (sel < 0) {
			sel = grp[groupIndex].count - 1;
		}
		sel %= grp[groupIndex].count;
		if (sel != grp[groupIndex].sel || !*(int*) 0x5fe75c) {
			d2_SelectRadioGroup(groupIndex, sel);
		}
		if (io_LastKeyScancode == 0x1c) {
			*(int*) 0x1467398 = 1;
			io_LastKeyScancode = 0;
			id = grp[groupIndex].ids[sel];
			d2_CurrentElementId = id;
			el = &((RadioCtrlGold*) d2_Controls)[id];
			if (el->kind != 9) {
				d2_DialogButtonAction = el->value_008;
			}
			else {
				d2_DialogButtonAction = ((unsigned int) ((signed char) el->flags_1c0 & 0x10)) >> 4;
			}
		}
	}
	else {
		if (grp[groupIndex].sel != -1) {
			d2_SelectRadioGroup(groupIndex, -1);
		}
	}
#else
	int sel;
	int count;
	int i;
	int alt;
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
			alt = (char*) &((D2_CONTROL_TL*) d2_Controls)[id];
			io_SetMouseCursorPos(
				(((D2_CONTROL_TL*) alt)->width * 0.5 + ((D2_CONTROL_TL*) alt)->x),
				(((D2_CONTROL_TL*) alt)->height * 0.5 + ((D2_CONTROL_TL*) alt)->y)
			);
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
			alt = (char*) &((D2_CONTROL_TL*) d2_Controls)[id];
			io_SetMouseCursorPos(
				(((D2_CONTROL_TL*) alt)->width * 0.5 + ((D2_CONTROL_TL*) alt)->x),
				(((D2_CONTROL_TL*) alt)->height * 0.5 + ((D2_CONTROL_TL*) alt)->y)
			);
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
		alt = (char*) &((D2_CONTROL_TL*) d2_Controls)[id];
		if (((D2_CONTROL_TL*) alt)->kind == d2_CONTROL_TEXT_BUTTON) {
			d2_DialogButtonAction = (*(unsigned char*) &((D2_CONTROL_TL*) alt)->flags_1d0 & 0x10) ? 1 : 2;
		}
		else {
			d2_DialogButtonAction = ((D2_CONTROL_TL*) alt)->value_008;
		}
		return;
	}
	if (g_102cbc4[groupIndex].sel != -1) {
		d2_SelectRadioGroup(groupIndex, -1);
	}
#endif
}
