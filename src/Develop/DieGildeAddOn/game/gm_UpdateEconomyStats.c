#include "Develop/DieGildeAddOn/game/client_data.h"
extern float gm_CityPopulation, gm_TargetCityPopulation, g_99ec14, gm_LastCityPopTime[];
extern char gm_CityStatsBuffer[];
void __cdecl gm_CollectOccupancyStats(void*);
void __cdecl cm_RequestUpdateEconomyStats(void*);
void* __cdecl memcpy(void* dst, const void* src, unsigned int n);

typedef struct {
	int f00;
	int f04;
	int f08;
	int f0c;
	int f10;
	float f14;
	float f18;
	int f1c;
	int f20;
	int f24;
} ECON_STATS;

typedef struct {
	ECON_STATS stats;
	float slope;
	pos14_7f4c00 time;
} ECON_PACKET;

/* ADDRESS: GOLDTL 0x004fb390 */
/* ADDRESS: GOLDDE 0x004e70a0 */
void __cdecl gm_UpdateEconomyStats(void)
{
	ECON_STATS buf;
	ECON_PACKET pkt;

	gm_CollectOccupancyStats(&buf);
	memcpy(gm_CityStatsBuffer, &buf, 0x28);
	if (gm_CityPopulation == 0.0f) {
		gm_TargetCityPopulation = buf.f14;
		gm_CityPopulation = (float) (buf.f14 * 0.95);
	} else {
		gm_TargetCityPopulation = gm_TargetCityPopulation + (buf.f14 - gm_TargetCityPopulation) * 0.5f;
	}
	((ECON_STATS*) gm_CityStatsBuffer)->f14 = gm_TargetCityPopulation;
	((ECON_STATS*) gm_CityStatsBuffer)->f18 = gm_CityPopulation;
	g_99ec14 = (float) ((gm_TargetCityPopulation - gm_CityPopulation) * 0.0007336182331406322);
	*(pos14_7f4c00*) gm_LastCityPopTime = gm_GameTime;
	pkt.stats.f00 = ((ECON_STATS*) gm_CityStatsBuffer)->f00;
	pkt.stats.f04 = ((ECON_STATS*) gm_CityStatsBuffer)->f04;
	pkt.stats.f08 = ((ECON_STATS*) gm_CityStatsBuffer)->f08;
	pkt.stats.f0c = ((ECON_STATS*) gm_CityStatsBuffer)->f0c;
	pkt.stats.f10 = ((ECON_STATS*) gm_CityStatsBuffer)->f10;
	pkt.stats.f14 = gm_TargetCityPopulation;
	pkt.stats.f18 = gm_CityPopulation;
	pkt.stats.f1c = ((ECON_STATS*) gm_CityStatsBuffer)->f1c;
	pkt.stats.f20 = ((ECON_STATS*) gm_CityStatsBuffer)->f20;
	pkt.stats.f24 = ((ECON_STATS*) gm_CityStatsBuffer)->f24;
	pkt.slope = g_99ec14;
	pkt.time = gm_GameTime;
	cm_RequestUpdateEconomyStats(&pkt);
}
