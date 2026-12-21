/* SIZE 0x188 */
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLDDETL 0x0050ab10 */
/* ADDRESS: GOLDDE 0x0051c870 */
int ls_SaveWeatherAndSlots(int stream)
{
	int i;

	if (vfs_fwrite(&gm_HourlyWeatherSlots.snow_mode, 4, 1, (char*) stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 24; i++) {
		if (vfs_fwrite(&gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i], 4, 1, (char*) stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_HourlyWeatherSlots.samples.weather_variant_by_hour[i], 4, 1, (char*) stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_HourlyWeatherSlots.samples.wave_sine_samples[i], 4, 1, (char*) stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_HourlyWeatherSlots.samples.wave_cosine_samples[i], 4, 1, (char*) stream) <= 0) {
			return 0;
		}
	}
	if (ls_SaveWeatherState(stream) == 0) {
		return 0;
	}
	if (ls_SaveRenderSlots(stream) == 0) {
		return 0;
	}
	return 1;
}
