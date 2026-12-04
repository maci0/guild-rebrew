#include "d2_capacity.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
typedef D2_CONTROL_GOLD Slot;
typedef GuiWin HitParent;
#define HIT_FIELD(s, gold, tl) ((s)->gold)
#define HIT_POS(v) ((short) (v))
#define HIT_OWNER(s) ((char*) (s)->value_040)
#define HIT_AUX(s) (*(int*) ((char*) (s) + 0x54))
#define HIT_PARENT(s) ((HitParent*) (s)->parent)
#define HIT_PARENT_ID(p) ((p)->id)
#define HIT_PARENT_X(p) ((p)->x)
#define HIT_PARENT_Y(p) ((p)->y)
#define HIT_PARENT_W(p) ((p)->width)
#define HIT_PARENT_H(p) ((p)->height)
#define HIT_PARENT_RESULT(p) (*(int*) (p))
#define HIT_STACK (*(Slot***) 0x006ed964)
#define HIT_CAPACITY 0x300
#define HIT_ITEMS ((Slot*) d2_Controls)
#define HIT_WINDOW_ENABLED(id) (*(int*) (0xf8f120 + (id) * 0x3c4 + 0x264))
#define HIT_WINDOW (*(int*) 0x005fe730)
#define HIT_CONTROL (*(int*) 0x005fe714)
#define HIT_RESULT (*(int*) 0x005fe72c)
#define HIT_INPUT_RESULT(s) (((s)->flags_1c0 & 0x10) >> 4)
#else
typedef int HitParent;
typedef struct Slot {
	int id;
	int used;
	int value;
	int pad0c;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x28 - 0x24];
	int left;
	int right;
	int top;
	int bottom;
	char pad38[0x40 - 0x38];
	int* link;
	int pad44;
	int hidden48;
	int hidden4c;
	char* owner;
	char pad54[0x58 - 0x54];
	int f58;
	int f5c;
	int pad60;
	int f64;
	char pad68[0x88 - 0x68];
	int result;
	char pad8c[0x1d0 - 0x8c];
	unsigned char flags1d0;
	char pad1d1[0x2f4 - 0x1d1];
} Slot;
// SIZE 0x2f4

#include "Develop/Units/d2.v1/d2_win.h"





// SIZE 0x3cc

extern char* d2_Controls;
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern void** d2_ZOrderStack;
extern int d2_HoverWheelWindow;
extern int d2_HitWindowResult;
extern int d2_HitControlId;
#define HIT_FIELD(s, gold, tl) ((s)->tl)
#define HIT_POS(v) (v)
#define HIT_OWNER(s) ((s)->owner)
#define HIT_AUX(s) ((s)->f64)
#define HIT_PARENT(s) ((s)->link)
#define HIT_PARENT_ID(p) ((p)[0x27c / 4])
#define HIT_PARENT_X(p) ((p)[1])
#define HIT_PARENT_Y(p) ((p)[2])
#define HIT_PARENT_W(p) ((p)[3])
#define HIT_PARENT_H(p) ((p)[4])
#define HIT_PARENT_RESULT(p) (*(p))
#define HIT_STACK ((Slot**) d2_ZOrderStack)
#define HIT_CAPACITY d2_ELEMENT_CAPACITY
#define HIT_ITEMS ((Slot*) d2_Controls)
#define HIT_WINDOW_ENABLED(id) (*(int*) &((D2_WIN*) d2_Windows)[id].pad3c[0x238])
#define HIT_WINDOW d2_HoverWheelWindow
#define HIT_CONTROL d2_HitControlId
#define HIT_RESULT d2_HitWindowResult
#define HIT_INPUT_RESULT(s) (((s)->flags1d0 & 0x10) ? 1 : 2)
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl d2_HitTestRenderableForm(int x, int y);

