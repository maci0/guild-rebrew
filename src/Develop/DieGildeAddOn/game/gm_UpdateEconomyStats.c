#if defined(REBREW_GOLD)
/* clang-format off */
typedef struct {
    int   f0;
    int   f1;
    int   f2;
    int   f3;
    int   f4;
    float f5;
    float f6;
    int   f7;
    int   f8;
    int   f9;
} CityStats;

typedef struct {
    int   f0;
    int   f1;
    int   f2;
    int   f3;
    int   f4;
    float target;
    float population;
    int   f7;
    int   f8;
    int   f9;
    float rate;
    int   year;
    int   hour;
    int   slice;
    short tail;
} CityUpdate;

extern CityStats g_91b4c0;
extern float g_6f1b9c;
extern float g_6f1ba0;
extern float g_91aaf4;
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern short g_770aec;
extern int g_91b470;
extern int g_91b474;
extern int g_91b478;
extern short g_91b47c;

void __cdecl gm_CollectOccupancyStats(CityStats *stats);
void __cdecl cm_RequestUpdateEconomyStats(CityUpdate *update);
/* ADDRESS: GOLD 0x004f8ed0 */
void __cdecl gm_UpdateEconomyStats(void)
{
    CityUpdate update;
    CityStats occ;

    gm_CollectOccupancyStats(&occ);


    if (g_6f1b9c == 0.0f) {
        g_91b4c0 = occ;
        g_6f1ba0 = occ.f5;
        g_6f1b9c = occ.f5 * 0.95;
    } else {
        g_91b4c0 = occ;
        g_6f1ba0 = (occ.f5 - g_6f1ba0) * 0.5f + g_6f1ba0;
    }

    g_91b4c0.f5 = g_6f1ba0;
    g_91aaf4 = (g_6f1ba0 - g_6f1b9c) * 0.00073361823314063224;
    g_91b4c0.f6 = g_6f1b9c;

    g_91b470 = g_770ae0;
    g_91b474 = g_770ae4;
    g_91b478 = g_770ae8;
    g_91b47c = g_770aec;

    update.f0 = g_91b4c0.f0;
    update.f1 = g_91b4c0.f1;
    update.f2 = g_91b4c0.f2;
    update.f3 = g_91b4c0.f3;
    update.f4 = g_91b4c0.f4;
    update.target = g_6f1ba0;
    update.population = g_6f1b9c;
    update.f7 = g_91b4c0.f7;
    update.f8 = g_91b4c0.f8;
    update.f9 = g_91b4c0.f9;
    update.rate = g_91aaf4;
    update.year = g_770ae0;
    update.hour = g_770ae4;
    update.slice = g_770ae8;
    update.tail = g_770aec;

    cm_RequestUpdateEconomyStats(&update);
}
/* clang-format on */
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern float gm_CityPopulationSlope, gm_LastCityPopTime[];
void gm_CollectOccupancyStats(void*);
void* memcpy(void* dst, const void* src, unsigned int n);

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
/* ADDRESS: GOLDDETL 0x004e70a0 */
void gm_UpdateEconomyStats(void)
{
	ECON_STATS buf;
	ECON_PACKET pkt;
	float pop;

	gm_CollectOccupancyStats(&buf);
	/* Compare population before the buffer copy so MSVC can emit fld/fcomp, then
	   set up edi/esi/ecx for rep movsd, then fnstsw (native 0x4fb39f..0x4fb3c2).
	   Name the destination first so the inlined copy loads edi before ecx. */
	pop = gm_CityPopulation;
	*(ECON_STATS*) gm_CityStatsBuffer = buf;
	if (pop == 0.0f) {
		gm_TargetCityPopulation = buf.f14;
		gm_CityPopulation = (buf.f14 * 0.95);
	}
	else {
		gm_TargetCityPopulation = gm_TargetCityPopulation + (buf.f14 - gm_TargetCityPopulation) * 0.5f;
	}
	((ECON_STATS*) gm_CityStatsBuffer)->f14 = gm_TargetCityPopulation;
	((ECON_STATS*) gm_CityStatsBuffer)->f18 = gm_CityPopulation;
	gm_CityPopulationSlope = ((gm_TargetCityPopulation - gm_CityPopulation) * 0.0007336182331406322);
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
	pkt.slope = gm_CityPopulationSlope;
	pkt.time = gm_GameTime;
	cm_RequestUpdateEconomyStats(&pkt);
}
#endif
