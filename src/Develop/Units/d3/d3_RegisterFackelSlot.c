#include <string.h>

extern int d3_FackelSlotCount;
extern char* d3_FackelSlots[];

void d3_RegisterFackelSlot(char* nodeName)
{
	if (strstr(nodeName, "ub_FACKEL_") != 0 && d3_FackelSlotCount < 0x20) {
		d3_FackelSlots[d3_FackelSlotCount++] = nodeName;
	}
}
