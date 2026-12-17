#include "Develop/DieGildeAddOn/game/game_timestamp.h"

typedef struct {
	float v[24];
} Vec24;

/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
} Col;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x108];
	int f108[4];
	int f118[4];
	char pad128[0x2f4 - 0x128];
} SkyFrame;

#if defined(REBREW_GOLD)
#define D3_CONTEXT_SLOT_SIZE 0x3e0
#else
#define D3_CONTEXT_SLOT_SIZE 0x3dc
#endif

/* SIZE D3_CONTEXT_SLOT_SIZE: 0x3e0 in GOLD, 0x3dc elsewhere */
typedef struct {
	char pad0[0x2c];
	int f2c;
	char pad30[D3_CONTEXT_SLOT_SIZE - 0x30];
} D3_CONTEXT_SLOT;

#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

extern char gm_TownTable[];
extern int gm_TownWeatherChance;
extern int gm_SnowProbability;
extern int d3_RainEffect;
extern int d3_SnowEffect;
extern int d3_SkyLayers[6];
extern int g_7e4468;
extern int g_7e446c;
extern int d3_LastDaylightTimelinePos;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_DaylightLampStage;
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern float d3_SkyLayer0ParamU;
extern float d3_SkyLayer0ParamV;
extern float d3_SkyLayer0ParamBlend;
extern float d3_SkyLayer1ParamU;
extern float d3_SkyLayer1ParamV;
extern float d3_SkyLayer1ParamBlend;
extern float d3_SkyLayer2ParamU;
extern float d3_SkyLayer2ParamV;
extern float d3_SkyLayer2ParamBlend;

void gm_PackGameTime(int*, char*);
unsigned short gm_RandomMod(int);
int rand(void);
float gm_RandomFloat01(void);
double sin(double);
double cos(double);
#pragma intrinsic(sin, cos)

int* d3_CreateSky(float, float, float);
int d3_CreateSkyLayer(int, int, int, Col, float, int, float, float);
void d3_SetSkyLayerScrollSpeed(int, int, float);
void d3_RemoveSkyLayer(int, int);
void gm_InitWeatherWave(int, int, Vec24*, Vec24*);
void d3_SelectSceneContext(int, int);
void d3_DestroyRain(int);
int* d3_CreateSnowEffect(int);
void d3_DestroySnowEffect(int);
void d3_SetSnowEffectOptions(int*, int, ...);
void d3_SetRainEffectOptions(int*, int, ...);