/* ADDRESS: GOLDTL 0x0046aee0 */
/* ADDRESS: GOLDDE 0x0045e6d0 */
int __cdecl d2_HitTestGui(int x, int y)
{
	int i;
	int hidden;
	Slot* s;
	Slot* w;
	HitParent* lk;
	int left;
	int right;
	int top;
	int bottom;
	int r;

	d2_HitTestWindow(x, y);
	HIT_WINDOW = -1;
	HIT_CONTROL = -1;
	for (i = HIT_CAPACITY - 1; i >= 0; i--) {
		hidden = 0;
		s = HIT_STACK[i];
		if (s) {
			if (HIT_OWNER(s)) {
				hidden = *(int*) (HIT_OWNER(s) + 0x198);
			}
			if (HIT_POS(x) >= s->x && HIT_POS(x) <= s->x + HIT_FIELD(s, width, w) &&
				HIT_POS(y) >= s->y && HIT_POS(y) <= s->y + HIT_FIELD(s, height, h) && !hidden &&
				HIT_POS(y) >= HIT_FIELD(s, clip_top, top) && HIT_POS(y) <= HIT_FIELD(s, clip_bottom, bottom) &&
				!HIT_FIELD(s, hidden, hidden4c) && !HIT_FIELD(s, value_038, hidden48) &&
				HIT_FIELD(&HIT_ITEMS[HIT_FIELD(s, value_000, id)], kind, type) == 0x40 &&
				HIT_WINDOW_ENABLED(HIT_FIELD(s, value_078, result))) {
				HIT_WINDOW = HIT_FIELD(s, value_078, result);
				break;
			}
		}
	}
	for (i = HIT_CAPACITY - 1; i >= 0; i--) {
		hidden = 0;
		s = HIT_STACK[i];
		if (s) {
			if (HIT_OWNER(s)) {
				hidden = *(int*) (HIT_OWNER(s) + 0x198);
			}
			if (HIT_POS(x) >= s->x && HIT_POS(x) <= s->x + HIT_FIELD(s, width, w) &&
				HIT_POS(y) >= s->y && HIT_POS(y) <= s->y + HIT_FIELD(s, height, h) && !hidden) {
				lk = HIT_PARENT(s);
				if (lk) {
					w = &HIT_ITEMS[HIT_PARENT_ID(lk)];
					left = HIT_PARENT_X(lk) > HIT_FIELD(w, clip_left, left) ? HIT_PARENT_X(lk) : HIT_FIELD(w, clip_left, left);
					right = HIT_PARENT_X(lk) + HIT_PARENT_W(lk) < HIT_FIELD(w, clip_right, right) ? HIT_PARENT_X(lk) + HIT_PARENT_W(lk) : HIT_FIELD(w, clip_right, right);
					top = HIT_PARENT_Y(lk) > HIT_FIELD(w, clip_top, top) ? HIT_PARENT_Y(lk) : HIT_FIELD(w, clip_top, top);
					bottom = HIT_PARENT_Y(lk) + HIT_PARENT_H(lk) < HIT_FIELD(w, clip_bottom, bottom) ? HIT_PARENT_Y(lk) + HIT_PARENT_H(lk) : HIT_FIELD(w, clip_bottom, bottom);
				} else {
					left = HIT_FIELD(s, clip_left, left);
					right = HIT_FIELD(s, clip_right, right);
					top = HIT_FIELD(s, clip_top, top);
					bottom = HIT_FIELD(s, clip_bottom, bottom);
				}
				if (HIT_POS(y) >= top && HIT_POS(y) <= bottom && HIT_POS(x) >= left && HIT_POS(x) <= right &&
					!HIT_FIELD(s, value_038, hidden48) && (HIT_FIELD(s, value_04c, f5c) ||
				HIT_FIELD(s, value_048, f58) || HIT_FIELD(s, kind, type) == 0x41 || HIT_AUX(s))) {
					if (!HIT_FIELD(s, hidden, hidden4c)) {
						HIT_CONTROL = d2_CurrentElementId = HIT_FIELD(s, value_000, id);
						if (HIT_PARENT(s)) {
							HIT_RESULT = HIT_PARENT_RESULT(HIT_PARENT(s));
						}
						if (HIT_FIELD(s, kind, type) == 9) {
							return HIT_INPUT_RESULT(s);
						}
						return HIT_FIELD(s, resource_id, value);
					}
					if (HIT_CONTROL == -1) {
						HIT_CONTROL = HIT_FIELD(s, value_000, id);
					}
					d2_CurrentElementId = -1;
				}
			}
		}
	}
	r = d2_HitTestRenderableForm(HIT_POS(x), HIT_POS(y));
	if (r == -1) {
		d2_CurrentElementId = -1;
		r = -1;
	}
	return r;
}
