

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float gm_PrevCityPopulation;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* One expression keeps the quotient on the x87 stack; a named local spills it. */
float __cdecl gm_GetCityEconomyDelta(void)
{
	return MIN(1.0f, MAX(-1.0f, (gm_PrevCityPopulation - gm_CityPopulation) / gm_CityPopulation));
}
