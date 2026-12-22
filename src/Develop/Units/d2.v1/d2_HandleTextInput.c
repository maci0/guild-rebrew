#if defined(REBREW_GOLD)
#include <stdlib.h>
#include <string.h>

typedef struct Combo {
	char pad0[4];
	int caret_base_x_offset; /* +0x04 */
	int caret_y;             /* +0x08 */
	char pad0c[0x18 - 0x0c];
	int max_len;             /* +0x18 */
	int min_len;             /* +0x1c */
	int pos;                 /* +0x20 */
	int non_text_max_length; /* +0x24 */
	unsigned char flags;     /* +0x28 */
	char pad29[0x2c - 0x29];
	char text[0x100]; /* +0x2c */
	int text_len;     /* +0x12c */
	char pad130[0x134 - 0x130];
	int sel;     /* +0x134 */
	int text_px; /* +0x138 */
	char pad13c[0x15c - 0x13c];
	int scroll; /* +0x15c */
} Combo;

typedef struct ComboList {
	char pad0[0x18];
	int* items;  /* +0x18 */
	short count; /* +0x1c */
} ComboList;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#define COMBO_FLAG_TEXT_ENTRY 1
#define COMBO_FLAG_NUMERIC_ENTRY 2
#define EXTRA_SYMBOL_CARET_INDEX 8

#define D2_CTRL_VIEW D2_CONTROL_GOLD
#define D2_CTRL_FLAG value_02c
#define D2_CTRL_HIDDEN value_038

extern char io_LastKeyScancode;
extern char io_ShiftKeyDown[];
extern int tp_d2_SelectedControl;
extern int d2_ActiveButtonLatch;
extern int d2_TextCaretElementId;
extern int d2_ExtraSymbolsResourceId;
extern int d2_ComboCycleIndex;
extern int d2_ActiveSliderOffsetY;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;
extern int d2_ActiveControlMaxLen;
extern char g_14681f6;
extern int g_f8ab68;

