#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#pragma pack(push, 2)
typedef struct
{
	int a;
	unsigned short b;
	short b2;
	int c;
	short d;
} Blob14;
#pragma pack(pop)

extern Blob14 gm_LastCityPopTime;
extern pos14_7f4c00 gm_GameTime;
extern float gm_PrevCityPopulation, gm_CityPopulationSlope;

#pragma intrinsic(memcpy)

float __cdecl gm_GetCityStatsSummary(char* p);

/* ADDRESS: GOLDTL 0x004fb2c0 */
int __cdecl gm_UpdateCityStats(void)
{
	float buf[10];
	float v;
	double d;

	v = gm_GetCityStatsSummary((char*) buf);
	if (gm_CityPopulation == 0.0f) {
		memcpy(gm_CityStatsBuffer, buf, 40);
		d = ((double) v + 1.0) * gm_PrevCityPopulation;
		gm_TargetCityPopulation = d;
		gm_CityPopulation = (d * 0.95);
	} else {
		memcpy(gm_CityStatsBuffer, buf, 40);
		d = ((double) v + 1.0) * gm_PrevCityPopulation;
		gm_TargetCityPopulation = ((d - gm_TargetCityPopulation) * flt_0_5 + gm_TargetCityPopulation);
	}
	gm_LastCityPopTime = *(Blob14*) &gm_GameTime;
	gm_CityPopulationSlope = (gm_TargetCityPopulation - gm_CityPopulation) * 0.0007336182331406322;
	return gm_TargetCityPopulation;
}
