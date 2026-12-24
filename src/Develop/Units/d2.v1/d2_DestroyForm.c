#ifdef REBREW_GOLD
/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/gold_gui.h"
/* clang-format on */
extern GuiObj d2_Forms[];
int d2_CloseWindow(int);
void d2_ReleaseSurface(int);

/* ADDRESS: GOLD 0x004758e0 */
/* ADDRESS: GOLDDE 0x004758f0 */
void d2_DestroyForm(int index)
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
		d2_ReleaseSurface(*(int*) ((char*) object + 0x1a4));
	}
	if (*(int*) ((char*) object + 0x1a8) != 0) {
		d2_ReleaseSurface(*(int*) ((char*) object + 0x1a8));
	}
	memset(object, 0, sizeof(*object));
}
#else
#include "Develop/DieGildeAddOn/game/client_data.h"

#include <string.h>

extern int d2_CloseWindow(int index);
extern int d2_ReleaseSurface(void* o);
/* ADDRESS: GOLDTL 0x00471e30 */
/* ADDRESS: GOLDDETL 0x00465330 */
void d2_DestroyForm(int dialogIndex)
{
	D2_FORM_RECORD* base;
	int i;
	int* slot;
	int* items;

	if (dialogIndex > 0x30) {
		if (dialogIndex < 1) {
			return;
		}
	}
	base = &d2_Forms[dialogIndex];
	if (base->used == 0) {
		return;
	}
	items = (int*) d2_FormPageWindows;
	for (i = d2_Forms[dialogIndex].count - 1; i >= 0; i--) {
		d2_CloseWindow(items[dialogIndex * 175 + i]);
	}
	slot = (int*) base->h;
	for (i = 0; i < 2; i++) {
		if (slot[-2] != 0) {
			d2_ReleaseSurface((void*) slot[-2]);
		}
		if (slot[0] != 0) {
			d2_ReleaseSurface((void*) slot[0]);
		}
		slot++;
	}
	memset(base, 0, 700);
}
#endif