void d2_DestroyElement(int slot);
int d2_MeasureTextWidth(char* text, int font);
int d2_CreateElement(short x, short y, int type);
void d2_PositionControl(short x, short y, int id);
char io_TranslateKeyCode(int shift, int ctrl, int alt, char key);
/* ADDRESS: GOLD 0x00477580 */
void d2_HandleTextInput(void)
{
	int saved;

	saved = io_CursorYGold;
	if (io_LastKeyScancode == 0) {
		return;
	}
	switch ((unsigned char) io_LastKeyScancode) {
	case 14: {
		int len;

		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len > 0) {
			((char*) (*(Combo**) &tp_d2_SelectedControl))[len + 0x2b] = 0;
		}
		io_LastKeyScancode = 0;
		goto common_tail;
	}
	case 28:
		((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
		(*(Combo**) &tp_d2_SelectedControl) = 0;
		d2_ActiveButtonLatch = 0;
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		/* fall through */
	case 1:
	case 59:
	case 60:
	case 61:
	case 62:
	case 63:
	case 64:
	case 65:
	case 66:
	case 67:
	case 68:
	case 87:
	case 88:
	common_tail:
		if ((*(Combo**) &tp_d2_SelectedControl) == 0) {
			return;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			(*(Combo**) &tp_d2_SelectedControl)->text_len = atoi((*(Combo**) &tp_d2_SelectedControl)->text);
		}
		d2_EditCursorPosX = d2_MeasureTextWidth(
								(*(Combo**) &tp_d2_SelectedControl)->text,
								(*(Combo**) &tp_d2_SelectedControl)->text_px
							) +
							(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
		if (d2_TextCaretElementId != -1) {
			d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
		}
		return;
	case 15: {
		ComboList* list;
		int i;

		list = (ComboList*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].parent);
		if (g_14681f6 == 0 && io_ShiftKeyDown[0] == 0) {
			if (d2_ComboCycleIndex >= list->count - 1) {
				d2_ComboCycleIndex = -1;
			}
			for (i = d2_ComboCycleIndex + 1; i < list->count; i++) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					(*(Combo**) &tp_d2_SelectedControl) =
						(Combo*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].data);
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					g_f8ab68 = 0;
					break;
				}
			}
		}
		else {
			if (d2_ComboCycleIndex == 0) {
				d2_ComboCycleIndex = list->count;
			}
			for (i = d2_ComboCycleIndex - 1; i >= 0; i--) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					(*(Combo**) &tp_d2_SelectedControl) =
						(Combo*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].data);
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = io_MouseBottomBound - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					g_f8ab68 = 0;
					break;
				}
			}
		}
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY) {
			d2_EditCursorPosX = d2_MeasureTextWidth(
									(*(Combo**) &tp_d2_SelectedControl)->text,
									(*(Combo**) &tp_d2_SelectedControl)->text_px
								) +
								(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
			d2_EditCursorPosY = (*(Combo**) &tp_d2_SelectedControl)->caret_y;
			if (d2_TextCaretElementId == -1) {
				d2_TextCaretElementId = d2_CreateElement(
					d2_EditCursorPosX,
					d2_EditCursorPosY - 7,
					d2_ExtraSymbolsResourceId + EXTRA_SYMBOL_CARET_INDEX
				);
			}
			else {
				d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	default: {
		int len;
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			if ((unsigned char) io_LastKeyScancode >= 2 && (unsigned char) io_LastKeyScancode <= 0xb &&
				g_14681f6 == 0 && io_ShiftKeyDown[0] == 0) {
				_itoa((*(Combo**) &tp_d2_SelectedControl)->text_len, (*(Combo**) &tp_d2_SelectedControl)->text, 10);
			}
			else {
				goto common_tail;
			}
		}
		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len < (((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY)
					   ? (*(Combo**) &tp_d2_SelectedControl)->max_len
					   : (unsigned char) (*(Combo**) &tp_d2_SelectedControl)->non_text_max_length)) {
			if ((*(Combo**) &tp_d2_SelectedControl)->scroll == 0 ||
				d2_EditCursorPosX <= (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset +
										 (*(Combo**) &tp_d2_SelectedControl)->scroll) {
				if (g_14681f6 == 0 && io_ShiftKeyDown[0] == 0) {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(0, 0, 0, io_LastKeyScancode);
				}
				else {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(1, 0, 0, io_LastKeyScancode);
				}
				(*(Combo**) &tp_d2_SelectedControl)->text[len + 1] = 0;
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	}
}
#else
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
#include <string.h>

#define COMBO_FLAG_TEXT_ENTRY 1
#define COMBO_FLAG_NUMERIC_ENTRY 2
#define EXTRA_SYMBOL_CARET_INDEX 8
typedef struct Combo {
	char pad0[4];
	int caret_base_x_offset; /* +0x04 */
	int caret_y;             /* +0x08 */
	char pad0c[0x18 - 0x0c];
	int max_len;             /* +0x18 */
	int min_len;             /* +0x1c */
	int pos;                 /* +0x20 */
	int non_text_max_length; /* +0x24 */
	unsigned char flags;     /* +0x28 */
	char pad29[0x2c - 0x29];
	char text[0x100]; /* +0x2c */
	int text_len;     /* +0x12c */
	char pad130[0x134 - 0x130];
	int sel;     /* +0x134 */
	int text_px; /* +0x138 */
	char pad13c[0x15c - 0x13c];
	int scroll; /* +0x15c */
} Combo;

#ifdef REBREW_GOLD
typedef struct ComboList {
	char pad0[0x18];
	int* items;  /* +0x18 */
	short count; /* +0x1c */
} ComboList;
#define D2_CTRL_VIEW D2_CONTROL_GOLD
#define D2_CTRL_FLAG value_02c
#define D2_CTRL_HIDDEN value_038
#else
typedef struct ComboList {
	char pad0[0x28];
	int* items; /* +0x28 */
	int count;  /* +0x2c */
} ComboList;
#define D2_CTRL_VIEW D2_CONTROL_TL
#define D2_CTRL_FLAG value_03c
#define D2_CTRL_HIDDEN value_048
#endif

extern char io_LastKeyScancode;
extern char io_RightShiftKeyDown;
extern unsigned char io_ShiftKeyDown;
extern int tp_d2_SelectedControl;
extern int d2_ActiveButtonLatch;
extern int d2_TextCaretElementId;
extern int d2_ExtraSymbolsResourceId;
extern int d2_ComboCycleIndex;
extern int d2_ActiveSliderOffsetY;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;
extern int d2_ActiveControlMaxLen;
extern int d2_ActiveControlIdleState;

int d2_MeasureTextWidth(char* s, int font);
void d2_PositionControl(int x, int y, int slot);
int d2_CreateElement(int x, int y, int a3);
char io_TranslateKeyCode(int shift, int ctrl, int alt, char key);

#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDDETL 0x00467000 */
/* ADDRESS: GOLDTL 0x00474300 */
/* ADDRESS: GOLDDE 0x00477590 */
void d2_HandleTextInput(void)
{
	int saved;

	saved = io_ActiveCursorY;
	if (io_LastKeyScancode == 0) {
		return;
	}
	switch ((unsigned char) io_LastKeyScancode) {
	case 14: {
		int len;

		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len > 0) {
			((char*) (*(Combo**) &tp_d2_SelectedControl))[len + 0x2b] = 0;
		}
		io_LastKeyScancode = 0;
		goto common_tail;
	}
	case 28:
		((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
		(*(Combo**) &tp_d2_SelectedControl) = 0;
		d2_ActiveButtonLatch = 0;
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		/* fall through */
	case 1:
	case 59:
	case 60:
	case 61:
	case 62:
	case 63:
	case 64:
	case 65:
	case 66:
	case 67:
	case 68:
	case 87:
	case 88:
	common_tail:
		if ((*(Combo**) &tp_d2_SelectedControl) == 0) {
			return;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			(*(Combo**) &tp_d2_SelectedControl)->text_len = atoi((*(Combo**) &tp_d2_SelectedControl)->text);
		}
		d2_EditCursorPosX = d2_MeasureTextWidth(
								(*(Combo**) &tp_d2_SelectedControl)->text,
								(*(Combo**) &tp_d2_SelectedControl)->text_px
							) +
							(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
		if (d2_TextCaretElementId != -1) {
			d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
		}
		return;
	case 15: {
		ComboList* list;
		int i;
		D2_CTRL_VIEW* controls;

		list = (ComboList*) *(int*) (&((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].parent);
		if (io_RightShiftKeyDown == 0 && io_ShiftKeyDown == 0) {
			if (d2_ComboCycleIndex >= list->count - 1) {
				d2_ComboCycleIndex = -1;
			}
			for (i = d2_ComboCycleIndex + 1; i < list->count; i++) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					controls = (D2_CTRL_VIEW*) d2_Controls;
					(*(Combo**) &tp_d2_SelectedControl) = (Combo*) *(int*) (&controls[list->items[i]].data);
					controls[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = d2_MouseBottomBoundary - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		else {
			if (d2_ComboCycleIndex == 0) {
				d2_ComboCycleIndex = list->count;
			}
			for (i = d2_ComboCycleIndex - 1; i >= 0; i--) {
				if (((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].kind == 0x41 &&
					((D2_CTRL_VIEW*) d2_Controls)[list->items[i]].D2_CTRL_HIDDEN == 0) {
					d2_ComboCycleIndex = i;
					((D2_CTRL_VIEW*) d2_Controls)[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 0;
					controls = (D2_CTRL_VIEW*) d2_Controls;
					(*(Combo**) &tp_d2_SelectedControl) = (Combo*) *(int*) (&controls[list->items[i]].data);
					controls[(*(Combo**) &tp_d2_SelectedControl)->sel].D2_CTRL_FLAG = 1;
					d2_ActiveSliderOffsetY = d2_MouseBottomBoundary - saved;
					d2_ActiveControlMaxLen = (*(Combo**) &tp_d2_SelectedControl)->text_len;
					d2_ActiveControlIdleState = 0;
					break;
				}
			}
		}
		if (d2_TextCaretElementId != -1) {
			d2_DestroyElement(d2_TextCaretElementId);
			d2_TextCaretElementId = -1;
		}
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY) {
			d2_EditCursorPosX = d2_MeasureTextWidth(
									(*(Combo**) &tp_d2_SelectedControl)->text,
									(*(Combo**) &tp_d2_SelectedControl)->text_px
								) +
								(*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset;
			d2_EditCursorPosY = (*(Combo**) &tp_d2_SelectedControl)->caret_y;
			if (d2_TextCaretElementId == -1) {
				d2_TextCaretElementId = d2_CreateElement(
					(short) d2_EditCursorPosX,
					(short) (d2_EditCursorPosY - 7),
					d2_ExtraSymbolsResourceId + EXTRA_SYMBOL_CARET_INDEX
				);
			}
			else {
				d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - 7, d2_TextCaretElementId);
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	default: {
		int len;
		if ((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_NUMERIC_ENTRY) {
			if ((unsigned char) io_LastKeyScancode >= 2 && (unsigned char) io_LastKeyScancode <= 0xb &&
				io_RightShiftKeyDown == 0 && io_ShiftKeyDown == 0) {
				_itoa((*(Combo**) &tp_d2_SelectedControl)->text_len, (*(Combo**) &tp_d2_SelectedControl)->text, 10);
			}
			else {
				goto common_tail;
			}
		}
		len = strlen((*(Combo**) &tp_d2_SelectedControl)->text);
		if (len < (((*(Combo**) &tp_d2_SelectedControl)->flags & COMBO_FLAG_TEXT_ENTRY)
					   ? (*(Combo**) &tp_d2_SelectedControl)->max_len
					   : (unsigned char) (*(Combo**) &tp_d2_SelectedControl)->non_text_max_length)) {
			if ((*(Combo**) &tp_d2_SelectedControl)->scroll == 0 ||
				d2_EditCursorPosX <= (*(Combo**) &tp_d2_SelectedControl)->caret_base_x_offset +
										 (*(Combo**) &tp_d2_SelectedControl)->scroll) {
				if (io_RightShiftKeyDown == 0 && io_ShiftKeyDown == 0) {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(0, 0, 0, io_LastKeyScancode);
				}
				else {
					(*(Combo**) &tp_d2_SelectedControl)->text[len] = io_TranslateKeyCode(1, 0, 0, io_LastKeyScancode);
				}
				(*(Combo**) &tp_d2_SelectedControl)->text[len + 1] = 0;
			}
		}
		io_LastKeyScancode = 0;
	}
		goto common_tail;
	}
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7725d0[68];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7725d4[4];
unsigned char _dpad_7725f4[4];
#endif
unsigned char _dpad_14ce922[3592];
#endif
