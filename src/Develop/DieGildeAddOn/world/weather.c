/* clang-format off */
#include <math.h>
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* One value per hour of the day. */
typedef struct {
	float stundenwerte[24];
} HOURLY_VALUES;
/* SIZE 0x60 */

/* Hourly wind direction, baseline strength, amplitude and phase phasengeschwindigkeit. */
typedef struct {
	int day;
	int hour;
	int minute;
	HOURLY_VALUES richtung_x;
	HOURLY_VALUES richtung_z;
	float grundstaerke[24];
	float staerke_amplitude[24];
	float phasengeschwindigkeit[24];
	float phase;
} WEATHER_WAVE;
/* SIZE 0x1f0 */

WEATHER_WAVE gm_WeatherWave;

/* Strength limit from physics.c. */
extern const float flt_60_0;

float d3_ClampNormalizeFloat(float x);
float gm_RandomFloat01(void);
int gm_time_DeltaTime(GAME_TIMESTAMP*, GAME_TIMESTAMP*);

/* ADDRESS: GOLDTL 0x005e8850 */
/* ADDRESS: GOLD 0x005dbd60 */
/* ADDRESS: GOLDDE 0x005dbc10 */
/* ADDRESS: GOLDDETL 0x005c9b00 */
void* d3_GetDefaultParticleColor(void)
{
	return d3_DefaultParticleColor;
}

/* ADDRESS: GOLD 0x005dbd70 */
/* ADDRESS: GOLDDE 0x005dbc20 */
/* ADDRESS: GOLDDETL 0x005c9b10 */
float gm_GetNormalizedWeatherStrength(void)
{
	return d3_ClampNormalizeFloat(d3_DefaultParticleColor[3]);
}

/* ADDRESS: GOLDDETL 0x005c9b20 */
/* ADDRESS: GOLDDE 0x005dbc30 */
void gm_InitWeatherWave(int mode, int day, HOURLY_VALUES* richtung_x, HOURLY_VALUES* richtung_z)
{
	int i;

	gm_WeatherWave.day = day;
	gm_WeatherWave.hour = 6;
	gm_WeatherWave.minute = 0;
	gm_WeatherWave.richtung_x = *richtung_x;
	gm_WeatherWave.richtung_z = *richtung_z;
	for (i = 0; i < 24; i++) {
		richtung_x->stundenwerte[i] *= -1.0f;
		richtung_z->stundenwerte[i] *= -1.0f;
	}
	switch (mode) {
	case 0:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.grundstaerke[i] = gm_RandomFloat01() * flt_60_0 * 0.25f + 1.0f;
			gm_WeatherWave.staerke_amplitude[i] = gm_RandomFloat01() * flt_60_0 * 0.3f + 0.2f;
			gm_WeatherWave.phasengeschwindigkeit[i] = (gm_RandomFloat01() + 5.0f) * 6.2831855f;
		}
		break;
	case 1:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.grundstaerke[i] = gm_RandomFloat01() * flt_60_0 * 0.05f + 1.0f;
			gm_WeatherWave.staerke_amplitude[i] = gm_RandomFloat01() * flt_60_0 * 0.4f + 0.1f;
			gm_WeatherWave.phasengeschwindigkeit[i] = (gm_RandomFloat01() + 3.0f) * 3.1415927f;
		}
		break;
	case 2:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.grundstaerke[i] = gm_RandomFloat01() * flt_60_0 * 0.5f + 1.0f;
			gm_WeatherWave.staerke_amplitude[i] = gm_RandomFloat01() * flt_60_0 * 0.2f + 0.3f;
			gm_WeatherWave.phasengeschwindigkeit[i] = (gm_RandomFloat01() + 5.0f) * 6.2831855f;
		}
		break;
	case 3:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.grundstaerke[i] = gm_RandomFloat01() * flt_60_0 * 0.25f + 1.0f;
			gm_WeatherWave.staerke_amplitude[i] = gm_RandomFloat01() * flt_60_0 * 0.5f;
			gm_WeatherWave.phasengeschwindigkeit[i] = (gm_RandomFloat01() + 3.0f) * 3.1415927f;
		}
		break;
	default:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.grundstaerke[i] = gm_RandomFloat01() * flt_60_0 * 0.5f + 1.0f;
			gm_WeatherWave.staerke_amplitude[i] = gm_RandomFloat01() * flt_60_0 * 0.5f;
			gm_WeatherWave.phasengeschwindigkeit[i] = (gm_RandomFloat01() + 2.0f) * 6.2831855f;
		}
		break;
	}
	gm_WeatherWave.phase = gm_RandomFloat01() * 6.2831855f;
	d3_DefaultParticleColor[0] = gm_WeatherWave.richtung_x.stundenwerte[6];
	d3_DefaultParticleColor[1] = 0;
	d3_DefaultParticleColor[2] = gm_WeatherWave.richtung_z.stundenwerte[6];
	d3_DefaultParticleColor[3] =
		fabs(sin(gm_WeatherWave.phase) * gm_WeatherWave.staerke_amplitude[6]) + gm_WeatherWave.grundstaerke[6];
}

