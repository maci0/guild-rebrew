#if defined(REBREW_GOLD)
typedef struct {
	int id;
	char pad_004[8];
	int window_flags;
	char pad_010[0x250 - 0x10];
	int scroll;
	char pad_254[0x260 - 0x254];
	unsigned char scroll_limit;
	char pad_261[3];
	int step;
	char pad_268[0x27c - 0x268];
	short font;
	char pad_27e[2];
	int active;
	char pad_284[0x3a8 - 0x284];
	int down_btn;
	int up_btn;
	char pad_3b0[0x3c4 - 0x3b0];
} Win;

typedef struct {
	char pad_000[0x1e0];
	int value_1e0;
	char pad_1e4[0x2ec - 0x1e4];
} Control;

extern int d2_HoveredControlId;
extern int d2_HoverPreviousControlId;
extern short g_f8a674;
extern short g_f8a676;
extern int d2_GoldHoverAnchorX;
extern int d2_GoldHoverAnchorY;
extern int io_LeftButtonHeld;
extern int g_14673a8;
extern int d2_HoverLatchedFlag;
extern int d2_HoverStartTime;
extern int g_6333d0;
extern int d2_HoverPendingFlag;
extern short d2_HoverPreviousX;
extern short d2_HoverPreviousY;
extern int d2_CurrentFont;
extern int d2_HoveredWindow;
extern int tp_d2_GoldSelectedControl;
extern int d2_CurrentElementId;
extern int d2_HoverWheelWindow;
extern int io_MouseWheelDown;
extern int io_MouseWheelUp;
extern Control* d2_GoldControlTable;
extern Win d2_Windows[];

void io_ClearInputButtonFlags(unsigned char flags);
int d2_SelectFont(int index);
void d2_ScrollWindow(int delta, int step, int k);
extern int io_MiddleButtonHeld;
extern int d2_HoveredControlId;
extern int d2_HoverPreviousControlId;
extern int io_LeftButtonHeld;

