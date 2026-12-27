/* clang-format off */
#include <math.h>
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* One value per hour of the day. */
typedef struct {
	float v[24];
} HOURLY_VALUES;
/* SIZE 0x60 */

/* The wind over the day: its direction, and a strength that swings around a base. */
typedef struct {
	int day;
	int hour;
	int minute;
	HOURLY_VALUES directionX;
	HOURLY_VALUES directionZ;
	float base[24];
	float swing[24];
	float speed[24];
	float phase;
} WEATHER_WAVE;
/* SIZE 0x1f0 */

WEATHER_WAVE gm_WeatherWave;

/* The wind and its greatest strength; defined in physics.c. */
extern float d3_DefaultParticleColor[4];
extern const float flt_60_0;

float d3_ClampNormalizeFloat(float x);
float gm_RandomFloat01(void);
int gm_GetElapsedMinutes(GAME_TIMESTAMP*, GAME_TIMESTAMP*);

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
void gm_InitWeatherWave(int mode, int day, HOURLY_VALUES* directionX, HOURLY_VALUES* directionZ)
{
	int i;

	gm_WeatherWave.day = day;
	gm_WeatherWave.hour = 6;
	gm_WeatherWave.minute = 0;
	gm_WeatherWave.directionX = *directionX;
	gm_WeatherWave.directionZ = *directionZ;
	for (i = 0; i < 24; i++) {
		directionX->v[i] *= -1.0f;
		directionZ->v[i] *= -1.0f;
	}
	switch (mode) {
	case 0:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.base[i] = gm_RandomFloat01() * flt_60_0 * 0.25f + 1.0f;
			gm_WeatherWave.swing[i] = gm_RandomFloat01() * flt_60_0 * 0.3f + 0.2f;
			gm_WeatherWave.speed[i] = (gm_RandomFloat01() + 5.0f) * 6.2831855f;
		}
		break;
	case 1:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.base[i] = gm_RandomFloat01() * flt_60_0 * 0.05f + 1.0f;
			gm_WeatherWave.swing[i] = gm_RandomFloat01() * flt_60_0 * 0.4f + 0.1f;
			gm_WeatherWave.speed[i] = (gm_RandomFloat01() + 3.0f) * 3.1415927f;
		}
		break;
	case 2:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.base[i] = gm_RandomFloat01() * flt_60_0 * 0.5f + 1.0f;
			gm_WeatherWave.swing[i] = gm_RandomFloat01() * flt_60_0 * 0.2f + 0.3f;
			gm_WeatherWave.speed[i] = (gm_RandomFloat01() + 5.0f) * 6.2831855f;
		}
		break;
	case 3:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.base[i] = gm_RandomFloat01() * flt_60_0 * 0.25f + 1.0f;
			gm_WeatherWave.swing[i] = gm_RandomFloat01() * flt_60_0 * 0.5f;
			gm_WeatherWave.speed[i] = (gm_RandomFloat01() + 3.0f) * 3.1415927f;
		}
		break;
	default:
		for (i = 0; i < 24; i++) {
			gm_WeatherWave.base[i] = gm_RandomFloat01() * flt_60_0 * 0.5f + 1.0f;
			gm_WeatherWave.swing[i] = gm_RandomFloat01() * flt_60_0 * 0.5f;
			gm_WeatherWave.speed[i] = (gm_RandomFloat01() + 2.0f) * 6.2831855f;
		}
		break;
	}
	gm_WeatherWave.phase = gm_RandomFloat01() * 6.2831855f;
	d3_DefaultParticleColor[0] = gm_WeatherWave.directionX.v[6];
	d3_DefaultParticleColor[1] = 0;
	d3_DefaultParticleColor[2] = gm_WeatherWave.directionZ.v[6];
	d3_DefaultParticleColor[3] = fabs(sin(gm_WeatherWave.phase) * gm_WeatherWave.swing[6]) + gm_WeatherWave.base[6];
}

/* ADDRESS: GOLDDETL 0x005c9dc0 */
/* ADDRESS: GOLDDE 0x005dbed0 */
void gm_UpdateWeatherWave(void)
{
	int elapsedMinutes;
	GAME_TIMESTAMP ts;
	float elapsedHours;
	int hour;

	ts.unit_0 = gm_WeatherWave.day;
	ts.hour = gm_WeatherWave.hour;
	ts.minute = gm_WeatherWave.minute;
	ts.second = 0;
	elapsedMinutes = gm_GetElapsedMinutes(&ts, ((GAME_TIMESTAMP*) &gm_ClockTimestampNow));
	elapsedHours = elapsedMinutes * (1.0f / 60.0f);
	if (!(elapsedHours < 0.0f)) {
		hour = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).hour;
		d3_DefaultParticleColor[1] = 0;
		gm_WeatherWave.phase += elapsedHours * gm_WeatherWave.speed[hour];
		d3_DefaultParticleColor[0] = gm_WeatherWave.directionX.v[hour];
		d3_DefaultParticleColor[2] = gm_WeatherWave.directionZ.v[hour];
		d3_DefaultParticleColor[3] =
			((float) sin(gm_WeatherWave.phase) + 1.0f) * gm_WeatherWave.swing[hour] * 0.5f + gm_WeatherWave.base[hour];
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
	if (vfs_fwrite(&gm_WeatherWave.directionX, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&gm_WeatherWave.directionZ, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_WeatherWave.base, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_WeatherWave.swing, 0x60, 1, (char*) saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(gm_WeatherWave.speed, 0x60, 1, (char*) saveStream) <= 0) {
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
	if (ls_ReadVfsDataChecked(&gm_WeatherWave.day, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_WeatherWave.hour, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_WeatherWave.minute, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_WeatherWave.directionX, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_WeatherWave.directionZ, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(gm_WeatherWave.base, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(gm_WeatherWave.swing, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(gm_WeatherWave.speed, 0x60, 1, stream) == 0) {
		return 0;
	}
	return ls_ReadVfsDataChecked(&gm_WeatherWave.phase, 4, 1, stream) != 0;
}
