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
unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);

#include "Develop/client_types.h"

extern GRAPH_SAMPLE gm_CityHistorySamples[16];
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];

/* ADDRESS: GOLD 0x0051b940 */
/* ADDRESS: GOLDTL 0x005208e0 */
/* ADDRESS: GOLDDE 0x00509bb0 */
int ls_SaveCityStatsAndCrimeGrid(char* fp)
{
	int i;
	int r;

	if (vfs_fwrite((void*) &gm_CityStatsBuffer, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&g_99f5e4, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&g_99f5e8, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_MissingResidenceRate, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_MissingResidenceRate + 0x4), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_MissingResidenceRate + 0x8), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_MissingResidenceRate + 0xc), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_MissingResidenceRate + 0x10), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_MissingResidenceRate + 0x14), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&g_99f604, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_CityPopulationSlope, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) &gm_LastCityPopTime, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_LastCityPopTime + 0x4), 2, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_LastCityPopTime + 0x6), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_LastCityPopTime + 0xa), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_CityPopulation, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_TargetCityPopulation, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_DisasterState, 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0x4), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0x8), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0xc), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0x10), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0x14), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0x18), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0x1c), 4, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_DisasterState + 0x20), 4, 1, fp) <= 0) {
		return 0;
	}
	for (i = 0; i < 16; i++) {
		if (vfs_fwrite(&gm_CityHistorySamples[i].a, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[i].b, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[i].c, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[i].d, 4, 1, fp) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_CityHistorySamples[i].e, 4, 1, fp) <= 0) {
			return 0;
		}
	}
	if (vfs_fwrite((void*) &gm_RoundTaxStatHistory, 0x44, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_RoundTaxStatHistory + 0x44), 0x44, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_RoundTaxStatHistory + 0x88), 0x44, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_RoundTaxStatHistory + 0xcc), 0x44, 1, fp) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((int) &gm_RoundTaxStatHistory + 0x110), 0x44, 1, fp) <= 0) {
		return 0;
	}
	for (r = 0; r < 8; r++) {
		for (i = 0; i < 8; i++) {
			if (vfs_fwrite(&gm_CrimeGrid[r][i].demand, 2, 1, fp) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&gm_CrimeGrid[r][i].supply, 2, 1, fp) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&gm_CrimeGrid[r][i].pad4[0], 1, 1, fp) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&gm_CrimeGrid[r][i].pad4[4], 4, 1, fp) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}
