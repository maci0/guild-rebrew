/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/client_types.h"
/* clang-format on */

#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

/* Offsets of the position in an animation slot record, and its size. */
#ifdef REBREW_GOLD
#define ANIMATION_SLOT_X 0xd
#define ANIMATION_SLOT_SIZE 0x11
#else
#define ANIMATION_SLOT_X 0xe
#define ANIMATION_SLOT_SIZE 0x14
#endif
#define ANIMATION_SLOT(index) ((char*) d2_AnimationSlots + (index) * ANIMATION_SLOT_SIZE)

extern Anim_100e7a0 d2_AnimationSlots[0x30];
extern UI_FIELD d2_UiFields[0x10];

/* ADDRESS: GOLD 0x0046cd90 */
/* ADDRESS: GOLDTL 0x00469c40 */
/* ADDRESS: GOLDDETL 0x0045d560 */
/* ADDRESS: GOLDDE 0x0046cda0 */
void d2_PositionControl(D2_COORD x, D2_COORD y, int id)
{
	D2_GUI_CONTROL* control;
	D2_GUI_WINDOW* parent;
	D2_GUI_WINDOW* window;
	int kind;
	int i;
	int child;
	int old_x;
	int old_y;

	control = &((D2_GUI_CONTROL*) d2_Controls)[id];
	kind = control->kind;
	control->x = x;
	control->y = y;
	control->value_07c = 8;
	control->value_07d = 8;
	if (kind != 0x40) {
		control->clip_top = 0;
		control->clip_bottom = d2_ScreenHeight;
		control->clip_left = 0;
		control->clip_right = d2_ViewportWidth;
	}
	else {
		control->clip_top = y;
		control->clip_bottom = control->height + y;
		control->clip_left = x;
		control->clip_right = control->width + x;
	}
	parent = (D2_GUI_WINDOW*) control->parent;
	if (parent != 0) {
		control->clip_top = parent->y > control->clip_top ? parent->y : control->clip_top;
		control->clip_bottom =
			parent->height + parent->y < control->clip_bottom ? parent->height + parent->y : control->clip_bottom;
		control->clip_bottom = control->clip_bottom < d2_ScreenHeight ? control->clip_bottom : d2_ScreenHeight;
		control->clip_left = parent->x > control->clip_left ? parent->x : control->clip_left;
		control->clip_right =
			parent->x + parent->width < control->clip_right ? parent->x + parent->width : control->clip_right;
		control->clip_right = control->clip_right < d2_ViewportWidth ? control->clip_right : d2_ViewportWidth;
	}
	switch (kind) {
	case 4:
		*(short*) (ANIMATION_SLOT(control->value_088) + ANIMATION_SLOT_X) = control->x;
		*(short*) (ANIMATION_SLOT(control->value_088) + ANIMATION_SLOT_X + 2) = control->y;
		break;
	case 0x40:
		window = (D2_GUI_WINDOW*) &d2_Windows[control->value_088];
		old_x = window->x;
		old_y = window->y;
		window->x = x;
		window->y = y;
		if (control->clip_right > d2_ViewportWidth) {
			control->clip_right = d2_ViewportWidth;
		}
		if (control->clip_bottom > d2_ScreenHeight) {
			control->clip_bottom = d2_ScreenHeight;
		}
		for (i = 0; i < window->control_count; i++) {
			child = window->control_ids[i];
			d2_PositionControl(
				((D2_GUI_CONTROL*) d2_Controls)[child].x - old_x + window->x,
				((D2_GUI_CONTROL*) d2_Controls)[child].y - old_y + window->y,
				child
			);
		}
		break;
	case 0x41:
		d2_UiFields[control->value_088].x = x;
		d2_UiFields[control->value_088].y = control->y;
		break;
	}
}
