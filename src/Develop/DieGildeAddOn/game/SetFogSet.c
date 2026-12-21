#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDETL 0x0040e380 */
/* ADDRESS: GOLDDE 0x0040e670 */
int SetFogSet(int* a, int* b, int* pct)
{
	d3_InterpolateSceneFog(*a, *b, MAX(MIN(*pct * 0.01f, 1.0f), 0.0f));
	return 1;
}
