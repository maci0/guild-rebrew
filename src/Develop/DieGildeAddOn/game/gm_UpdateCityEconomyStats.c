#include "Develop/DieGildeAddOn/game/game_data.h"
extern char gm_CityStatsBuffer[];
extern float gm_CityPopulationSlope;
extern char gm_LastCityPopTime[];
extern unsigned char gm_CitySkillAverages[16];
#define ECO_STATS_BASE ((int) gm_CityStatsBuffer)
#define ECO_FIELD_EC14 ((int) &gm_CityPopulationSlope)
#define ECO_TIME_BASE  ((int) gm_LastCityPopTime)
#define ECO_AVG_BASE   ((int) gm_CitySkillAverages)
#define ECO_AVG_5      ((int) (gm_CitySkillAverages + 5))
#define ECO_SLOT_START ((int) (gm_EntitySlotTable + 2))
#define ECO_SLOT_END   ((int) (gm_EntitySlotTable + 2 + 0x65400))

/* ADDRESS: GOLDTL 0x004fb4e0 */
/* ADDRESS: GOLDDE 0x004e71f0 */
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
	*(int*) ((char*) ECO_STATS_BASE + 0x00) = *(int*) (a + 0x00);
	a += 0x2c;
	*(int*) ((char*) ECO_STATS_BASE + 0x04) = *(int*) (a - 0x28);
	*(int*) ((char*) ECO_STATS_BASE + 0x08) = *(int*) (a - 0x24);
	*(int*) ((char*) ECO_STATS_BASE + 0x0c) = *(int*) (a - 0x20);
	f14 = *(float*) (a - 0x18);
	*(int*) ((char*) ECO_STATS_BASE + 0x10) = *(int*) (a - 0x1c);
	*(float*) ((char*) ECO_STATS_BASE + 0x14) = f14;
	f18 = *(float*) (a - 0x14);
	*(float*) ((char*) ECO_STATS_BASE + 0x18) = f18;
	*(int*) ((char*) ECO_STATS_BASE + 0x1c) = *(int*) (a - 0x10);
	*(int*) ((char*) ECO_STATS_BASE + 0x20) = *(int*) (a - 0x0c);
	*(int*) ((char*) ECO_STATS_BASE + 0x24) = *(int*) (a - 0x08);
	*(int*) ECO_FIELD_EC14 = *(int*) (a - 0x04);
	*(int*) (ECO_TIME_BASE + 0x00) = *(int*) (a + 0x00);
	*(int*) (ECO_TIME_BASE + 0x04) = *(int*) (a + 0x04);
	*(int*) (ECO_TIME_BASE + 0x08) = *(int*) (a + 0x08);
	*(unsigned short*) (ECO_TIME_BASE + 0x0c) = *(unsigned short*) (a + 0x0c);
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
	} while ((int) (rec += 0x21c) < (int) ECO_SLOT_END - 2);
	for (j = 0; j < 5; j++) {
		*(unsigned char*) (ECO_AVG_BASE + j) = ((double) acc[j] / (double) count);
	}
	*(unsigned char*) ECO_AVG_5 = ((double) sum / (double) count);
	gm_PostPeriodicCityReport();
}
