#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/client_types.h"
extern char d2_InputFields[];
extern Anim_100e7a0 d2_AnimationSlots[0x30];
extern char d2_ResourceFilePath[];
/* clang-format on */
#ifndef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif

/* ADDRESS: GOLD 0x0046cd90 */
/* ADDRESS: GOLDDE 0x0046cda0 */
void d2_PositionControl(short x, short y, int id)
{
	int kind;
	GuiEnt* rec;
	GuiWin* box;
	int h;
	GOLD_GUI_WINDOW* win;
	int old_x;
	int old_y;
	int i;
	int child;

	rec = &d2_Controls[id];
	kind = rec->kind;
	rec->x = x;
	rec->y = y;
	*((char*) rec + 0x6c) = 8;
	*((char*) rec + 0x6d) = 8;
	if (kind != 0x40) {
		rec->f22 = 0;
		rec->f24 = d2_ScreenHeight;
		rec->f1e = 0;
		rec->f20 = d2_ViewportWidth;
	}
	else {
		rec->f22 = y;
		rec->f24 = rec->f16 + y;
		rec->f1e = x;
		rec->f20 = rec->w + x;
	}
	box = rec->parent;
	if (box != 0) {
		rec->f22 = box->y > rec->f22 ? box->y : rec->f22;
		h = box->height + box->y;
		rec->f24 = h < rec->f24 ? h : rec->f24;
		rec->f24 = rec->f24 < d2_ScreenHeight ? rec->f24 : d2_ScreenHeight;
		rec->f1e = box->x > rec->f1e ? box->x : rec->f1e;
		rec->f20 = (box->x + box->width) < rec->f20 ? (box->x + box->width) : rec->f20;
		rec->f20 = rec->f20 < d2_ViewportWidth ? rec->f20 : d2_ViewportWidth;
	}
	switch (kind) {
	case 4:
		*(short*) (((int) d2_AnimationSlots + 0xd) + rec->bild_offset * 17) = x;
		*(short*) (((int) d2_AnimationSlots + 0xf) + rec->bild_offset * 17) = rec->y;
		return;
	case 0x40:
		win = &d2_Windows[rec->bild_offset];
		old_x = win->x;
		old_y = win->y;
		win->y = y;
		win->x = x;
		if (rec->f20 > d2_ViewportWidth) {
			rec->f20 = d2_ViewportWidth;
		}
		if (rec->f24 > d2_ScreenHeight) {
			rec->f24 = d2_ScreenHeight;
		}
		for (i = 0; i < win->count; i++) {
			child = win->list[i];
			d2_PositionControl((d2_Controls[child].x - old_x + win->x), (d2_Controls[child].y - old_y + win->y), child);
		}
		return;
	case 0x41:
		*(int*) (((int) d2_ResourceFilePath + 0x104) + rec->bild_offset * 0x160) = x;
		*(int*) (((int) d2_InputFields + 0x8) + rec->bild_offset * 0x160) = rec->y;
		break;
	}
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern Anim_100e7a0 d2_AnimationSlots[0x30];
/* SIZE 0x2f4, g_1015ea0 entries */
typedef struct {
	char p00[0x10];
	int x10;
	int x14;
	int x18;
	int x1c;
	int x20;
	char p24[4];
	int x28;
	int x2c;
	int x30;
	int x34;
	char p38[8];
	int x40;
	char p44[0x38];
	unsigned char x7c;
	unsigned char x7d;
	char p7e[0xa];
	int x88;
	char p8c[0x268];
} Ent469c;

/* SIZE 0x3cc, g_1015f40 entries */
typedef struct {
	char p0[4];
	int x;
	int y;
	char p8[0x1c];
	int* ids;
	int n;
	char p30[0x3cc - 0x30];
} Win2_469;

/* child rect at Ent469c.x40 */
typedef struct {
	char p0[4];
	int x1;
	int y1;
	int x2;
	int y2;
} Rect469;

extern Win2_469 d2_Windows[0x60];
extern UI_FIELD d2_UiFields[0x10];

/* ADDRESS: GOLDTL 0x00469c40 */
/* ADDRESS: GOLDDETL 0x0045d560 */
void d2_PositionControl(int x, int y, int index)
{
	D2_CONTROL_TL* e;
	Rect469* r;
	Win2_469* w;
	int kind;
	int t;
	int i;
	int idx;
	int xo;
	int yo;

	e = (D2_CONTROL_TL*) d2_Controls + index;
	kind = e->kind;
	e->x = x;
	e->y = y;
	e->value_07c = 8;
	e->value_07d = 8;
	if (kind != 0x40) {
		e->clip_top = 0;
		e->clip_bottom = d2_ScreenHeight;
		e->clip_left = 0;
		e->clip_right = d2_ViewportWidth;
	}
	else {
		e->clip_top = y;
		e->clip_bottom = y + e->height;
		e->clip_left = x;
		e->clip_right = x + e->width;
	}
	if (e->parent != 0) {
		r = e->parent;
		t = (r->y1 > e->clip_top) ? r->y1 : e->clip_top;

		e->clip_top = t;
		t = (r->y2 + r->y1 < e->clip_bottom) ? r->y2 + r->y1 : e->clip_bottom;

		e->clip_bottom = t;
		if (t >= d2_ScreenHeight) {
			t = d2_ScreenHeight;
		}
		e->clip_bottom = t;
		t = (r->x1 > e->clip_left) ? r->x1 : e->clip_left;

		e->clip_left = t;
		t = (r->x1 + r->x2 < e->clip_right) ? r->x1 + r->x2 : e->clip_right;

		e->clip_right = t;
		if (t >= d2_ViewportWidth) {
			t = d2_ViewportWidth;
		}
		e->clip_right = t;
	}
	switch (kind) {
	case 4:
		*(unsigned short*) ((char*) d2_AnimationSlots + 0xe + e->value_088 * 20) = e->x;
		*(unsigned short*) ((char*) d2_AnimationSlots + 0x10 + e->value_088 * 20) = e->y;
		break;
	case 0x40:
		w = &d2_Windows[e->value_088];
		xo = w->x;
		yo = w->y;
		w->x = x;
		w->y = y;
		if (e->clip_right > d2_ViewportWidth) {
			e->clip_right = d2_ViewportWidth;
		}
		if (e->clip_bottom > d2_ScreenHeight) {
			e->clip_bottom = d2_ScreenHeight;
		}
		for (i = 0; i < w->n; i++) {
			D2_CONTROL_TL* c;
			idx = w->ids[i];
			c = (D2_CONTROL_TL*) d2_Controls + idx;
			d2_PositionControl(c->x - xo + w->x, c->y - yo + w->y, idx);
		}
		break;
	case 0x41:
		d2_UiFields[e->value_088].x = x;
		d2_UiFields[e->value_088].y = e->y;
		break;
	}
}
#endif