/* ADDRESS: GOLDTL 0x0052a3a0 */
/* ADDRESS: GOLDDETL 0x005135b0 */
void gm_UpdateWeatherAndSky(void* now, int flag)
{
	char buf[12];
	float step;
	float angle;
	int mode;
	int i;
	int maxv;
	int player;
	Col col;

	gm_PackGameTime(now, buf);
	mode = gm_QuerySeason(now);
	gm_TownWeatherChance = ((int*) (gm_TownTable + 0x108))[gm_ActiveTownIndex * 189 + mode];
	gm_SnowProbability = ((int*) (gm_TownTable + 0x118))[gm_ActiveTownIndex * 189 + mode];
	if (flag != 0) {
		if (mode == 3) {
			gm_HourlyWeatherSlots.snow_mode = (gm_RandomMod(100) < gm_TownWeatherChance / 2) + 1;
		}
		else {
			gm_HourlyWeatherSlots.snow_mode = 0;
		}
		for (i = 0; i < 24; i++) {
			gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] = 0;
		}
		for (i = 0; i < 24; i++) {
			if (gm_RandomMod(100) < gm_TownWeatherChance) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					gm_RandomMod(gm_TownWeatherChance * 10);
			}
			if (gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] > 700) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					(gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] & 1) + 999;
			}
			else if (gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] > 500) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					(gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] & 1) + 499;
			}
			else if (gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] > 250) {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] =
					(gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] & 1) + 149;
			}
			else {
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] = 0;
			}
			if (gm_HourlyWeatherSlots.snow_mode == 0 &&
				gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i] >= 999) {
				gm_HourlyWeatherSlots.samples.weather_variant_by_hour[i] = gm_RandomMod(3);
			}
			else {
				gm_HourlyWeatherSlots.samples.weather_variant_by_hour[i] = 0;
			}
		}
		angle = gm_RandomFloat01() * 6.2831853;
		step = rand() > 0x3fff ? -0.175f : 0.175f;
		for (i = 0; i < 24; i++) {
			((Vec24*) &gm_HourlyWeatherSlots.samples.wave_sine_samples)->v[i] = sin(angle);
			((Vec24*) &gm_HourlyWeatherSlots.samples.wave_cosine_samples)->v[i] = cos(angle);
			angle += gm_RandomFloat01() * step;
		}
	}
	gm_InitWeatherWave(
		mode,
		gm_GameTime.a,
		(Vec24*) &gm_HourlyWeatherSlots.samples.wave_sine_samples,
		(Vec24*) &gm_HourlyWeatherSlots.samples.wave_cosine_samples
	);
	g_7e4468 = 0;
	g_7e446c = 0;
	gm_HourlyWeatherSlots.applied_weather_hour = -1;
	maxv = 0;
	for (i = 0; i < 24; i++) {
		if (maxv <= gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i]) {
			maxv = gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour[i];
		}
	}
	if (gm_HourlyWeatherSlots.snow_mode != 0) {
		if (gm_HourlyWeatherSlots.snow_mode == 1) {
			if (d3_RainEffect != 0) {
				d3_DestroyRain(d3_RainEffect);
				d3_RainEffect = 0;
			}
		}
		else if (d3_RainEffect == 0) {
			d3_RainEffect = (int) d3_CreateRain(maxv);
		}
		if (d3_SnowEffect == 0) {
			d3_SnowEffect = (int) d3_CreateSnowEffect(maxv);
		}
		d3_SetSnowEffectOptions((int*) d3_SnowEffect, 2, 0, 0, 3, 0xff);
		d3_SetSnowEffectOptions((int*) d3_SnowEffect, 1, 0, 0);
	}
	else {
		if (d3_SnowEffect != 0) {
			d3_DestroySnowEffect(d3_SnowEffect);
			d3_SnowEffect = 0;
		}
		if (d3_RainEffect == 0) {
			d3_RainEffect = (int) d3_CreateRain(maxv);
		}
		d3_SetRainEffectOptions((int*) d3_RainEffect, 1, 0, 0);
	}
	if (d3_ActiveSky == 0) {
		d3_ActiveSky = (int) d3_CreateSky(-0.95f, -0.2f, 600.0f);
	}
	for (i = 0; i < 6; i++) {
		if (d3_SkyLayers[i] != 0) {
			d3_RemoveSkyLayer(d3_ActiveSky, d3_SkyLayers[i]);
			d3_SkyLayers[i] = 0;
		}
	}
	*(int*) &col = 0xff;
	col.b = 0;
	d3_SkyLayers[0] = d3_CreateSkyLayer(
		d3_ActiveSky,
		0,
		(int) "Sky_Schoen_01",
		col,
		d3_SkyLayer0ParamU,
		0,
		d3_SkyLayer0ParamV,
		d3_SkyLayer0ParamBlend
	);
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, d3_SkyLayers[0], 0);
	*(int*) &col = 0;
	col.b = 0;
	d3_SkyLayers[1] = d3_CreateSkyLayer(
		d3_ActiveSky,
		0,
		(int) "Sky_Schoen_02",
		col,
		d3_SkyLayer1ParamU,
		0,
		d3_SkyLayer1ParamV,
		d3_SkyLayer1ParamBlend
	);
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, d3_SkyLayers[1], 0);
	*(int*) &col = 0;
	col.b = 0;
	d3_SkyLayers[2] = d3_CreateSkyLayer(
		d3_ActiveSky,
		0,
		(int) "sky_dunkel_01",
		col,
		d3_SkyLayer2ParamU,
		0,
		d3_SkyLayer2ParamV,
		d3_SkyLayer2ParamBlend
	);
	d3_SetSkyLayerScrollSpeed(d3_ActiveSky, d3_SkyLayers[2], 0);
	player = d3_CurrentContextIndex;
	for (i = 0; i < 64; i++) {
		if (((D3_CONTEXT_SLOT*) d3_SceneContextSlots)[i].f2c != 0) {
			d3_SelectSceneContext(i, 1);
			d3_ApplySceneLightingPreset();
		}
	}
	d3_SelectSceneContext(player, 1);
	d3_LastDaylightTimelinePos = -100;
	d3_DaylightLampStage = 0;
	d3_UpdateDaylightPhase(now);
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7e43a8[400];
unsigned char _dpad_7e4540[364];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7e43ac[92];
unsigned char _dpad_7e440c[92];
unsigned char _dpad_7e4474[92];
unsigned char _dpad_7e44d4[92];
unsigned char _dpad_7e4558[340];
#endif
