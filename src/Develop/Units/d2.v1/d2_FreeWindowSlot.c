/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/gold_gui.h"
/* clang-format on */
extern GuiObj d2_Forms[];
int d2_CloseWindow(int);
void d2_DestroySurface(int);

/* ADDRESS: GOLD 0x004758e0 */
/* ADDRESS: GOLDDE 0x004758f0 */
void d2_FreeWindowSlot(int index)
{
	GuiObj* object;
	int i;

	/* NOLINTNEXTLINE(misc-redundant-expression): the redundant test reproduces the native code */
	if (index > 0x30 && index < 1) {
		return;
	}

	object = &d2_Forms[index];
	if (d2_Forms[index].used == 0) {
		return;
	}
	for (i = d2_Forms[index].count - 1; i >= 0; i--) {
		d2_CloseWindow(d2_Forms[index].wins[i]);
	}
	if (*(int*) ((char*) object + 0x1a4) != 0) {
		d2_DestroySurface(*(int*) ((char*) object + 0x1a4));
	}
	if (*(int*) ((char*) object + 0x1a8) != 0) {
		d2_DestroySurface(*(int*) ((char*) object + 0x1a8));
	}
	memset(object, 0, sizeof(*object));
}
