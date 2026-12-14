#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

/* ADDRESS: GOLDDE 0x004664e0 */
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
void d2_ResetSelectedControl(void);
void d2_DestroyGuiElement(int index);
void d2_MoveElement(short x, short y, int id);
int d2_CreateElementAt(short x, short y, int type);
void d2_HandleSliderDrag(void);
void d2_SetFieldEntryText(int index, int text_index);
void d2_SetMouseTooltip(char* text);
void io_ClearInputAxes(unsigned char mask);
int d2_CalcTextWidth(const char* text, int font);

#define ACTIVE_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define ACTIVE_CONTROL_MARK(i) (ACTIVE_CONTROL(i).value_02c)
#define ACTIVE_CONTROL_KIND 0x18
#define ACTIVE_TOOLTIP_FLAG 0x1c0
#define ACTIVE_TOOLTIP_TEXT 0xbc
#define ACTIVE_CHILD_COUNT(w) (*(short*) ((w) + 0x1c))
#define ACTIVE_CHILDREN(w) (*(int**) ((w) + 0x18))
#define ACTIVE_TOOLTIP_OFFSET (*(int*) 0x5febac)
#define ACTIVE_TOOLTIP_IMAGE (*(int*) 0x5fe758)
#define ACTIVE_RESET d2_ResetSelectedControl
#define ACTIVE_DESTROY d2_DestroyGuiElement
#define ACTIVE_MOVE d2_MoveElement
#define ACTIVE_CREATE d2_CreateElementAt
#define ACTIVE_SET_FIELD d2_SetFieldEntryText
#define ACTIVE_CLEAR_BUTTON io_ClearInputAxes
#define ACTIVE_MEASURE d2_CalcTextWidth
extern int tp_d2_SelectedControl;
extern int d2_ActiveDragState;
extern int io_LeftButtonDragLock;
extern int io_LeftButtonHeld;
extern int d2_MouseBottomBoundary;
extern int d2_MouseTopBoundary;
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
extern void d2_ClearSelectedControl(void);
extern void d2_DestroyElement(int a);
extern void d2_PositionControl(int a, int b, int c);
extern int d2_CreateElement(short a, short b, int c);
extern int d2_UpdateSelectedControlDrag(void);
extern void d2_SetFieldTextId(int a, int b);
extern void d2_SetMouseTooltip(void* p);
extern int d2_GetValueStep(char* p);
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
extern int io_LeftButtonDragLock;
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