/* ADDRESS: GOLD 0x00476ff0 */
/* ADDRESS: GOLDDE 0x00477000 */
void d2_UpdateMouseHoverAndScroll(void)
{
	register int ay;
	int sel;
	Win* w;
	int d;
	int i;

	sel = -1;
	if (d2_HoveredControlId != d2_HoverPreviousControlId || g_f8a674 < d2_GoldHoverAnchorX - 5 ||
		g_f8a676 < (ay = d2_GoldHoverAnchorY) - 5 || g_f8a674 > d2_GoldHoverAnchorX + 5 || g_f8a676 > ay + 5 ||
		io_LeftButtonHeld != 0) {
		d2_HoverLatchedFlag = -1;
		d2_HoverStartTime = g_6333d0;
		d2_HoverPendingFlag = 0;
		d2_GoldHoverAnchorX = g_f8a674;
		d2_GoldHoverAnchorY = g_f8a676;
	}
	if (d2_HoverLatchedFlag == -1) {
		if (d2_HoveredControlId == -1 || g_14673a8 == 0) {
			goto done;
		}
		d2_HoverLatchedFlag = d2_HoveredControlId;
		d2_GoldHoverAnchorX = g_f8a674;
		d2_GoldHoverAnchorY = g_f8a676;
		d2_HoverPendingFlag = 1;
	}
	else if (d2_HoverPendingFlag == 0) {
		goto done;
	}
	if (g_14673a8 == 0) {
		d2_HoverLatchedFlag = -1;
		d2_HoverStartTime = g_6333d0;
		d2_GoldHoverAnchorX = g_f8a674;
		d2_GoldHoverAnchorY = g_f8a676;
		d2_HoverPendingFlag = 0;
		io_ClearInputButtonFlags(0x10);
	}
done:
	d2_HoverPreviousControlId = d2_HoveredControlId;
	d2_HoverPreviousX = g_f8a674;
	d2_HoverPreviousY = g_f8a676;
	if (d2_CurrentFont != -1) {
		sel = d2_CurrentFont;
	}
	for (i = 0; i < 0x60; i++) {
		if ((d2_Windows[i].window_flags & 0x200) != 0 && d2_Windows[i].active == 1 && d2_Windows[i].font != 0) {
			d2_SelectFont(d2_Windows[i].font);
		}
	}
	if (d2_HoveredWindow != -1 && (w = &d2_Windows[d2_HoveredWindow]) != 0 && io_LeftButtonHeld != 0 &&
		w->up_btn != -1 && w->down_btn != -1 && tp_d2_GoldSelectedControl == 0) {
		if (d2_CurrentElementId == w->up_btn) {
			w = &d2_Windows[d2_GoldControlTable[w->up_btn].value_1e0];
			if (w->scroll == w->scroll_limit || w->scroll == 0) {
				d = w->step;
				d2_ScrollWindow(0, d, w->id);
			}
		}
		else if (d2_CurrentElementId == w->down_btn) {
			w = &d2_Windows[d2_GoldControlTable[w->down_btn].value_1e0];
			if (w->scroll == w->scroll_limit || w->scroll == 0) {
				d = -w->step;
				d2_ScrollWindow(0, d, w->id);
			}
		}
	}
	if (d2_HoverWheelWindow != -1 && (w = &d2_Windows[d2_HoverWheelWindow]) != 0 &&
		io_MouseWheelDown - io_MouseWheelUp != 0 && (d = w->step) != 0 && tp_d2_GoldSelectedControl == 0) {
		if (io_MouseWheelDown != 0) {
			d2_ScrollWindow(0, -d, w->id);
		}
		else if (io_MouseWheelUp != 0) {
			d2_ScrollWindow(0, d, w->id);
		}
	}
	if (sel != -1) {
		d2_SelectFont(sel);
	}
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct Win {
	int id;
	char pad4[0x14 - 4];
	int style;
	char pad18[0x260 - 0x18];
	int scroll;
	char pad264[0x270 - 0x264];
	unsigned char scroll_max;
	char pad271[3];
	int step;
	char pad278[0x28c - 0x278];
	int tip;
	int tip_on;
	char pad294[0x3b8 - 0x294];
	int down_btn;
	int up_btn;
	char pad3c0[0x3cc - 0x3c0];
} Win;
/* SIZE 0x3cc */

typedef struct Slot {
	char pad0[0x1f0];
	int win;
	char pad1f4[0x2f4 - 0x1f4];
} Slot;
/* SIZE 0x2f4 */

extern int d2_HoveredControlId;
extern int d2_HoverPreviousControlId;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_HoverAnchorX;
extern int d2_HoverAnchorY;
extern volatile int tb_AnimationTicks;
extern int d2_HoverLatchedFlag;
extern int d2_HoverStartTime;
extern int d2_HoverPendingFlag;
extern int d2_HoverPreviousX;
extern int d2_HoverPreviousY;
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_HoverWheelWindow;

void io_ClearInputButtonFlags(unsigned char mask);
char* d2_SelectFont(int idx);

#define HOVER_WINDOW(i) (((Win*) d2_Windows)[i])
#define HOVER_CLEAR_BUTTON io_ClearInputButtonFlags
#define HOVER_SELECT_FONT d2_SelectFont
#define HOVER_WINDOW_STYLE(w) ((w)->style)
#define HOVER_WINDOW_TIP(w) ((w)->tip)
#define HOVER_WINDOW_ACTIVE(w) ((w)->tip_on)
#define HOVER_UP(w) ((w)->up_btn)
#define HOVER_DOWN(w) ((w)->down_btn)
#define HOVER_SCROLL(w) ((w)->scroll)
#define HOVER_SCROLL_LIMIT(w) ((w)->scroll_max)
#define HOVER_CONTROL_WINDOW(i) (*(int*) &((D2_CONTROL_TL*) d2_Controls)[i].value_1f0)
#define HOVER_BUTTON btn
#define HOVER_CURRENT d2_HoveredControlId
#define HOVER_PREVIOUS d2_HoverPreviousControlId
#define HOVER_MOUSE_X d2_MouseX
#define HOVER_MOUSE_Y d2_MouseY
#define HOVER_ANCHOR_X d2_HoverAnchorX
#define HOVER_ANCHOR_Y d2_HoverAnchorY
#define HOVER_MODE io_LeftButtonHeld
#define HOVER_LATCHED d2_HoverLatchedFlag
#define HOVER_TIME d2_HoverStartTime
#define HOVER_TICK (*(int*) &tb_AnimationTicks)
#define HOVER_PENDING d2_HoverPendingFlag
#define HOVER_PREVIOUS_X d2_HoverPreviousX
#define HOVER_PREVIOUS_Y d2_HoverPreviousY
#define HOVER_FONT d2_CurrentFont
#define HOVER_ACTIVE_WINDOW d2_HoveredWindow
#define HOVER_SELECTION tp_d2_SelectedControl
#define HOVER_ELEMENT d2_CurrentElementId
#define HOVER_WHEEL_WINDOW d2_HoverWheelWindow
#define HOVER_WHEEL_DOWN io_MouseWheelDown
#define HOVER_WHEEL_UP io_MouseWheelUp
#define HOVER_WINDOW_ID(w) ((w)->id)

/* ADDRESS: GOLDDETL 0x00466810 */
void d2_UpdateMouseHoverAndScroll(void)
{
	int sel;
	int btn;
	Win* w;
	int d;
	int i;

	btn = io_MiddleButtonHeld;
	sel = -1;
	if (HOVER_CURRENT != HOVER_PREVIOUS || HOVER_MOUSE_X < HOVER_ANCHOR_X - 5 || HOVER_MOUSE_Y < HOVER_ANCHOR_Y - 5 ||
		HOVER_MOUSE_X > HOVER_ANCHOR_X + 5 || HOVER_MOUSE_Y > HOVER_ANCHOR_Y + 5 || HOVER_MODE != 0) {
		HOVER_LATCHED = -1;
		HOVER_TIME = HOVER_TICK;
		HOVER_ANCHOR_X = HOVER_MOUSE_X;
		HOVER_ANCHOR_Y = HOVER_MOUSE_Y;
		HOVER_PENDING = 0;
	}
	if (HOVER_LATCHED == -1) {
		if (HOVER_CURRENT == -1 || HOVER_BUTTON == 0) {
			goto done;
		}
		HOVER_LATCHED = HOVER_CURRENT;
		HOVER_ANCHOR_X = HOVER_MOUSE_X;
		HOVER_ANCHOR_Y = HOVER_MOUSE_Y;
		HOVER_PENDING = 1;
	}
	else if (HOVER_PENDING == 0) {
		goto done;
	}
	if (HOVER_BUTTON == 0) {
		HOVER_LATCHED = -1;
		HOVER_TIME = HOVER_TICK;
		HOVER_ANCHOR_X = HOVER_MOUSE_X;
		HOVER_ANCHOR_Y = HOVER_MOUSE_Y;
		HOVER_PENDING = 0;
		HOVER_CLEAR_BUTTON(0x10);
	}
done:
	HOVER_PREVIOUS_X = HOVER_MOUSE_X;
	HOVER_PREVIOUS = HOVER_CURRENT;
	HOVER_PREVIOUS_Y = HOVER_MOUSE_Y;
	if (HOVER_FONT != -1) {
		sel = HOVER_FONT;
	}
	for (i = 0; i < 0x60; i++) {
		if ((HOVER_WINDOW_STYLE(&HOVER_WINDOW(i)) & 0x200) != 0 && HOVER_WINDOW_ACTIVE(&HOVER_WINDOW(i)) == 1 &&
			HOVER_WINDOW_TIP(&HOVER_WINDOW(i)) != 0) {
			HOVER_SELECT_FONT(HOVER_WINDOW_TIP(&HOVER_WINDOW(i)));
		}
	}
	if (HOVER_ACTIVE_WINDOW != -1 && (w = &HOVER_WINDOW(HOVER_ACTIVE_WINDOW)) != 0 && HOVER_MODE != 0 &&
		HOVER_UP(w) != -1 && HOVER_DOWN(w) != -1 && HOVER_SELECTION == 0) {
		if (HOVER_ELEMENT == HOVER_UP(w)) {
			w = &HOVER_WINDOW(HOVER_CONTROL_WINDOW(HOVER_UP(w)));
			if (HOVER_SCROLL(w) == HOVER_SCROLL_LIMIT(w) || HOVER_SCROLL(w) == 0) {
				d = w->step;
				d2_ScrollWindow(0, d, HOVER_WINDOW_ID(w));
			}
		}
		else if (HOVER_ELEMENT == HOVER_DOWN(w)) {
			w = &HOVER_WINDOW(HOVER_CONTROL_WINDOW(HOVER_DOWN(w)));
			if (HOVER_SCROLL(w) == HOVER_SCROLL_LIMIT(w) || HOVER_SCROLL(w) == 0) {
				d = -w->step;
				d2_ScrollWindow(0, d, HOVER_WINDOW_ID(w));
			}
		}
	}
	if (HOVER_WHEEL_WINDOW != -1 && (w = &HOVER_WINDOW(HOVER_WHEEL_WINDOW)) != 0 &&
		HOVER_WHEEL_DOWN - HOVER_WHEEL_UP != 0 && (d = w->step) != 0 && HOVER_SELECTION == 0) {
		if (HOVER_WHEEL_DOWN != 0) {
			d2_ScrollWindow(0, -d, HOVER_WINDOW_ID(w));
		}
		else if (HOVER_WHEEL_UP != 0) {
			d2_ScrollWindow(0, d, HOVER_WINDOW_ID(w));
		}
	}
	if (sel != -1) {
		HOVER_SELECT_FONT(sel);
	}
}
#endif
