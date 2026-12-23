/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#include "Develop/DieGildeAddOn/game/hourly_weather.h"
/* ADDRESS: GOLD 0x00555510 */
/* ADDRESS: GOLDTL 0x0055d6e0 */
/* ADDRESS: GOLDDETL 0x005438f0 */
/* ADDRESS: GOLDDE 0x005552c0 */
void he_ApplyTransportSpeedModifiers(char* a, char* b)
{
	char* d;

	d = *(char**) (b + 0x3b);
	if (((int*) gm_HourlyWeatherSlots.snow_effect) != 0 && *((int*) gm_HourlyWeatherSlots.snow_effect) > 0x64) {
		*(float*) (d + 0x1a0) = (*(float*) (a + 0xc0) * 0.7);
	}
	else if (((int*) gm_HourlyWeatherSlots.rain_effect) != 0 && *((int*) gm_HourlyWeatherSlots.rain_effect) > 0xc8) {
		*(float*) (d + 0x1a0) = (*(float*) (a + 0xc0) * 0.8);
	}
	else {
		*(float*) (d + 0x1a0) = *(float*) (a + 0xc0);
	}
	if (a[0xf1] == 2) {
		*(float*) (d + 0x1a0) = (*(float*) (d + 0x1a0) * 0.8);
	}
}
