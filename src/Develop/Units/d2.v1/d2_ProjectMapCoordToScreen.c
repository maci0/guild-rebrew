#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>

extern char tp_ch_PathGrid[];
extern float d2_CityMapScale;

/* ADDRESS: GOLDTL 0x005b00f0 */
/* ADDRESS: GOLD 0x005a6cc0 */
/* ADDRESS: GOLDDETL 0x00594af0 */
/* ADDRESS: GOLDDE 0x005a6b70 */
void d2_ProjectMapCoordToScreen(char* obj, int offsetX, int offsetY)
{
	double mapCenter;
	float a;
	float b;
	float v;
	float w;

	mapCenter = (double) *(int*) (*(char**) tp_ch_PathGrid + 0x20) * 0.5;
	a = ((*(int*) (obj + 8) - mapCenter) * d2_CityMapScale);
	b = (float) (*(int*) (obj + 0xc) - mapCenter) * d2_CityMapScale;
	v = fabs(a) / ((float) d2_CityMapWidth * 0.5f);
	w = (float) fabs(b) / ((float) d2_CityMapHeight * 0.5f);
	if (a < 0.0f) {
		v = a - v * 51.0f;
	}
	else {
		v = v * 51.0f + a;
	}
	if (b < 0.0f) {
		w = b - w * 51.0f;
	}
	else {
		w = w * 51.0f + b;
	}
	*(float*) (obj + 0x10) = (float) offsetX + (float) d2_CityMapWidth * 0.5f + v;
	*(float*) (obj + 0x14) = (float) d2_CityMapHeight * 0.5f + (float) offsetY + w;
}
