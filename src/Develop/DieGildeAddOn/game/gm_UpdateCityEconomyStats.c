#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLDDE)
#define ECO_STATS_BASE 0x947680
#define ECO_FIELD_EC14 0x946cb4
#define ECO_TIME_BASE  0x947630
#define ECO_AVG_BASE   0x947620
#define ECO_AVG_5      0x947625
#define ECO_SLOT_START 0x79cd42
#define ECO_SLOT_END   0x802142
#else
#define ECO_STATS_BASE 0x99f5e0
#define ECO_FIELD_EC14 0x99ec14
#define ECO_TIME_BASE  0x99f590
#define ECO_AVG_BASE   0x99f580
#define ECO_AVG_5      0x99f585
#define ECO_SLOT_START 0x7f4ca2
#define ECO_SLOT_END   0x85a0a2
#endif

/* ADDRESS: GOLDTL 0x004fb4e0 */
/* ADDRESS: GOLDDE 0x004e71f0 */
void gm_UpdateCityEconomyStats(char* a)
{
	int count;
	int sum;
	int acc[5];
	float f14;
	float f18;
	int rec;
	int j;
	int w;

	count = 0;
	sum = 0;
	*(int*) ((char*) ECO_STATS_BASE + 0x00) = *(int*) (a + 0x00);
	a += 0x2c;
	*(int*) ((char*) ECO_STATS_BASE + 0x04) = *(int*) (a - 0x28);
	*(int*) ((char*) ECO_STATS_BASE + 0x08) = *(int*) (a - 0x24);
	*(int*) ((char*) ECO_STATS_BASE + 0x0c) = *(int*) (a - 0x20);
	*(int*) ((char*) ECO_STATS_BASE + 0x10) = *(int*) (a - 0x1c);
	f14 = *(float*) (a - 0x18);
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
	for (rec = ECO_SLOT_START + 2; rec < ECO_SLOT_END; rec += 0x21c) {
		if (*(unsigned short*) ((char*) rec - 4) != 0xffff) {
			if (*(unsigned char*) ((char*) rec - 2) < 0xa) {
				w = *(unsigned char*) ((char*) rec + 4);
				if (w > 0) {
					count++;
					w = *(unsigned char*) ((char*) rec + 9);
					j = 0;
					sum += w;
					sum += w * 4;
					for (; j < 5; j++) {
						acc[j] = acc[j] + *(unsigned char*) ((char*) rec + 0x7c + j);
					}
				}
			}
		}
	}
	for (j = 0; j < 5; j++) {
		*(unsigned char*) (ECO_AVG_BASE + j) = ((double) acc[j] / (double) count);
	}
	*(unsigned char*) ECO_AVG_5 = ((double) sum / (double) count);
	gm_PostPeriodicCityReport();
}
