extern int d3_FackelSlotCount;
extern char* d3_FackelSlots[];



#include <string.h>

void __cdecl d3_RegisterFackelSlot(char* s)
{
	if (strstr(s, "ub_FACKEL_") != 0 && d3_FackelSlotCount < 0x20) {
		d3_FackelSlots[d3_FackelSlotCount++] = s;
	}
}
