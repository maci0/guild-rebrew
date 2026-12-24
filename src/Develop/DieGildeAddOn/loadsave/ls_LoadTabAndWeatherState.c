#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x00520620 */
/* ADDRESS: GOLDTL 0x005255b0 */
/* ADDRESS: GOLDDETL 0x0050e880 */
/* ADDRESS: GOLDDE 0x005205f0 */
int ls_LoadTabAndWeatherState(void* stream)
{
	int hourIndex;

	if (ls_ReadVfsDataChecked(&gm_HourlyWeatherSlots.snow_mode, 4, 1, stream) == 0) {
		return 0;
	}
	for (hourIndex = 0; hourIndex < 24; hourIndex++) {
		if (ls_ReadVfsDataChecked(
				&gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&gm_HourlyWeatherSlots.samples.weather_variant_by_hour[hourIndex], 4, 1, stream) ==
			0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&gm_HourlyWeatherSlots.samples.wave_sine_samples[hourIndex], 4, 1, stream) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&gm_HourlyWeatherSlots.samples.wave_cosine_samples[hourIndex], 4, 1, stream) == 0) {
			return 0;
		}
	}
	if (ls_FileVersion >= 0x10050 && ls_LoadWeatherState(stream) != 0 &&
		ls_LoadRenderSlots(stream, ls_FileVersion) != 0) {
		return 1;
	}
	return 0;
}
