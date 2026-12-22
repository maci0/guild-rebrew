#include "Develop/DieGildeAddOn/game/game_data.h"
extern float gm_LastCityPopTime[1];
/* ADDRESS: GOLD 0x004f9020 */
/* ADDRESS: GOLDDE 0x004f9020 */
int gm_UpdateCityEconomyStats(char* src)
{
	int totals[5];
	int count;
	int sum = 0;
	int i;
	float a;
	float b;
	unsigned char* e;
	unsigned int v;
	int t;
	unsigned short w;
	unsigned char ch;
	count = 0;
	sum = 0;
	totals[0] = count;
	totals[1] = sum;
	*(int*) gm_CityStatsBuffer = *(int*) src;
	src += 0x2c;
	*(int*) 0x91b4c4 = *(int*) (src - 0x28);
	*(int*) 0x91b4c8 = *(int*) (src - 0x24);
	*(int*) 0x91b4cc = *(int*) (src - 0x20);
	*(int*) 0x91b4d0 = *(int*) (src - 0x1c);
	a = *(float*) (src - 0x18);
	*(float*) 0x91b4d4 = a;
	b = *(float*) (src - 0x14);
	*(float*) 0x91b4d8 = b;
	*(int*) 0x91b4dc = *(int*) (src - 0x10);
	*(int*) 0x91b4e0 = *(int*) (src - 0xc);
	*(int*) 0x91b4e4 = *(int*) (src - 0x8);
	*(int*) &gm_CityPopulationSlope = *(int*) (src - 0x4);
	*(int*) gm_LastCityPopTime = *(int*) src;
	*(int*) ((char*) gm_LastCityPopTime + 0x4) = *(int*) (src + 0x4);
	totals[2] = 0;
	totals[3] = 0;
	*(int*) ((char*) gm_LastCityPopTime + 0x8) = *(int*) (src + 0x8);
	totals[4] = 0;
	w = *(unsigned short*) (src + 0xc);
	gm_CityPopulation = b;
	*(unsigned short*) ((char*) gm_LastCityPopTime + 0xc) = w;
	gm_TargetCityPopulation = a;
	e = *(unsigned char**) ((char*) gm_EntityRelationMatrix + 0xf942);
L_c6:
	ch = e[6];
	if (*(unsigned short*) (e - 2) != 0xffff && e[0] < 10 && ch > 0) {
		count++;
		v = e[0xb];
		i = 0;
		sum += v;
		sum += v * 4;
		for (; i < 5; i++) {
			t = totals[i];
			v = e[0x7e + i];
			totals[i] = t + v;
		}
	}
	e += 0x21c;
	if ((int) e < 0x7d5f82) {
		goto L_c6;
	}
	for (i = 0; i < 5; i++) {
		*(unsigned char*) (((int) gm_CitySkillAverages) + i) = (int) ((float) totals[i] / count);
	}
	*(unsigned char*) ((char*) gm_CitySkillAverages + 0x5) = (int) ((float) sum / count);
	gm_PostPeriodicCityReport();
	return 0;
}
