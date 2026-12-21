typedef struct D2_SLIDER_STATE {
	char pad0[0x18];
	int max;
	int min;
	int pos;
	char pad24[0x28 - 0x24];
	unsigned char flags;
	char pad29[0x12c - 0x29];
	int value;
} D2_SLIDER_STATE;
/* SIZE 0x130 */

extern D2_SLIDER_STATE* tp_d2_SelectedControl; /* 0x006ed9dc */
extern int io_LeftButtonDragLock;              /* 0x0146739c */
extern int io_LeftButtonHeld;                  /* 0x01467390 */
extern int d2_ActiveDragState;                 /* 0x006ed9f4 */
extern int io_MouseTopBound;                   /* 0x006310b4 */
extern int io_MouseBottomBound;                /* 0x005f323c */
extern int d2_SavedMouseTopBound;              /* 0x00f8a66c */
extern int d2_SavedMouseBottomBound;           /* 0x00f8a664 */
/* clang-format off */
#include "Develop/Units/d2.v1/client_cursor.h"
/* clang-format on */
extern int d2_SliderDragStartValue;  /* 0x006ed9c4 */
extern int d2_SliderDragStartMouseX; /* 0x006ed9e8 */
extern int d2_SliderDragStartMouseY; /* 0x006ed9ec */

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_UpdateSpinValue(D2_SLIDER_STATE* p, int v, int a3, int a4);

/* ADDRESS: GOLDDE 0x00477a70 */
void d2_HandleSliderDrag(void)
{
	int step;
	D2_SLIDER_STATE* spin;

	if (tp_d2_SelectedControl == 0 || !(tp_d2_SelectedControl->flags & 2)) {
		return;
	}
	if (io_LeftButtonDragLock != 0 && tp_d2_SelectedControl->value < tp_d2_SelectedControl->max) {
		tp_d2_SelectedControl->value = tp_d2_SelectedControl->max;
	}
	if (io_LeftButtonHeld == 0 || tp_d2_SelectedControl->value == -1) {
		return;
	}
	if (d2_ActiveDragState == 0) {
		step = d2_GetValueStep((char*) tp_d2_SelectedControl);
		d2_ActiveDragState = 1;
		d2_SavedMouseBottomBound = io_MouseBottomBound;
		d2_SavedMouseTopBound = io_MouseTopBound;
		spin = tp_d2_SelectedControl;
		d2_SliderDragStartValue = spin->value;
		d2_SliderDragStartMouseX = io_CursorXGold;
		d2_SliderDragStartMouseY = io_CursorYGold;
		if (spin->flags & 0x80) {
			io_MouseBottomBound = (d2_SliderDragStartValue - spin->min) * 4 / step + d2_SliderDragStartMouseY;
			io_MouseTopBound = (d2_SliderDragStartValue - spin->max) * 4 / step + d2_SliderDragStartMouseY;
		}
		spin->pos = (d2_SliderDragStartValue - spin->min) * 4 / step + d2_SliderDragStartMouseY;
	}
	d2_UpdateSpinValue(tp_d2_SelectedControl, d2_SliderDragStartValue, d2_SliderDragStartMouseY, io_CursorYGold);
}
