/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */
/* SIZE 0xe */

/* SIZE 0x1f0 */
typedef struct {
	int a;
	int b;
	int c;
	float t0[24];
	float t1[24];
	float t2[24];
	float t3[24];
	float t4[24];
	float phase;
} Weather;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern int gm_WeatherWave;
extern int g_6ad62c;
extern float d3_DefaultParticleColor;
extern float g_6ad630;
extern float g_6ad634;

double sin(double);
#pragma intrinsic(sin)
int gm_GetElapsedMinutes(GAME_TIMESTAMP*, GAME_TIMESTAMP*);

/* ADDRESS: GOLDDETL 0x005c9dc0 */
/* ADDRESS: GOLDDE 0x005dbed0 */
void gm_UpdateWeatherWave(void)
{
	int elapsedMinutes;
	GAME_TIMESTAMP ts;
	float elapsedHours;
	int hour;

	ts.unit_0 = (*(Weather*) &gm_WeatherWave).a;
	ts.hour = (*(Weather*) &gm_WeatherWave).b;
	ts.minute = (*(Weather*) &gm_WeatherWave).c;
	ts.second = 0;
	elapsedMinutes = gm_GetElapsedMinutes(&ts, &(*(GAME_TIMESTAMP*) &gm_GameTime));
	elapsedHours = elapsedMinutes * (1.0f / 60.0f);
	if (!(elapsedHours < 0.0f)) {
		hour = (*(GAME_TIMESTAMP*) &gm_GameTime).hour;
		g_6ad62c = 0;
		(*(Weather*) &gm_WeatherWave).phase += elapsedHours * (*(Weather*) &gm_WeatherWave).t4[hour];
		d3_DefaultParticleColor = (*(Weather*) &gm_WeatherWave).t0[hour];
		g_6ad630 = (*(Weather*) &gm_WeatherWave).t1[hour];
		g_6ad634 =
			((float) sin((*(Weather*) &gm_WeatherWave).phase) + 1.0f) * (*(Weather*) &gm_WeatherWave).t3[hour] * 0.5f +
			(*(Weather*) &gm_WeatherWave).t2[hour];
		(*(Weather*) &gm_WeatherWave).a = (*(GAME_TIMESTAMP*) &gm_GameTime).unit_0;
		(*(Weather*) &gm_WeatherWave).b = hour;
		(*(Weather*) &gm_WeatherWave).c = (*(GAME_TIMESTAMP*) &gm_GameTime).minute;
	}
}
