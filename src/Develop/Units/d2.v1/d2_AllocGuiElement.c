#include "Develop/Units/d2.v1/d2_gui.h"
extern GuiEnt** d2_ZOrderStack;
extern int d2_MaxAllocatedElementId;

/* ADDRESS: GOLD 0x0046c9e0 */
/* ADDRESS: GOLDDE 0x0046c9f0 */
int d2_AllocGuiElement(void)
{
	int index;
	int i;
	GuiEnt* element;

	index = d2_FindFreeElementSlot();
	if (index == -1) {
		return index;
	}
	element = &d2_Controls[index];
	for (i = 0x2ff; i >= 0; i--) {
		if (d2_ZOrderStack[i] != 0) {
			i++;
			break;
		}
	}
	if (i < 0) {
		i = 0;
	}
	d2_ZOrderStack[i] = element;
	if (index > d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = index;
	}
	*(int*) ((char*) &d2_Controls[index] + 4) = 1;
	return index;
}
