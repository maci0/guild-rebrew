/* SIZE 0x188 */
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/client_types.h"
typedef Tabs_7e43a8 Tabs;

extern int gm_SnowMode;
extern Tabs_7e43a8 gm_HourlyWeatherSlots;

/* ADDRESS: GOLDDE 0x0050ab10 */
int ls_SaveWeatherAndSlots(int stream)
{
	int i;

	if (vfs_fwrite(&gm_SnowMode, 4, 1, (char*) stream) <= 0) {
		return 0;
	}
	for (i = 0; i < 24; i++) {
		if (vfs_fwrite(&gm_HourlyWeatherSlots.weather_effect_strength_by_hour[i], 4, 1, (char*) stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_HourlyWeatherSlots.weather_variant_by_hour[i], 4, 1, (char*) stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_HourlyWeatherSlots.wave_sine_samples[i], 4, 1, (char*) stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&gm_HourlyWeatherSlots.wave_cosine_samples[i], 4, 1, (char*) stream) <= 0) {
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
