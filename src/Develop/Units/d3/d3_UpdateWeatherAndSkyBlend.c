#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>

/* Sky/time-of-day blend body: seeds the active slot from g_7f4c04, drives the
 * two host objects 0x7e453c/0x7e4538, then selects a sky texture class by the
 * slot limit and pushes the blended positions to the scene object 0x6b89c0. */

extern int gm_GameTimeHour;
extern int d3_RainEffect;
extern int d3_SnowEffect;
extern int gm_HourlyWeatherSlots[0x18];
extern float g_7e4470[];
extern float g_7e44d0[];
extern unsigned char* d3_SkyLayers;
extern unsigned char* d3_WeatherSkyLayer;
extern unsigned char* d3_CloudSkyLayer;
extern int d3_ActiveSky;

struct gm_WeatherState_t {
	int slots[0x18];
	int b[0x18];
	int pad[2];
	float c[0x18];
	float d[0x18];
	int x;
	int hour;
	int rain;
	int snow;
};
extern struct gm_WeatherState_t gm_WeatherState;
#define W_HOUR gm_WeatherState.hour
#define W_RAIN gm_WeatherState.rain
#define W_SNOW gm_WeatherState.snow
#define W_SLOTS gm_WeatherState.slots

unsigned short gm_RandomMod(int);
void d3_SetSnowEffectOptions(int* effect, int optionCount, ...);
void d3_SetRainEffectOptions(int* rainEffect, int optionCount, ...);
void d3_SetSkyLayerTransition(void*, void*, unsigned char, float);
void d3_SetSkyLayerScrollSpeed(void*, void*, float);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x51e570: addresses read from its body (D18) */
#define ADDR_6A2600 0x64cb38
#define ADDR_6A2730 0x64cc68
#define ADDR_6A2818 0x64cd50
#define SKY_STATE 0x2a
#elif defined(REBREW_GOLD)
#define ADDR_6A2600 0x6238b0
#define ADDR_6A2730 0x6239e0
#define ADDR_6A2818 0x623ac8
#define SKY_STATE 0x26
#else
#define SKY_STATE 0x2a
#define ADDR_6A2600 0x6a2600
#define ADDR_6A2730 0x6a2730
#define ADDR_6A2818 0x6a2818
#endif
/* ADDRESS: GOLDTL 0x00536bb0 */
/* ADDRESS: GOLD 0x005301d0 */
/* ADDRESS: GOLDDE 0x0051e570 */
void d3_UpdateWeatherAndSkyBlend(void)
{
	float f1;
	float f2;
	float f;
	int lim;
	int i;
	char* name;

	W_HOUR = gm_GameTimeHour & 0xffff;
	if (W_SNOW != 0) {
		d3_SetSnowEffectOptions(W_SNOW, 1, 1, W_SLOTS[W_HOUR], 1000);
	}
	if (W_RAIN != 0) {
		if (W_SNOW != 0) {
			if (W_SLOTS[W_HOUR] & 1) {
				d3_SetRainEffectOptions(W_RAIN, 1, 1, W_SLOTS[W_HOUR] / 5, 1000);
			}
			else {
				d3_SetRainEffectOptions(W_RAIN, 1, 1, 0, 1000);
			}
		}
		else {
			d3_SetRainEffectOptions(W_RAIN, 1, 1, W_SLOTS[W_HOUR], 1000);
		}
	}
	f1 = gm_WeatherState.c[W_HOUR];
	f2 = gm_WeatherState.d[W_HOUR];
	lim = W_SLOTS[(W_HOUR + 0x17) % 0x18];
	if (lim <= W_SLOTS[W_HOUR]) {
		lim = W_SLOTS[W_HOUR];
	}
	if (lim <= W_SLOTS[(W_HOUR + 1) % 0x18]) {
		lim = W_SLOTS[(W_HOUR + 1) % 0x18];
	}
	if (W_SNOW != 0) {
		d3_SetSnowEffectOptions(
			W_SNOW,
			1,
			2,
			(int) ((double) -f1 * (double) lim * 2.0),
			(int) ((double) -f2 * (double) lim * 2.0),
			1000
		);
	}
	if (W_RAIN != 0) {
		d3_SetRainEffectOptions(
			W_RAIN,
			1,
			2,
			(int) ((double) -f1 * (double) lim * 0.5),
			(int) ((double) -f2 * (double) lim * 0.5),
			1000
		);
	}
	if (d3_ActiveSky == 0) {
		return;
	}
	f = (sqrt(f1 * f1 + f2 * f2) * (lim + 0x96) * 0.125);

	if (d3_WeatherSkyLayer[SKY_STATE] == 0) {
		if (lim < 0x32) {
			i = (unsigned int) gm_RandomMod(4);
			if (strcmpi(*(char**) (d3_WeatherSkyLayer + 0x1c), (char*) (ADDR_6A2600 + i * 0x4c)) == 0) {
				i++;
			}
			name = (char*) (ADDR_6A2600 + i * 0x4c);
		}
		else if (lim < 0x96) {
			i = (unsigned int) gm_RandomMod(3);
			if (strcmpi(*(char**) (d3_WeatherSkyLayer + 0x1c), (char*) (ADDR_6A2730 + i * 0x4c)) == 0) {
				i++;
			}
			name = (char*) (ADDR_6A2730 + i * 0x4c);
		}
		else {
			i = (unsigned int) gm_RandomMod(2);
			if (strcmpi(*(char**) (d3_WeatherSkyLayer + 0x1c), (char*) (ADDR_6A2818 + i * 0x4c)) == 0) {
				i++;
			}
			name = (char*) (ADDR_6A2818 + i * 0x4c);
		}
		d3_SetSkyLayerTexture(d3_WeatherSkyLayer, name);
		*(int*) d3_WeatherSkyLayer = *(int*) (name + 0x40);
		((int*) d3_WeatherSkyLayer)[6] = *(int*) (name + 0x44);
		((int*) d3_WeatherSkyLayer)[5] = *(int*) (name + 0x48);
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_WeatherSkyLayer, 0xff, 1500.0f);
	}
	if (d3_WeatherSkyLayer[SKY_STATE] == 0xff) {
		if (lim < 0x32) {
			i = (unsigned int) gm_RandomMod(4);
			if (strcmpi(*(char**) (d3_SkyLayers + 0x1c), (char*) (ADDR_6A2600 + i * 0x4c)) == 0) {
				i++;
			}
			name = (char*) (ADDR_6A2600 + i * 0x4c);
		}
		else if (lim < 0x96) {
			i = (unsigned int) gm_RandomMod(3);
			if (strcmpi(*(char**) (d3_SkyLayers + 0x1c), (char*) (ADDR_6A2730 + i * 0x4c)) == 0) {
				i++;
			}
			name = (char*) (ADDR_6A2730 + i * 0x4c);
		}
		else {
			i = (unsigned int) gm_RandomMod(2);
			if (strcmpi(*(char**) (d3_SkyLayers + 0x1c), (char*) (ADDR_6A2818 + i * 0x4c)) == 0) {
				i++;
			}
			name = (char*) (ADDR_6A2818 + i * 0x4c);
		}
		d3_SetSkyLayerTexture(d3_SkyLayers, name);
		*(int*) d3_SkyLayers = *(int*) (name + 0x40);
		((int*) d3_SkyLayers)[6] = *(int*) (name + 0x44);
		((int*) d3_SkyLayers)[5] = *(int*) (name + 0x48);
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_WeatherSkyLayer, 0, 1500.0f);
	}
	d3_SetSkyLayerScrollSpeed((void*) d3_ActiveSky, d3_SkyLayers, (f * 0.75));
	d3_SetSkyLayerScrollSpeed((void*) d3_ActiveSky, d3_WeatherSkyLayer, f);
	if (lim == 0) {
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_CloudSkyLayer, 0, 2500.0f);
	}
	else {
		d3_SetSkyLayerTransition((void*) d3_ActiveSky, d3_CloudSkyLayer, ((lim << 6) / 1000 + 0x60), 1000.0f);
	}
	d3_SetSkyLayerScrollSpeed((void*) d3_ActiveSky, d3_CloudSkyLayer, (f * 1.5));
}
