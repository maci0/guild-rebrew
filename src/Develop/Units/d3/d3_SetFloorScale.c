#include "Develop/Units/d3/d3_floor_tl.h"

void d3_BuildFloorGeometry(char* a);

/* ADDRESS: GOLDTL 0x004416e0 */
void d3_SetFloorScale(char* floor, float scale)
{
	if (floor != 0) {
		((D3_FLOOR_TL*) floor)->cellYAxisZ.f32 = -scale;
		((D3_FLOOR_TL*) floor)->cellXAxisX.f32 = scale;
		d3_BuildFloorGeometry(floor);
	}
}
