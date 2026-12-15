#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x18c */
struct s_7e43a8 {
	int weather_effect_strength_by_hour[24];
	int weather_variant_by_hour[24];
	int pad[2];
	int wave_sine_samples[24];
	int wave_cosine_samples[24];
	int e;
};

#include "Develop/client_types.h"
extern Tabs_7e43a8 gm_HourlyWeatherSlots;

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLDDE 0x0050e880 */
int ls_LoadTabAndWeatherState(void* stream)
{
	int hourIndex;

	if (ls_ReadVfsDataChecked(&(*(struct s_7e43a8*) &gm_HourlyWeatherSlots).e, 4, 1, stream) == 0) {
		return 0;
	}
	for (hourIndex = 0; hourIndex < 24; hourIndex++) {
		if (ls_ReadVfsDataChecked(
				&(*(struct s_7e43a8*) &gm_HourlyWeatherSlots).weather_effect_strength_by_hour[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&(*(struct s_7e43a8*) &gm_HourlyWeatherSlots).weather_variant_by_hour[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&(*(struct s_7e43a8*) &gm_HourlyWeatherSlots).wave_sine_samples[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(
				&(*(struct s_7e43a8*) &gm_HourlyWeatherSlots).wave_cosine_samples[hourIndex],
				4,
				1,
				stream
			) == 0) {
			return 0;
		}
	}
	if (ls_SaveVersion >= 0x10050 && ls_LoadWeatherState(stream) != 0 &&
		ls_LoadRenderSlots(stream, ls_SaveVersion) != 0) {
		return 1;
	}
	return 0;
}
