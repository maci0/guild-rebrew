#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

/* ADDRESS: GOLDDETL 0x004664e0 */
/* ADDRESS: GOLDDE 0x00476c90 */
int CountDisplayCounters(void)
{
	int i;
	int n;
	n = 0;
	for (i = 0; i < 6; i++) {
		if (d2_DisplayCounters[i].key != -1) {
			n++;
		}
	}
	return n;
}

#if defined(REBREW_GOLD)
void d2_PositionControl(short x, short y, int id);
int d2_CreateElement(short x, short y, int type);
void d2_SetMouseTooltip(char* text);
void io_ClearInputButtonFlags(unsigned char mask);
int d2_MeasureTextWidth(const char* text, int font);

extern int d2_TextCursorOffsetY;
extern int d2_HeadlineGoldBigResourceId;
#define ACTIVE_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define ACTIVE_CONTROL_MARK(i) (ACTIVE_CONTROL(i).value_02c)
#define ACTIVE_CONTROL_KIND 0x18
#define ACTIVE_TOOLTIP_FLAG 0x1c0
#define ACTIVE_TOOLTIP_TEXT 0xbc
#define ACTIVE_CHILD_COUNT(w) (*(short*) ((w) + 0x1c))
#define ACTIVE_CHILDREN(w) (*(int**) ((w) + 0x18))
#define ACTIVE_TOOLTIP_OFFSET d2_TextCursorOffsetY
#define ACTIVE_TOOLTIP_IMAGE d2_HeadlineGoldBigResourceId
#define ACTIVE_RESET d2_ResetSelectedControl
#define ACTIVE_DESTROY d2_DestroyElement
#define ACTIVE_MOVE d2_PositionControl
#define ACTIVE_CREATE d2_CreateElement
#define ACTIVE_SET_FIELD d2_SetFieldEntryText
#define ACTIVE_CLEAR_BUTTON io_ClearInputButtonFlags
#define ACTIVE_MEASURE d2_MeasureTextWidth
extern int tp_d2_SelectedControl;
extern int d2_ActiveDragState;
extern int io_LeftButtonDragLock;
extern int io_LeftButtonHeld;
extern int d2_SavedMouseBottomBound;
extern int d2_SavedMouseTopBound;
extern short io_ActiveCursorY;
extern int d2_ActiveButtonLatch;
extern int d2_TextCaretElementId;
extern int d2_ActiveControlMaxLen;
extern int d2_ActiveControlIdleState;
extern int d2_ActiveSliderOffsetY;
extern int d2_ComboCycleIndex;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;
extern int io_LeftButtonPressed;
extern int io_RightButtonReleased;
#define ACTIVE_SELECTION (*(unsigned int**) &tp_d2_SelectedControl)
#define ACTIVE_ID (d2_CurrentElementId)
#define ACTIVE_DRAG (d2_ActiveDragState)
#define ACTIVE_DRAG_LOCK (io_LeftButtonDragLock)
#define ACTIVE_BUTTON (io_LeftButtonHeld)
#define ACTIVE_BOTTOM (d2_MouseBottomBoundary)
#define ACTIVE_TOP (d2_MouseTopBoundary)
#define ACTIVE_SAVED_BOTTOM (d2_SavedMouseBottomBound)
#define ACTIVE_SAVED_TOP (d2_SavedMouseTopBound)
#define ACTIVE_MOUSE_Y ((short) *(short*) &io_ActiveCursorY)
#define ACTIVE_BUTTON_LATCH (d2_ActiveButtonLatch)
#define ACTIVE_CURSOR_ID (d2_TextCaretElementId)
#define ACTIVE_VALUE (d2_ActiveControlMaxLen)
#define ACTIVE_IDLE (d2_ActiveControlIdleState)
#define ACTIVE_RELATIVE_Y (d2_ActiveSliderOffsetY)
#define ACTIVE_CHILD_INDEX (d2_ComboCycleIndex)
#define ACTIVE_TEXT_X (d2_EditCursorPosX)
#define ACTIVE_TEXT_Y (d2_EditCursorPosY)
#define ACTIVE_REPEAT (io_LeftButtonPressed)
#define ACTIVE_RELEASE (io_RightButtonReleased)
#else
extern void d2_DestroyElement(int a);
extern void d2_PositionControl(int x, int y, int slot);
extern int d2_CreateElement(int x, int y, int resourceId);
extern void d2_SetFieldTextId(int a, int b);
extern void d2_SetMouseTooltip(void* p);
extern void io_ClearInputButtonFlags(int a);
extern int d2_MeasureTextWidth(void* p, int a);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_ComboCycleIndex;
extern int d2_ActiveSliderOffsetY;
extern int d2_SavedMouseBottomBound;
extern int d2_SavedMouseTopBound;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;
extern int d2_ActiveControlMaxLen;
extern int d2_ActiveControlIdleState;
extern int d2_ExtraSymbolsResourceId;
extern int d2_TextCaretElementId;
extern int d2_ActiveButtonLatch;
extern int d2_ActiveDragState;
#define ACTIVE_CONTROL(i) (((D2_CONTROL_TL*) *(int*) &d2_Controls)[i])
#define ACTIVE_CONTROL_MARK(i) (ACTIVE_CONTROL(i).value_03c)
#define ACTIVE_CONTROL_KIND 0x20
#define ACTIVE_TOOLTIP_FLAG 0x1d0
#define ACTIVE_TOOLTIP_TEXT 0xcc
#define ACTIVE_CHILD_COUNT(w) (*(int*) ((w) + 0x2c))
#define ACTIVE_CHILDREN(w) (*(int**) ((w) + 0x28))
#define ACTIVE_TOOLTIP_OFFSET 7
#define ACTIVE_TOOLTIP_IMAGE (d2_ExtraSymbolsResourceId + 8)
#define ACTIVE_RESET d2_ClearSelectedControl
#define ACTIVE_DESTROY d2_DestroyElement
#define ACTIVE_MOVE d2_PositionControl
#define ACTIVE_CREATE d2_CreateElement
#define ACTIVE_SET_FIELD d2_SetFieldTextId
#define ACTIVE_CLEAR_BUTTON io_ClearInputButtonFlags
#define ACTIVE_MEASURE d2_MeasureTextWidth
#define ACTIVE_SELECTION (*(unsigned int**) &tp_d2_SelectedControl)
#define ACTIVE_ID (d2_CurrentElementId)
#define ACTIVE_DRAG (d2_ActiveDragState)
#define ACTIVE_DRAG_LOCK (io_LeftButtonDragLock)
#define ACTIVE_BUTTON (io_LeftButtonHeld)
#define ACTIVE_BOTTOM (d2_MouseBottomBoundary)
#define ACTIVE_TOP (d2_MouseTopBoundary)
#define ACTIVE_SAVED_BOTTOM (d2_SavedMouseBottomBound)
#define ACTIVE_SAVED_TOP (d2_SavedMouseTopBound)
#define ACTIVE_MOUSE_Y ((short) *(short*) &io_ActiveCursorY)
#define ACTIVE_BUTTON_LATCH (d2_ActiveButtonLatch)
#define ACTIVE_CURSOR_ID (d2_TextCaretElementId)
#define ACTIVE_VALUE (d2_ActiveControlMaxLen)
#define ACTIVE_IDLE (d2_ActiveControlIdleState)
#define ACTIVE_RELATIVE_Y (d2_ActiveSliderOffsetY)
#define ACTIVE_CHILD_INDEX (d2_ComboCycleIndex)
#define ACTIVE_TEXT_X (d2_EditCursorPosX)
#define ACTIVE_TEXT_Y (d2_EditCursorPosY)
#define ACTIVE_REPEAT (io_LeftButtonPressed)
#define ACTIVE_RELEASE (io_RightButtonReleased)
#endif

