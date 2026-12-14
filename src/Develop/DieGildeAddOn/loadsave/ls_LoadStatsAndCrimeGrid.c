#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_99f5e4;
extern int g_99f5e8;
extern int gm_MissingResidenceRate;
extern int g_99f604;
extern float gm_CityPopulationSlope;
extern char gm_LastCityPopTime[];
#include "Develop/client_types.h"
extern Rec24_99f5a0 gm_DisasterState;
extern char gm_RoundTaxStatHistory[];
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/client_types.h"

extern GRAPH_SAMPLE gm_CityHistorySamples[16];
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];

/* ADDRESS: GOLD 0x0051f750 */
/* ADDRESS: GOLDTL 0x005246e0 */
/* ADDRESS: GOLDDE 0x0050d9b0 */
unsigned int ls_LoadStatsAndCrimeGrid(unsigned int stream)
{
	int i;
	int j;
	int value;

	value = 0;
	if (!ls_ReadVfsDataChecked((void*) &gm_CityStatsBuffer, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&g_99f5e4, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&g_99f5e8, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_MissingResidenceRate, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_MissingResidenceRate + 0x4), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_MissingResidenceRate + 0x8), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_MissingResidenceRate + 0xc), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_MissingResidenceRate + 0x10), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_MissingResidenceRate + 0x14), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&g_99f604, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_CityPopulationSlope, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) &gm_LastCityPopTime, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_LastCityPopTime + 0x4), 2, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_LastCityPopTime + 0x6), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_LastCityPopTime + 0xa), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_CityPopulation, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_TargetCityPopulation, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_DisasterState, 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0x4), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0x8), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0xc), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0x10), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0x14), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0x18), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0x1c), 4, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_DisasterState + 0x20), 4, 1, (void*) stream)) {
		return 0;
	}
	for (i = 0; i < 16; i++) {
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[i].a, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[i].b, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[i].c, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[i].d, 4, 1, (void*) stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&gm_CityHistorySamples[i].e, 4, 1, (void*) stream)) {
			return 0;
		}
	}
	if (!ls_ReadVfsDataChecked((void*) &gm_RoundTaxStatHistory, 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_RoundTaxStatHistory + 0x44), 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_RoundTaxStatHistory + 0x88), 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_RoundTaxStatHistory + 0xcc), 0x44, 1, (void*) stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &gm_RoundTaxStatHistory + 0x110), 0x44, 1, (void*) stream)) {
		return 0;
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			if (!ls_ReadVfsDataChecked(&gm_CrimeGrid[i][j].demand, 2, 1, (void*) stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&gm_CrimeGrid[i][j].supply, 2, 1, (void*) stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&gm_CrimeGrid[i][j].pad4[0], 1, 1, (void*) stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&gm_CrimeGrid[i][j].pad4[4], 4, 1, (void*) stream)) {
				return 0;
			}
		}
	}
	return 1;
}
