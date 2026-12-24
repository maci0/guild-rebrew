#ifndef HOURLY_WEATHER_H
#define HOURLY_WEATHER_H

#include "Develop/client_types.h"

typedef struct GM_HOURLY_WEATHER_SLOTS {
	int snow_probability;
	Tabs_7e43a8 samples;
	int snow_mode;
	int applied_weather_hour;
	int rain_effect;
	int snow_effect;
} GM_HOURLY_WEATHER_SLOTS;

extern GM_HOURLY_WEATHER_SLOTS gm_HourlyWeatherSlots;

#endif
