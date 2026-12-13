#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>

extern char tp_ch_PathGrid[];
extern float flt_5_33;

/* ADDRESS: GOLDTL 0x005b00f0 */
/* ADDRESS: GOLD 0x005a6cc0 */
/* ADDRESS: GOLDDE 0x00594af0 */
void d2_ProjectMapCoordToScreen(char* obj, int offsetX, int offsetY)
{
	float a;
	float b;
	float v;
	float w;

	a = ((*(int*) (obj + 8) - (double) *(int*) (*(char**) tp_ch_PathGrid + 0x20) * 0.5) * flt_5_33);
	b = (((double) *(int*) (obj + 0xc)) - (double) *(int*) (*(char**) tp_ch_PathGrid + 0x20) * 0.5) * flt_5_33;
	v = fabs(a) / ((float) d2_CityMapWidth * 0.5f);
	w = (float) fabs(b) / ((float) d2_CityMapHeight * 0.5f);
	if (!(0.0f > a)) {
		v = v * 51.0f + a;
	}
	else {
		v = a - v * 51.0f;
	}
	if (!(b < 0.0f)) {
		w = w * 51.0f + b;
	}
	else {
		w = b - w * 51.0f;
	}
	*(float*) (obj + 0x10) = (float) offsetX + ((float) d2_CityMapWidth * 0.5f + v);
	*(float*) (obj + 0x14) = (float) d2_CityMapHeight * 0.5f + (float) offsetY + w;
}
