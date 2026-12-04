


#include <string.h>

#pragma intrinsic(memcpy, memset)

#include "Develop/client_types.h"
extern Rec24_99f5a0 gm_DisasterState;
extern char gm_RoundTaxStatHistory[];
extern char gm_SimCityStatsRecord[];
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];
extern GRAPH_SAMPLE gm_CityHistorySamples[16];
extern char gm_CityStatsBuffer[];
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDE 0x004e6470 */
void __cdecl gm_ResetCityStats(void)
{
	memset(&gm_DisasterState, 0, 36);
	memset(gm_RoundTaxStatHistory, 0, 340);
	memset(gm_SimCityStatsRecord, 0, 104);
	memset(((char*)gm_CrimeGrid), 0, 1536);
	memset(((char*)gm_CityHistorySamples), 0, 320);
	memset(gm_CityStatsBuffer, 0, 40);
	gm_DisasterState.head = -1;
	(*(int*)&gm_CityPopulation) = 0;
}
