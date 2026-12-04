// d2_ClearRouteMarkerSlot — clear slot a: free + reset.

#include "Develop/Units/d2.v1/d2_gui.h"

extern int d2_RadioSlots[8];
void __cdecl d2_ClearRouteMarkerSlot(int index)
{
	d2_DestroyGuiElement(*(int*) ((char*) d2_RadioSlots + index * 8));
	*(int*) ((char*) d2_RadioSlots + index * 8) = 0xffffffff;
	*(int*) (0xf812a4 + index * 8) = 0;
}