/* ADDRESS: GOLDTL 0x004748b0 */
/* ADDRESS: GOLDDE 0x004675b0 */
int d2_UpdateSelectedControl(void)
{
	int zero;
	unsigned int* candidateControl;
	int v7;
	int v8;
	int i;
	int minusOne;
	int one;
	unsigned int* p;
	zero = 0;
	if (ACTIVE_DRAG && !ACTIVE_DRAG_LOCK) {
		if (!ACTIVE_BUTTON) {
			goto resetDrag;
		}
		p = ACTIVE_SELECTION;
		if (p == zero) {
			goto resetDrag;
		}
		if ((*(unsigned char*) ((char*) p + 0x28) & 2)) {
			goto haveSelection;
		}
	resetDrag:
		ACTIVE_DRAG = zero;
		ACTIVE_BOTTOM = ACTIVE_SAVED_BOTTOM;
		ACTIVE_TOP = ACTIVE_SAVED_TOP;
		ACTIVE_RESET();
	}
	p = ACTIVE_SELECTION;
haveSelection:
	v7 = ACTIVE_MOUSE_Y;
	if (!ACTIVE_BUTTON) {
		ACTIVE_BUTTON_LATCH = zero;
	}
	minusOne = -1;
	if (p == zero && ACTIVE_CURSOR_ID != minusOne) {
		ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
		ACTIVE_CURSOR_ID = minusOne;
		p = ACTIVE_SELECTION;
	}
	one = 1;
	if (ACTIVE_ID != minusOne) {
		v8 = (int) &ACTIVE_CONTROL(ACTIVE_ID);
		if (*(int*) (v8 + ACTIVE_CONTROL_KIND) == 0x41) {
			candidateControl = *(unsigned int**) (v8 + 0xc);
			if (ACTIVE_ID == (int) candidateControl[0x4d]) {
				if (!ACTIVE_BUTTON) {
					goto label_474b14;
				}
				if (p == candidateControl || ACTIVE_BUTTON_LATCH) {
					goto label_474afe;
				}
				if (p != zero) {
					ACTIVE_CONTROL_MARK(p[0x4d]) = zero;
				}
				ACTIVE_CONTROL_MARK(candidateControl[0x4d]) = 1;
				ACTIVE_VALUE = candidateControl[0x4b];
				v8 = *(int*) &ACTIVE_CONTROL(candidateControl[0x4d]).parent;
				ACTIVE_IDLE = 0;
				ACTIVE_RELATIVE_Y = ACTIVE_BOTTOM - v7;
				ACTIVE_VALUE = candidateControl[0x4b];
				ACTIVE_IDLE = zero;
				p = ACTIVE_SELECTION;
				v8 = *(int*) &ACTIVE_CONTROL(p[0x4d]).parent;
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
				if ((*(unsigned char*) ((char*) p + 0x28) & 0x40) && !p[6] && !p[7] && !CountDisplayCounters() &&
					!p[0x4b]) {
					p[0x4b] = minusOne;
					p = ACTIVE_SELECTION;
				}
				if (*(unsigned char*) ((char*) p + 0x28) & one) {
					v8 = ACTIVE_MEASURE((char*) p + 0x2c, p[0x4e]);
					p = ACTIVE_SELECTION;
					v8 += p[1];
					ACTIVE_TEXT_X = v8;
					ACTIVE_TEXT_Y = p[2];
					v7 = ACTIVE_TEXT_Y - ACTIVE_TOOLTIP_OFFSET;
					if (ACTIVE_CURSOR_ID == minusOne) {
						short sx;
						short sy;
						sx = (short) v8;
						sy = (short) v7;
						ACTIVE_CURSOR_ID = ACTIVE_CREATE(sx, sy, ACTIVE_TOOLTIP_IMAGE);
					}
					else {
						ACTIVE_MOVE(v8, v7, ACTIVE_CURSOR_ID);
					}
				}
				else if (ACTIVE_CURSOR_ID != minusOne) {
					ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
					ACTIVE_CURSOR_ID = minusOne;
				}
				p = ACTIVE_SELECTION;
			}
		}
	}
label_474afe:
	if (!ACTIVE_BUTTON) {
		goto label_474b14;
	}
	if (p == zero) {
		goto label_474b96;
	}
	ACTIVE_BUTTON_LATCH = one;
label_474b14:
	if (p != zero && ACTIVE_ID == (int) p[0x4d] && (*(unsigned char*) ((char*) p + 0x28) & 2) && ACTIVE_REPEAT) {
		if ((int) p[6] > (int) p[0x4b] && p[0x4b] != minusOne && p[0x4f] != minusOne) {
			v8 = (int) &p[0x4b];
			v7 = d2_GetValueStep((char*) (v8 - 0x12c));
			*(int*) v8 += v7;
			p = ACTIVE_SELECTION;
		}
		if (!p[6] && !p[7] && !CountDisplayCounters() && !p[0x4b] && (*(unsigned char*) ((char*) p + 0x28) & 0x40)) {
			p[0x4b] = minusOne;
			p = ACTIVE_SELECTION;
		}
	}
label_474b96:
	if (ACTIVE_RELEASE) {
		if (p == zero) {
			goto label_474ca4;
		}
		if (*(unsigned char*) ((char*) p + 0x28) & one) {
			ACTIVE_CLEAR_BUTTON(0x10);
			p = ACTIVE_SELECTION;
		}
		ACTIVE_CONTROL_MARK(p[0x4d]) = zero;
		ACTIVE_SELECTION = zero;
		ACTIVE_BUTTON_LATCH = zero;
		if (ACTIVE_CURSOR_ID == minusOne) {
			goto label_474ca4;
		}
		ACTIVE_DESTROY(ACTIVE_CURSOR_ID);
		ACTIVE_CURSOR_ID = minusOne;
		p = ACTIVE_SELECTION;
	}
	if (p != zero) {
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
		p = ACTIVE_SELECTION;
		if (p != zero && (*(unsigned char*) ((char*) p + 0x28) & 0x10) && ACTIVE_ID == (int) p[0x4d] && ACTIVE_REPEAT) {
			v7 = p[0x53] + 1;
			p[0x53] = v7;
			p = ACTIVE_SELECTION;
			if ((int) p[0x53] > (int) (p[0x54] + p[0x52] + 0xffffffff)) {
				p[0x53] = p[0x52];
				p = ACTIVE_SELECTION;
			}
			ACTIVE_SET_FIELD(p[0], p[0x53]);
		}
	}
label_474ca4:
	d2_HandleSliderInput();
	if (ACTIVE_ID != minusOne) {
		v7 = (int) &ACTIVE_CONTROL(ACTIVE_ID);
		if (*(unsigned char*) (v7 + ACTIVE_TOOLTIP_FLAG) & 0x40) {
			d2_SetMouseTooltip((char*) (v7 + ACTIVE_TOOLTIP_TEXT));
		}
	}
	return 0;
}
