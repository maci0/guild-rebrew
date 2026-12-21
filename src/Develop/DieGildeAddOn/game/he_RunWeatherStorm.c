/* SIZE 0x188 */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
extern unsigned short gm_GameTimeHour;

char* gm_StartFilteredEntitySearch(int, ...);
unsigned short gm_RandomMod(int n);
void gm_AdjustGebaeudeCondition(char* o, int delta);
void he_FreeAction(char* p);

/* ADDRESS: GOLDDETL 0x00553a20 */
/* ADDRESS: GOLDDE 0x00565410 */
void he_RunWeatherStorm(char* p)
{
	int i;
	char* e;
	int d;

	switch (((HE_ACTION_RECORD*) p)->action_state) {
	case 0:
		for (i = ((*(int*) &gm_GameTimeHour) & 0xffff) + 1; i < ((*(int*) &gm_GameTimeHour) & 0xffff) + 4; i++) {
			gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] = 1000;
			gm_HourlyWeatherSlots.samples.weather_variant_by_hour[i] = 3;
		}
		((HE_ACTION_RECORD*) p)->f_56.s16 = ((*(int*) &gm_GameTimeHour) + 2);
		((HE_ACTION_RECORD*) p)->f_58 = 0;
		((HE_ACTION_RECORD*) p)->action_state += 1;
		return;
	case 1:
		if ((p[0x78] & 2) != 0 && p[0xec] != 0) {
			for (i = 0; i < 16; i++) {
				if (((int*) (p + 0xac))[i] != -1) {
					e = gm_StartFilteredEntitySearch(1, 1, ((int*) (p + 0xac))[i]);
					if (e != 0) {
						d = gm_RandomMod(5) + 5;
						gm_AdjustGebaeudeCondition(e, -d);
					}
				}
			}
			p[0xec] = 0;
		}
		he_FreeAction(p);
		return;
	case -1:
	case -2:
		he_FreeAction(p);
		return;
	}
}
