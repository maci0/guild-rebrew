/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char gm_CityStatsBuffer[];
extern float gm_CityPopulationSlope;
extern char gm_LastCityPopTime[];
extern unsigned char gm_CitySkillAverages[16];
#define ECO_STATS_BASE ((int) gm_CityStatsBuffer)
#define ECO_FIELD_EC14 ((int) &gm_CityPopulationSlope)
#define ECO_TIME_BASE ((int) gm_LastCityPopTime)
#define ECO_AVG_BASE ((int) gm_CitySkillAverages)
#define ECO_AVG_5 ((int) (gm_CitySkillAverages + 5))
#define ECO_SLOT_START ((int) (gm_EntitySlotTable + 2))
#define ECO_SLOT_END ((int) (gm_EntitySlotTable + 2 + 0x65400))

/* ADDRESS: GOLDTL 0x004fb4e0 */
/* ADDRESS: GOLDDETL 0x004e71f0 */
void gm_UpdateCityEconomyStats(char* a)
{
	int count;
	int sum;
	int acc[5];
	float f14;
	float f18;
	char* rec;
	int j;
	int w;

	count = 0;
	sum = 0;
	*(int*) gm_CityStatsBuffer = *(int*) a;
	a += 0x2c;
	*(int*) (gm_CityStatsBuffer + 4) = *(int*) (a - 0x28);
	*(int*) (gm_CityStatsBuffer + 8) = *(int*) (a - 0x24);
	*(int*) (gm_CityStatsBuffer + 0xc) = *(int*) (a - 0x20);
	f14 = *(float*) (a - 0x18);
	*(int*) (gm_CityStatsBuffer + 0x10) = *(int*) (a - 0x1c);
	*(float*) (gm_CityStatsBuffer + 0x14) = f14;
	f18 = *(float*) (a - 0x14);
	*(float*) (gm_CityStatsBuffer + 0x18) = f18;
	*(int*) (gm_CityStatsBuffer + 0x1c) = *(int*) (a - 0x10);
	*(int*) (gm_CityStatsBuffer + 0x20) = *(int*) (a - 0x0c);
	*(int*) (gm_CityStatsBuffer + 0x24) = *(int*) (a - 0x08);
	*(int*) &gm_CityPopulationSlope = *(int*) (a - 0x04);
	*(int*) gm_LastCityPopTime = *(int*) a;
	*(int*) (gm_LastCityPopTime + 4) = *(int*) (a + 0x04);
	*(int*) (gm_LastCityPopTime + 8) = *(int*) (a + 0x08);
	*(unsigned short*) (gm_LastCityPopTime + 0xc) = *(unsigned short*) (a + 0x0c);
	for (j = 0; j < 5; j++) {
		acc[j] = 0;
	}
	gm_CityPopulation = f18;
	gm_TargetCityPopulation = f14;
	rec = (char*) ECO_SLOT_START + 2;
	do {
		if (*(unsigned short*) (rec - 4) != 0xffff) {
			if (*(unsigned char*) (rec - 2) < 0xa) {
				w = *(unsigned char*) (rec + 4);
				if (w > 0) {
					count++;
					w = *(unsigned char*) (rec + 9);
					j = 0;
					sum += w;
					sum += w * 4;
					for (; j < 5; j++) {
						acc[j] = acc[j] + *(unsigned char*) (rec + 0x7c + j);
					}
				}
			}
		}
		rec += 0x21c;
	} while (rec - 2 < (char*) ECO_SLOT_END - 4);
	for (j = 0; j < 5; j++) {
		gm_CitySkillAverages[j] = ((double) acc[j] / (double) count);
	}
	gm_CitySkillAverages[5] = ((double) sum / (double) count);
	gm_PostPeriodicCityReport();
}