/* ADDRESS: GOLDDETL 0x005c9dc0 */
/* ADDRESS: GOLDDE 0x005dbed0 */
void gm_UpdateWeatherWave(void)
{
	int elapsedMinutes;
	GAME_TIMESTAMP previousTime;
	float elapsedHours;
	int hour;

	previousTime.unit_0 = gm_WeatherWave.day;
	previousTime.hour = gm_WeatherWave.hour;
	previousTime.minute = gm_WeatherWave.minute;
	previousTime.second = 0;
	elapsedMinutes = gm_time_DeltaTime(&previousTime, ((GAME_TIMESTAMP*) &gm_ClockTimestampNow));
	elapsedHours = elapsedMinutes * (1.0f / 60.0f);
	if (!(elapsedHours < 0.0f)) {
		hour = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).hour;
		d3_DefaultParticleColor[1] = 0;
		gm_WeatherWave.phase += elapsedHours * gm_WeatherWave.phasengeschwindigkeit[hour];
		d3_DefaultParticleColor[0] = gm_WeatherWave.richtung_x.stundenwerte[hour];
		d3_DefaultParticleColor[2] = gm_WeatherWave.richtung_z.stundenwerte[hour];
		d3_DefaultParticleColor[3] =
			((float) sin(gm_WeatherWave.phase) + 1.0f) * gm_WeatherWave.staerke_amplitude[hour] * 0.5f +
			gm_WeatherWave.grundstaerke[hour];
		gm_WeatherWave.day = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).unit_0;
		gm_WeatherWave.hour = hour;
		gm_WeatherWave.minute = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).minute;
	}
}

/* ADDRESS: GOLDDETL 0x005c9eb0 */
/* ADDRESS: GOLDDE 0x005dbfc0 */
int ls_SaveWeatherState(int saveStream)
{
	if (vfs_fwrite(&gm_WeatherWave.day, 4, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_WeatherWave.hour, 4, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_WeatherWave.minute, 4, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_WeatherWave.richtung_x, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_WeatherWave.richtung_z, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_WeatherWave.grundstaerke, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_WeatherWave.staerke_amplitude, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_WeatherWave.phasengeschwindigkeit, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	return vfs_fwrite(&gm_WeatherWave.phase, 4, 1, (char*) saveStream) > 0;
}

/* ADDRESS: GOLD 0x005dc210 */
/* ADDRESS: GOLDTL 0x005e8d00 */
/* ADDRESS: GOLDDETL 0x005c9fb0 */
/* ADDRESS: GOLDDE 0x005dc0c0 */
int ls_LoadWeatherState(void* stream)
{
	if (ls_memread(&gm_WeatherWave.day, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_memread(&gm_WeatherWave.hour, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_memread(&gm_WeatherWave.minute, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_memread(&gm_WeatherWave.richtung_x, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_memread(&gm_WeatherWave.richtung_z, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_memread(gm_WeatherWave.grundstaerke, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_memread(gm_WeatherWave.staerke_amplitude, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_memread(gm_WeatherWave.phasengeschwindigkeit, 0x60, 1, stream) == 0) {
		return 0;
	}
	return ls_memread(&gm_WeatherWave.phase, 4, 1, stream) != 0;
}
