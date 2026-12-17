#include <string.h>

typedef struct {
	int a;
	int b;
	int missing_residence_rate;
	int d;
	int city_population;
} CITY_HISTORY_SAMPLE;
/* SIZE 0x14 */

#include "Develop/client_types.h"
extern GRAPH_SAMPLE gm_CityHistorySamples[16];
extern int g_99f5e4;
extern int g_99f5e8;
extern int gm_MissingResidenceRate;
extern int g_99f604;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLD 0x4f88c0 */

/* ADDRESS: GOLDDETL 0x004e6a90 */
/* ADDRESS: GOLD 0x004f88c0 */
void gm_PushCityHistorySample(void)
{
	memmove(
		((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples),
		((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples) + 1,
		15 * sizeof(CITY_HISTORY_SAMPLE)
	);
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].a = g_99f5e4;
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].b = g_99f5e8;
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].missing_residence_rate = gm_MissingResidenceRate;
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].d = g_99f604;
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].city_population = gm_CityPopulation;
}
