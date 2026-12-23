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
