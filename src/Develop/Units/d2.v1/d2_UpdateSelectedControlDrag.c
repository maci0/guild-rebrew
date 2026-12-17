typedef struct Spin {
	char pad0[0x18];
	int max;
	int min;
	int pos;
	char pad24[0x28 - 0x24];
	unsigned char flags;
	char pad29[0x12c - 0x29];
	int value;
} Spin;
/* SIZE 0x130 */

extern int tp_d2_SelectedControl;
extern int io_LeftButtonDragLock;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_ActiveDragState;
extern int d2_SavedMouseTopBound;
extern int d2_SavedMouseBottomBound;
extern int d2_SliderDragStartValue;
extern int d2_SliderDragStartMouseX;
extern int d2_SliderDragStartMouseY;

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_UpdateSpinValue(Spin* p, int v, int a3, int a4);

/* ADDRESS: GOLDDETL 0x00467480 */
int d2_UpdateSelectedControlDrag(void)
{
	int step;
	Spin* p;

	if ((*(Spin**) &tp_d2_SelectedControl) == 0 || !((*(Spin**) &tp_d2_SelectedControl)->flags & 2)) {
		return 0;
	}
	if (io_LeftButtonDragLock != 0 &&
		(*(Spin**) &tp_d2_SelectedControl)->value < (*(Spin**) &tp_d2_SelectedControl)->max) {
		(*(Spin**) &tp_d2_SelectedControl)->value = (*(Spin**) &tp_d2_SelectedControl)->max;
	}
	if (io_LeftButtonHeld == 0 || (*(Spin**) &tp_d2_SelectedControl)->value == -1) {
		return 0;
	}
	if (d2_ActiveDragState == 0) {
		step = d2_GetValueStep((char*) (*(Spin**) &tp_d2_SelectedControl));
		d2_ActiveDragState = 1;
		d2_SavedMouseBottomBound = d2_MouseBottomBoundary;
		d2_SavedMouseTopBound = d2_MouseTopBoundary;
		p = (*(Spin**) &tp_d2_SelectedControl);
		d2_SliderDragStartValue = p->value;
		d2_SliderDragStartMouseX = io_ActiveCursorX;
		d2_SliderDragStartMouseY = io_ActiveCursorY;
		if (p->flags & 0x80) {
			d2_MouseBottomBoundary = (d2_SliderDragStartValue - p->min) * 4 / step + d2_SliderDragStartMouseY;
			d2_MouseTopBoundary = (d2_SliderDragStartValue - p->max) * 4 / step + d2_SliderDragStartMouseY;
		}
		p->pos = (d2_SliderDragStartValue - p->min) * 4 / step + d2_SliderDragStartMouseY;
	}
	d2_UpdateSpinValue(
		(*(Spin**) &tp_d2_SelectedControl),
		d2_SliderDragStartValue,
		d2_SliderDragStartMouseY,
		io_ActiveCursorY
	);
	return 1;
}
