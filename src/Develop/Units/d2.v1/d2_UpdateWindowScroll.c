#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"

typedef GOLD_GUI_WINDOW D2_SCROLL_STEP_WIN;
typedef D2_CONTROL_GOLD D2_SCROLL_STEP_ENT;

int __cdecl d2_GetControlValue(int slot);
void __cdecl d2_ApplyElementEnabled(int id, int flag);
void __cdecl d2_MoveElement(short x, short y, int id);

#define SCROLL_WINDOW(win) (&((D2_SCROLL_STEP_WIN*) 0xf8f120)[win])
#define SCROLL_ELEMENTS ((D2_SCROLL_STEP_ENT*) d2_Controls)
#define SCROLL_X(w) ((w)->scroll)
#define SCROLL_PREVIOUS_X(w) (*(int*) ((char*) (w) + 0x24c))
#define SCROLL_VX(w) (*(int*) ((char*) (w) + 0x250))
#define SCROLL_VY(w) (*(int*) ((char*) (w) + 0x254))
#define SCROLL_Y(w) (*(int*) ((char*) (w) + 0x258))
#define SCROLL_PREVIOUS_Y(w) (*(int*) ((char*) (w) + 0x25c))
/* Native Gold reads the step byte at +0x260, before the header's +0x264 field. */
#define SCROLL_STEP(w) ((unsigned char) (w)->unk_24c[0x14])
#define SCROLL_FLAGS(w) ((w)->unk_00c[0])
#define SCROLL_SLOT(w, i) ((w)->list[i])
#define SCROLL_MOVE d2_MoveElement
#define SCROLL_KIND(e) ((e)->kind)
#define SCROLL_ANIM(e) ((e)->value_078)
#else
typedef struct
{
	char pad0[0x14];
	int type;               /* 0x14 */
	char pad18[0x28 - 0x18];
	int* ids;               /* 0x28 */
	int count;              /* 0x2c */
	char pad30[0x254 - 0x30];
	int limit;              /* 0x254 */
	int x;                  /* 0x258 */
	int prevx;              /* 0x25c */
	int vx;                 /* 0x260 */
	int vy;                 /* 0x264 */
	int y;                  /* 0x268 */
	int prevy;              /* 0x26c */
	unsigned char step;     /* 0x270 */
	char pad271[0x3cc - 0x271];
} D2_SCROLL_STEP_WIN;

typedef struct
{
	char pad0[0x10];
	int x;                  /* 0x10 */
	int y;                  /* 0x14 */
	char pad18[0x20 - 0x18];
	int kind;               /* 0x20 */
	char pad24[0x88 - 0x24];
	int anim;               /* 0x88 */
	char pad8c[0x2f4 - 0x8c];
} D2_SCROLL_STEP_ENT;

#include "Develop/client_types.h"

extern Win_1015f40 d2_Windows[0x60];

void __cdecl d2_PositionControl(int x, int y, int slot);

#define SCROLL_WINDOW(win) (&((D2_SCROLL_STEP_WIN*) d2_Windows)[win])
#define SCROLL_ELEMENTS ((D2_SCROLL_STEP_ENT*) d2_Controls)
#define SCROLL_X(w) ((w)->x)
#define SCROLL_PREVIOUS_X(w) ((w)->prevx)
#define SCROLL_VX(w) ((w)->vx)
#define SCROLL_VY(w) ((w)->vy)
#define SCROLL_Y(w) ((w)->y)
#define SCROLL_PREVIOUS_Y(w) ((w)->prevy)
#define SCROLL_STEP(w) ((w)->step)
#define SCROLL_FLAGS(w) ((w)->type)
#define SCROLL_SLOT(w, i) ((w)->ids[i])
#define SCROLL_MOVE d2_PositionControl
#define SCROLL_KIND(e) ((e)->kind)
#define SCROLL_ANIM(e) ((e)->anim)
#endif

/* ADDRESS: GOLDTL 0x0046c310 */
/* ADDRESS: GOLDDE 0x0045f990 */
void __cdecl d2_UpdateWindowScroll(int win)
{
	D2_SCROLL_STEP_WIN* w;
	D2_SCROLL_STEP_ENT* ent;
	int v;
#if defined(REBREW_GOLD)
	int pos;
#endif
	int slot;
	int i;

	w = SCROLL_WINDOW(win);
	v = SCROLL_VX(w);
	if (v < 0) {
		SCROLL_X(w) -= SCROLL_STEP(w);
		v = SCROLL_VX(w) += SCROLL_STEP(w);
		if (v > 0) {
			SCROLL_VX(w) = 0;
			SCROLL_X(w) = v + SCROLL_X(w);
		}
		if (SCROLL_X(w) >= 0) {
			goto y_axis;
		}
		SCROLL_X(w) = 0;
	} else {
		if (v <= 0) {
			goto y_axis;
		}
		SCROLL_X(w) += SCROLL_STEP(w);
		v = SCROLL_VX(w) -= SCROLL_STEP(w);
		if (v < 0) {
			SCROLL_VX(w) = 0;
			SCROLL_X(w) = v + SCROLL_X(w);
		}
		if (SCROLL_X(w) <= w->limit) {
			goto y_axis;
		}
		SCROLL_X(w) = w->limit;
	}
	SCROLL_VX(w) = 0;
y_axis:
	v = SCROLL_VY(w);
	if (v < 0) {
		SCROLL_Y(w) -= SCROLL_STEP(w);
		v = SCROLL_VY(w) += SCROLL_STEP(w);
		if (v > 0) {
			SCROLL_VY(w) = 0;
			SCROLL_Y(w) = v + SCROLL_Y(w);
		}
	} else if (v > 0) {
		SCROLL_Y(w) = SCROLL_Y(w) + SCROLL_STEP(w);
		SCROLL_VY(w) = v - SCROLL_STEP(w);
	}
#if defined(REBREW_GOLD)
	slot = w->control[0];
	if (slot != -1) {
		pos = d2_GetControlValue(slot);
		if (*((unsigned char*) &SCROLL_ELEMENTS[slot] + 0x88) & 1) {
			SCROLL_X(w) = ((double) (w->limit - w->height) * (100 - pos) * flt_0_01);
		}
		if (w->limit < w->height) {
			d2_ApplyElementEnabled(slot, 0);
		} else if (SCROLL_ELEMENTS[w->id].value_038 == 0) {
			d2_ApplyElementEnabled(slot, 1);
		}
		if (SCROLL_X(w) < 0) {
			SCROLL_X(w) = 0;
		}
	}
#endif
	if (SCROLL_X(w) != SCROLL_PREVIOUS_X(w) || SCROLL_Y(w) != SCROLL_PREVIOUS_Y(w)) {
		i = (SCROLL_FLAGS(w) >> 3) & 1;
		if ((char) SCROLL_FLAGS(w) & 0x20) {
			i += 2;
		}
		while (i < w->count) {
			slot = SCROLL_SLOT(w, i);
			ent = &SCROLL_ELEMENTS[slot];
			SCROLL_MOVE((ent->x - SCROLL_Y(w)) + SCROLL_PREVIOUS_Y(w),
				(ent->y - SCROLL_X(w)) + SCROLL_PREVIOUS_X(w), slot);
			if (SCROLL_KIND(ent) == 0x11) {
				SCROLL_ANIM(ent) = 2;
			}
			i++;
		}
	}
	SCROLL_PREVIOUS_X(w) = SCROLL_X(w);
	SCROLL_PREVIOUS_Y(w) = SCROLL_Y(w);
}
