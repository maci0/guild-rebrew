/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#pragma pack(push, 2)
typedef struct {
	int a;
	unsigned short b;
	short b2;
	int c;
	short d;
} Blob14;
/* SIZE 0xe */
#pragma pack(pop)

extern Blob14 gm_LastCityPopTime;
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern float gm_CityPopulationSlope;
extern float flt_0_0;

int gm_GetElapsedMinutes(Blob14* a, Blob14* b);

/* ADDRESS: GOLDDETL 0x004e7dd0 */
void gm_StepCityPopulation(void)
{
	int r;
	double lim;

	r = gm_GetElapsedMinutes(&gm_LastCityPopTime, &(*(Blob14*) &gm_GameTime));
	if (r == 0) {
		gm_LastCityPopTime = (*(Blob14*) &gm_GameTime);
		return;
	}
	if (gm_TargetCityPopulation != flt_0_0 && (*(Blob14*) &gm_GameTime).b > 6 && (*(Blob14*) &gm_GameTime).b < 0x15) {
		gm_CityPopulation += r * gm_CityPopulationSlope;
		lim = gm_TargetCityPopulation * 0.25;
		if (gm_CityPopulation < lim) {
			gm_CityPopulation = lim;
		}
		gm_LastCityPopTime = (*(Blob14*) &gm_GameTime);
	}
}
unsigned char _dpad_99f590[80];
