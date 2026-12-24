#include "Develop/DieGildeAddOn/game/hourly_weather.h"
/* clang-format off */
extern unsigned short gm_GameTimeHour;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d3_LastStormHour;
extern int d3snd_ThunderSampleBank;
extern float d3snd_AmbientVolumeScale;

void d3_RenderRainLines();
void d3_RenderSnowLines();
unsigned short gm_RandomMod(int);
int sb_PlayVoice(int, char*, int, int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/sonnenstrahlen.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0051ea40 */
/* ADDRESS: GOLDDE 0x00530670 */
void d3_UpdateLightningAndThunder(void)
{
	if (gm_HourlyWeatherSlots.rain_effect != 0) {
		d3_RenderRainLines(gm_HourlyWeatherSlots.rain_effect);
	}
	if (gm_HourlyWeatherSlots.snow_effect != 0) {
		d3_RenderSnowLines(gm_HourlyWeatherSlots.snow_effect);
	}
	if (gm_HourlyWeatherSlots.samples.weather_variant_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour)] != 0) {
		if (gm_RandomMod(300) == 0 ||
			(gm_HourlyWeatherSlots.samples.weather_variant_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour)] == 3 &&
			 gm_RandomMod(100) == 0)) {
			gm_HourlyWeatherSlots.samples.lightning_times[0] = gm_GameTicks;
			gm_HourlyWeatherSlots.samples.lightning_times[1] = gm_RandomMod(8) + 8;
			sb_PlayVoice(d3snd_ThunderSampleBank, "DonnerMittel_s", 1, 0x3f, (127.0f * d3snd_AmbientVolumeScale), 0, 0);
		}
	}
	if (d3_CurrentContextIndex == 0) {
		if ((unsigned short) (*(int*) &gm_GameTimeHour) >= 0xb && (unsigned short) (*(int*) &gm_GameTimeHour) <= 0x11 &&
			gm_HourlyWeatherSlots.samples
					.weather_effect_strength_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour) - 1] != 0 &&
			gm_HourlyWeatherSlots.samples
					.weather_effect_strength_by_hour[(unsigned short) (*(int*) &gm_GameTimeHour)] == 0 &&
			gm_GameTimeMinute > 0x1e) {
			if (gm_RandomMod(0x80) > 0x60 && (*(int*) &SonnenstrahlenObjekt) == 0) {
				CreateSonnenstrahlen();
			}
			d3_LastStormHour = (unsigned short) (*(int*) &gm_GameTimeHour);
		}
		if (d3_LastStormHour != -1 && (unsigned short) (*(int*) &gm_GameTimeHour) > d3_LastStormHour &&
			gm_GameTimeMinute > 0x1e) {
			if ((*(int*) &SonnenstrahlenObjekt) != 0) {
				StopSonnenstrahlen(SonnenstrahlenObjekt, 1);
			}
			d3_LastStormHour = -1;
		}
	}
}
