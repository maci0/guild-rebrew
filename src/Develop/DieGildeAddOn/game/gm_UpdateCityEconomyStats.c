/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
extern char gm_LastCityPopTime[];

typedef struct {
	unsigned short words[7];
} CityTime14;

/* ADDRESS: GOLDTL 0x004fb4e0 */
/* ADDRESS: GOLDDETL 0x004e71f0 */
/* ADDRESS: GOLD 0x004f9020 */
/* ADDRESS: GOLDDE 0x004f9020 */
void gm_UpdateCityEconomyStats(char* a)
{
	int count;
	int sum;
	int acc[5];
	float f14;
	float f18;
	int j;
	int w;
	int i;

	count = 0;
	sum = 0;
	*(int*) gm_CityStatsBuffer = *(int*) a;
	*(int*) (gm_CityStatsBuffer + 4) = *(int*) (a + 4);
	*(int*) (gm_CityStatsBuffer + 8) = *(int*) (a + 0x8);
	*(int*) (gm_CityStatsBuffer + 0xc) = *(int*) (a + 0xc);
	*(int*) (gm_CityStatsBuffer + 0x10) = *(int*) (a + 0x10);
	f14 = *(float*) (a + 0x14);
	*(float*) (gm_CityStatsBuffer + 0x14) = f14;
	f18 = *(float*) (a + 0x18);
	*(float*) (gm_CityStatsBuffer + 0x18) = f18;
	*(int*) (gm_CityStatsBuffer + 0x1c) = *(int*) (a + 0x1c);
	*(int*) (gm_CityStatsBuffer + 0x20) = *(int*) (a + 0x20);
	*(int*) (gm_CityStatsBuffer + 0x24) = *(int*) (a + 0x24);
	*(int*) &gm_CityPopulationSlope = *(int*) (a + 0x28);
	*(CityTime14*) gm_LastCityPopTime = *(CityTime14*) (a + 0x2c);
	for (j = 0; j < 5; j++) {
		acc[j] = 0;
	}
	gm_CityPopulation = f18;
	gm_TargetCityPopulation = f14;
	for (i = 0; i < 0x300; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index != 0xffff) {
			if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type < 0xa) {
				w = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].health;
				if (w > 0) {
					count++;
					w = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].mode;
					j = 0;
					sum += w;
					sum += w * 4;
					for (; j < 5; j++) {
						acc[j] = acc[j] + ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].levels[j];
					}
				}
			}
		}
	}
	for (j = 0; j < 5; j++) {
		gm_CitySkillAverages[j] = ((double) acc[j] / (double) count);
	}
	gm_CitySkillAverages[5] = ((double) sum / (double) count);
	gm_PostPeriodicCityReport();
}
