typedef struct Glyph {
#if defined(REBREW_GOLD)
	short pad0[3];
#else
	short pad0;
#endif
	unsigned short w;
	short pad4;
	unsigned short h;
} Glyph;

typedef struct Owner {
	char pad0[0x198];
	int captured;
} Owner;

#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;
int d2_DraggedSliderId = -1;

typedef D2_CONTROL_GOLD SliderControl;
int d2_GetResourceBankEntry(int bank, unsigned int index);

#define SLIDER_CONTROL(i) (((SliderControl*) d2_Controls)[i])
#define SLIDER_VALUE(s, offset, member) (*(int*) ((char*) (s) + (offset)))
#define SLIDER_OWNER(s) ((Owner*) (s)->value_040)
#define SLIDER_DIRTY(s) (*(int*) ((char*) (s) + 0x64))
#define SLIDER_UP(s) ((s)->direction_2e0)
#define SLIDER_DOWN(s) ((s)->direction_2e1)
#define SLIDER_ENTRY(font, i) ((Glyph*) d2_GetResourceBankEntry((int) (font), (i)))
#define SLIDER_SELECTED d2_CurrentElementId
#define SLIDER_CAPTURE_X d2_SliderCaptureX
#define SLIDER_CAPTURE_Y d2_SliderCaptureY
#define SLIDER_MOUSE_X io_CursorXGold
#define SLIDER_MOUSE_Y io_CursorYGold
#define SLIDER_DRAG io_LeftButtonHeld
#define SLIDER_STEP_ON io_LeftButtonPressed
#define SLIDER_STEP_LARGE io_LeftButtonDoubleClicked
#define SLIDER_DRAG_ALLOWED ((flags & 0x48) == 0)
#else
typedef struct Slot {
	char pad0[0xc];
	char* font;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x50 - 0x24];
	Owner* owner;
	char pad54[0x74 - 0x54];
	int dirty;
	char pad78[0x8c - 0x78];
	int pos;
	int min;
	int max;
	int flags;
	int page;
	int limit;
	char pada4[0x2ec - 0xa4];
	char up;
	char down;
	char pad2ee[0x2f4 - 0x2ee];
} Slot;
/* SIZE 0x2f4 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;

Glyph* d2_GetBankEntry(char* font, int c);

typedef D2_CONTROL_TL SliderControl;
#define SLIDER_CONTROL(i) (((SliderControl*) d2_Controls)[i])
#define SLIDER_VALUE(s, offset, member) ((s)->payload.fields.member)
#define SLIDER_OWNER(s) (*(Owner**) &(s)->value_050)
#define SLIDER_DIRTY(s) ((s)->value_074)
#define SLIDER_UP(s) (*(char*) &(s)->value_2ec)
#define SLIDER_DOWN(s) (*(char*) &(s)->value_2ed)
#define SLIDER_ENTRY d2_GetBankEntry
#define SLIDER_SELECTED d2_CurrentElementId
#define SLIDER_CAPTURE_X d2_SliderCaptureX
#define SLIDER_CAPTURE_Y d2_SliderCaptureY
#define SLIDER_MOUSE_X io_ActiveCursorX
#define SLIDER_MOUSE_Y io_ActiveCursorY
#define SLIDER_DRAG io_LeftButtonHeld
#define SLIDER_STEP_ON io_LeftButtonPressed
#define SLIDER_STEP_LARGE io_LeftButtonDoubleClicked
#define SLIDER_DRAG_ALLOWED ((flags & 0x48) == 0 && mx > s->x + bar->w && mx < s->width - bar->w + s->x)
#endif

/* ADDRESS: GOLD 0x00477b90 */
/* ADDRESS: GOLDDETL 0x00466d40 */
/* ADDRESS: GOLDDE 0x00477ba0 */
void d2_HandleSliderInput(void)
{
	int flags;
	Glyph* g;
	int my;
	int range;
	int page;
	int min;
	int limit;
	int pos;
	SliderControl* s;
	char* font;
	Glyph* bar;
	int mx;
	int max;
#if defined(REBREW_GOLD)
	int held;

	held = SLIDER_DRAG;
	if (held && d2_DraggedSliderId != -1) {
		SLIDER_SELECTED = d2_DraggedSliderId;
	}
	else {
		d2_DraggedSliderId = -1;
	}
#endif
	if (SLIDER_SELECTED == -1) {
		return;
	}
	s = &SLIDER_CONTROL(SLIDER_SELECTED);
	if (s->kind != 0x45 || (SLIDER_VALUE(s, 0x88, value_098) & 0x40) != 0) {
		return;
	}
	if (SLIDER_OWNER(s) != 0 && SLIDER_OWNER(s)->captured != 0) {
		mx = SLIDER_CAPTURE_X;
		my = SLIDER_CAPTURE_Y;
	}
	else {
		mx = SLIDER_MOUSE_X;
		my = SLIDER_MOUSE_Y;
	}
#if defined(REBREW_GOLD)
	if (held != 0) {
#else
	if (SLIDER_DRAG != 0) {
#endif
		font = (*(char**) &s->data);
		g = SLIDER_ENTRY(font, 0);
		SLIDER_ENTRY(font, 1);
		SLIDER_ENTRY(font, 3);
		bar = SLIDER_ENTRY(font, 6);
		s = &SLIDER_CONTROL(SLIDER_SELECTED);
		flags = SLIDER_VALUE(s, 0x88, value_098);
		max = SLIDER_VALUE(s, 0x84, value_094);
		min = SLIDER_VALUE(s, 0x80, value_090);
		page = SLIDER_VALUE(s, 0x8c, value_09c);
		limit = SLIDER_VALUE(s, 0x90, value_0a0);
		range = max - min;
#if defined(REBREW_GOLD)
		d2_DraggedSliderId = SLIDER_SELECTED;
#endif
		if (SLIDER_DRAG_ALLOWED) {
#if defined(REBREW_GOLD)
			if ((flags & 2) != 0 && mx > s->x + bar->w && mx < s->width - bar->w + s->x) {
				pos = ((mx - g->w - s->x) * ((double) range / page) + min + 0.5);
			}
			else if (
				(flags & 1) != 0 && my > SLIDER_CONTROL(SLIDER_SELECTED).y + bar->h &&
				my < SLIDER_CONTROL(SLIDER_SELECTED).y + SLIDER_CONTROL(SLIDER_SELECTED).height - bar->h
			) {
				pos =
					((SLIDER_CONTROL(SLIDER_SELECTED).y + SLIDER_CONTROL(SLIDER_SELECTED).height - g->h - my) *
						 ((double) range / page) +
					 min + 0.5);
			}
			else {
				goto keyboard;
			}
#else
			if ((flags & 2) != 0) {
				pos = ((mx - g->w - s->x) * ((float) range / page) + min + 0.5f);
			}
			else if ((flags & 1) != 0) {
				pos = ((s->height - g->h + s->y - my) * ((float) range / page) + min + 0.5f);
			}
#endif
			if (pos < min) {
				pos = min;
			}
			else if ((flags & 0x10) != 0 && pos > limit) {
				pos = limit;
			}
			else if (pos > max) {
				pos = max;
			}
			SLIDER_DIRTY(s) = 1;
			SLIDER_VALUE(&SLIDER_CONTROL(SLIDER_SELECTED), 0x7c, value_08c) = pos;
		}
	}
#if defined(REBREW_GOLD)
keyboard:;
#endif
	if (SLIDER_STEP_ON != 0 ||
		(SLIDER_STEP_LARGE != 0 && SLIDER_VALUE(&SLIDER_CONTROL(SLIDER_SELECTED), 0x84, value_094) >= 100)) {
		s = &SLIDER_CONTROL(SLIDER_SELECTED);
		pos = SLIDER_VALUE(s, 0x7c, value_08c);
		max = SLIDER_VALUE(s, 0x84, value_094);
		min = SLIDER_VALUE(s, 0x80, value_090);
#if defined(REBREW_GOLD)
		if ((flags & 2) != 0) {
			if (SLIDER_UP(s) != 0) {
				pos--;
			}
			else if (SLIDER_DOWN(s) != 0) {
				pos++;
			}
		}
		else {
			if (SLIDER_UP(s) != 0) {
				pos++;
			}
			else if (SLIDER_DOWN(s) != 0) {
				pos--;
			}
		}
#else
		if (SLIDER_UP(s) != 0) {
			pos--;
		}
		else if (SLIDER_DOWN(s) != 0) {
			pos++;
		}
#endif
		if (pos < min) {
			pos = min;
		}
		else if ((flags & 0x10) != 0 && pos > limit) {
			pos = limit;
		}
		else if (pos > max) {
			pos = max;
		}
		SLIDER_DIRTY(s) = 1;
		SLIDER_VALUE(&SLIDER_CONTROL(SLIDER_SELECTED), 0x7c, value_08c) = pos;
	}
}
