

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_773d58;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* One expression keeps the quotient on the x87 stack; a named local spills it. */
float __cdecl gm_CalcRelativePopulationDifference(void)
{
	return MIN(1.0f, MAX(-1.0f, (g_773d58 - gm_CityPopulation) / gm_CityPopulation));
}
