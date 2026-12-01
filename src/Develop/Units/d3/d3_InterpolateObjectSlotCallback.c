#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDTL 0x00445d20 */
/* ADDRESS: GOLDDE 0x0043dab0 */
char __cdecl d3_InterpolateObjectSlotCallback(int obj, float* slotPos)
{
	float x;
	unsigned int i;

	x = *slotPos;
	i = (unsigned int) x;
	d3_InterpolateObjectKeyframe(obj, i, x - i);
	return 1;
}
