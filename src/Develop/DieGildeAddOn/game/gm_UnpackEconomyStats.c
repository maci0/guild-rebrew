#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char g_slot_table[];
extern float gm_LastCityPopTime[1];
/* ADDRESS: GOLD 0x004f9020 */
int gm_UnpackEconomyStats(char* src)
{
	int sum;
	int count;
	int totals[5];
	int i;
	float a;
	float b;
	unsigned char* e;
	int t;
	int v;
	unsigned short w;
	unsigned char c;
	sum = 0;
	count = 0;
	*(int*) gm_CityStatsBuffer = *(int*) src;
	src += 0x2c;
	*(int*) 0x91b4c4 = *(int*) (src - 0x28);
	*(int*) 0x91b4c8 = *(int*) (src - 0x24);
	*(int*) 0x91b4cc = *(int*) (src - 0x20);
	*(int*) 0x91b4d0 = *(int*) (src - 0x1c);
	a = *(float*) (src - 0x18);
	totals[0] = count;
	*(float*) 0x91b4d4 = a;
	b = *(float*) (src - 0x14);
	totals[1] = sum;
	*(float*) 0x91b4d8 = b;
	*(int*) 0x91b4dc = *(int*) (src - 0x10);
	*(int*) 0x91b4e0 = *(int*) (src - 0xc);
	*(int*) 0x91b4e4 = *(int*) (src - 0x8);
	*(int*) 0x91aaf4 = *(int*) (src - 0x4);
	*(int*) gm_LastCityPopTime = *(int*) src;
	*(int*) 0x91b474 = *(int*) (src + 0x4);
	totals[2] = count;
	*(int*) 0x91b478 = *(int*) (src + 0x8);
	totals[3] = count;
	w = *(unsigned short*) (src + 0xc);
	totals[4] = count;
	gm_CityPopulation = b;
	*(unsigned short*) 0x91b47c = w;
	gm_TargetCityPopulation = a;
	e = *(unsigned char**) 0x7f4ca2;
	do {
		if (*(unsigned short*) (e - 2) != 0xffff) {
			if (e[0] < 10) {
				c = e[6];
				if (c > 0) {
					count++;
					v = e[0xb];
					sum += v * 5;
					i = 0;
					for (; i < 5; i++) {
						v = e[0x7e + i];
						t = totals[i];
						t += v;
						totals[i] = t;
					}
				}
			}
		}
	} while ((int) (e += 0x21c) < 0x7d5f82);
	for (i = 0; i < 5; i++) {
		*(unsigned char*) (0x91b460 + i) = (int) ((float) totals[i] / count);
	}
	*(unsigned char*) 0x91b465 = (int) ((float) sum / count);
	gm_PostPeriodicCityReport();
	return 0;
}
