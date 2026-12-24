/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

/* Fonts of the windows, one per window record. */
#ifdef REBREW_GOLD
extern short g_f8f39c[];
#define WINDOW_FONTS g_f8f39c
#else
extern int g_10161cc[];
#define WINDOW_FONTS g_10161cc
#endif

int d2_AddElementToWindow(int, int, int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005a9790 */
/* ADDRESS: GOLDDE 0x005bb950 */
int d2_CreateItemRowControls(int row, int id, int* out, int layer)
{
	out[1] = d2_AddElementToWindow(0, row * 120, 0x74c, layer);
	out[0] = d2_AddElementToWindow(0xd, row * 120 + 5, id, layer);
	((D2_GUI_CONTROL*) d2_Controls)[out[0]].value_05c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[out[0]].flags_1d0 = 3;
	out[2] = d2_CreateChildWindow(0x40, row * 120, 0xcd, 0x57, 0x10, layer);
	WINDOW_FONTS[out[2] * (D2_WINDOW_SIZE / sizeof(WINDOW_FONTS[0]))] = 0x54;
	return out[1];
}
