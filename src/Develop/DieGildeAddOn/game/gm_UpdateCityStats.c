#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>

#pragma pack(push, 2)
typedef struct {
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

float gm_GetCityStatsSummary(char* p);

static const float flt_0_5 = 0.5f;

/* ADDRESS: GOLDTL 0x004fb2c0 */
int gm_UpdateCityStats(void)
{
	float city_stats[10];
	float population_change_ratio;
	double projected_population;

	population_change_ratio = gm_GetCityStatsSummary((char*) city_stats);
	if (gm_CityPopulation == 0.0f) {
		memcpy(gm_CityStatsBuffer, city_stats, 40);
		projected_population = ((double) population_change_ratio + 1.0) * gm_PrevCityPopulation;
		gm_TargetCityPopulation = projected_population;
		gm_CityPopulation = (projected_population * 0.75);
	}
	else {
		memcpy(gm_CityStatsBuffer, city_stats, 40);
		projected_population = ((double) population_change_ratio + 1.0) * gm_PrevCityPopulation;
		gm_TargetCityPopulation =
			((projected_population - gm_TargetCityPopulation) * flt_0_5 + gm_TargetCityPopulation);
	}
	gm_LastCityPopTime = *(Blob14*) &gm_GameTime;
	gm_CityPopulationSlope = (gm_TargetCityPopulation - gm_CityPopulation) * 0.0007336182331406322;
	return gm_TargetCityPopulation;
}
