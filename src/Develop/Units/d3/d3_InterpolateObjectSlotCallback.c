#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDTL 0x00445d20 */
/* ADDRESS: GOLDDETL 0x0043dab0 */
/* ADDRESS: GOLDDE 0x00449da0 */
char d3_InterpolateObjectSlotCallback(int obj, float* slotPos)
{
	float x;
	unsigned int i;

	x = *slotPos;
	i = x;
	d3_InterpolateObjectKeyframe(obj, i, x - i);
	return 1;
}