/* ADDRESS: GOLD 0x00477ec0 */
/* ADDRESS: GOLDTL 0x004748b0 */
/* ADDRESS: GOLDDETL 0x004675b0 */
/* ADDRESS: GOLDDE 0x00477ed0 */
int d2_UpdateSelectedControl(void)
{
	int v7;
	int i;
	int one;
	int minusOne;
	int zero;
	int v8;
	unsigned int* candidateControl;
	zero = 0;
	if (ACTIVE_DRAG && !ACTIVE_DRAG_LOCK) {
		if (!ACTIVE_BUTTON) {
			goto resetDrag;
		}
		if (ACTIVE_SELECTION == zero) {
			goto resetDrag;
		}
		if ((*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 2)) {
			goto haveSelection;
		}
	resetDrag:
		ACTIVE_DRAG = zero;
		ACTIVE_BOTTOM = ACTIVE_SAVED_BOTTOM;
		ACTIVE_TOP = ACTIVE_SAVED_TOP;
		ACTIVE_RESET();
	}
haveSelection:
	v7 = ACTIVE_MOUSE_Y;
	if (!ACTIVE_BUTTON) {
		ACTIVE_BUTTON_LATCH = zero;
	}
	minusOne = -1;
	if (ACTIVE_SELECTION == zero && ACTIVE_CURSOR_ID != minusOne) {
		ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
		ACTIVE_CURSOR_ID = minusOne;
	}
	one = 1;
	if (ACTIVE_ID != minusOne) {
		v8 = (int) &ACTIVE_CONTROL(ACTIVE_ID);
		if (*(int*) (v8 + ACTIVE_CONTROL_KIND) == 0x41) {
			candidateControl = *(unsigned int**) (v8 + 0xc);
			if (ACTIVE_ID == (int) candidateControl[0x4d]) {
				if (!ACTIVE_BUTTON) {
					goto update_repeating_selection;
				}
				if (ACTIVE_SELECTION == candidateControl || ACTIVE_BUTTON_LATCH) {
					goto check_button_latch;
				}
				if (ACTIVE_SELECTION != zero) {
					ACTIVE_CONTROL_MARK(ACTIVE_SELECTION[0x4d]) = zero;
				}
				ACTIVE_SELECTION = candidateControl;
				ACTIVE_CONTROL_MARK(candidateControl[0x4d]) = one;
				ACTIVE_RELATIVE_Y = ACTIVE_BOTTOM - v7;
				ACTIVE_VALUE = candidateControl[0x4b];
				ACTIVE_IDLE = zero;
				v8 = *(int*) &ACTIVE_CONTROL(ACTIVE_SELECTION[0x4d]).parent;
				i = zero;
				if (v8 != zero) {
					while (1) {
						if (i >= ACTIVE_CHILD_COUNT(v8)) {
							break;
						}
						if ((int) (one = ACTIVE_CHILDREN(v8)[i]) == (int) candidateControl[0x4d]) {
							ACTIVE_CHILD_INDEX = i;
						}
						i++;
						one = 1;
					}
				}
				if ((*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 0x40) && !ACTIVE_SELECTION[6] &&
					!ACTIVE_SELECTION[7] && !CountDisplayCounters() && !ACTIVE_SELECTION[0x4b]) {
					ACTIVE_SELECTION[0x4b] = minusOne;
				}
				if (*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & one) {
					v8 = ACTIVE_MEASURE((char*) ACTIVE_SELECTION + 0x2c, ACTIVE_SELECTION[0x4e]);
					v8 += ACTIVE_SELECTION[1];
					ACTIVE_TEXT_X = v8;
					ACTIVE_TEXT_Y = ACTIVE_SELECTION[2];
					if (ACTIVE_CURSOR_ID == minusOne) {
#if defined(REBREW_GOLD)
						ACTIVE_CURSOR_ID = ((
							int (*)(int, int, int)
						) ACTIVE_CREATE)(v8, ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET, ACTIVE_TOOLTIP_IMAGE);
#else
						v7 = ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET;
						ACTIVE_CURSOR_ID = ACTIVE_CREATE((short) v8, (short) v7, ACTIVE_TOOLTIP_IMAGE);
#endif
					}
					else {
#if defined(REBREW_GOLD)
						((void (*)(int, int, int))
							 ACTIVE_MOVE)(v8, ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET, ACTIVE_CURSOR_ID);
#else
						v7 = ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET;
						ACTIVE_MOVE(v8, v7, ACTIVE_CURSOR_ID);
#endif
					}
				}
				else if (ACTIVE_CURSOR_ID != minusOne) {
					ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
					ACTIVE_CURSOR_ID = minusOne;
				}
			}
		}
	}
check_button_latch:
	if (!ACTIVE_BUTTON) {
		goto update_repeating_selection;
	}
	if (ACTIVE_SELECTION == zero) {
		goto handle_selection_release;
	}
	ACTIVE_BUTTON_LATCH = one;
update_repeating_selection:
	if (ACTIVE_SELECTION != zero && ACTIVE_ID == (int) ACTIVE_SELECTION[0x4d] &&
		(*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 2) && ACTIVE_REPEAT) {
		if ((int) ACTIVE_SELECTION[6] > (int) ACTIVE_SELECTION[0x4b] && ACTIVE_SELECTION[0x4b] != minusOne &&
			ACTIVE_SELECTION[0x4f] != minusOne) {
			ACTIVE_SELECTION[0x4b] += d2_GetValueStep((char*) ACTIVE_SELECTION);
		}
		if (!ACTIVE_SELECTION[6] && !ACTIVE_SELECTION[7] && !CountDisplayCounters() && !ACTIVE_SELECTION[0x4b] &&
			(*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 0x40)) {
			ACTIVE_SELECTION[0x4b] = minusOne;
		}
	}
handle_selection_release:
	if (ACTIVE_RELEASE) {
		if (ACTIVE_SELECTION == zero) {
			goto handle_slider_and_tooltip;
		}
		if (*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & one) {
			ACTIVE_CLEAR_BUTTON(0x10);
		}
		ACTIVE_CONTROL_MARK(ACTIVE_SELECTION[0x4d]) = zero;
		ACTIVE_SELECTION = zero;
		ACTIVE_BUTTON_LATCH = zero;
		if (ACTIVE_CURSOR_ID == minusOne) {
			goto handle_slider_and_tooltip;
		}
		ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
		ACTIVE_CURSOR_ID = minusOne;
	}
	if (ACTIVE_SELECTION != zero) {
		if (!ACTIVE_BUTTON) {
			ACTIVE_IDLE = one;
			ACTIVE_REPEAT = zero;
		}
		d2_HandleTextInput();
#if defined(REBREW_GOLD)
		d2_HandleSliderDrag();
#else
		if (d2_UpdateSelectedControlDrag()) {
			return one;
		}
#endif
		if (ACTIVE_SELECTION != zero && (*(unsigned char*) ((char*) ACTIVE_SELECTION + 0x28) & 0x10) &&
			ACTIVE_ID == (int) ACTIVE_SELECTION[0x4d] && ACTIVE_REPEAT) {
			v7 = ACTIVE_SELECTION[0x53] + 1;
			ACTIVE_SELECTION[0x53] = v7;
			if ((int) ACTIVE_SELECTION[0x53] > (int) (ACTIVE_SELECTION[0x54] + ACTIVE_SELECTION[0x52] - 1)) {
				ACTIVE_SELECTION[0x53] = ACTIVE_SELECTION[0x52];
			}
			ACTIVE_SET_FIELD(ACTIVE_SELECTION[0], ACTIVE_SELECTION[0x53]);
		}
	}
handle_slider_and_tooltip:
	d2_HandleSliderInput();
	if (ACTIVE_ID != minusOne) {
		v7 = (int) &ACTIVE_CONTROL(ACTIVE_ID);
		if (*(unsigned char*) (v7 + ACTIVE_TOOLTIP_FLAG) & 0x40) {
			d2_SetMouseTooltip((char*) (v7 + ACTIVE_TOOLTIP_TEXT));
		}
	}
	return 0;
}
