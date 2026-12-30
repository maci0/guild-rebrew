#include "daylight.h"

#include "town.h"

#include <math.h>
#include <string.h>

#define COUNT(a) ((int) (sizeof(a) / sizeof((a)[0])))

/* ---- The hours ---- */

static const Hour hours[] = {
	{0.0f, {HEX(0x0b1230), HEX(0x152149), HEX(0x25355f), HEX(0x3d4a74)}, HEX(0x26345c), HEX(0x3b4a7d), 1},
	{4.6f, {HEX(0x10183c), HEX(0x202c5a), HEX(0x3d416f), HEX(0x6f5a7c)}, HEX(0x35406b), HEX(0x46538a), 1},
	{6.3f, {HEX(0x3a4d86), HEX(0x8d7ba0), HEX(0xe3a08e), HEX(0xf8cf98)}, HEX(0xc79aa0), HEX(0xb398a8), 0.55f},
	{8.0f, {HEX(0x5d93bd), HEX(0x97bccb), HEX(0xd6dcc8), HEX(0xf6e3b6)}, HEX(0xc9d3cb), HEX(0xf3e2c8), 0},
	{12.0f, {HEX(0x4a8cbc), HEX(0x86b7cf), HEX(0xc2dcd9), HEX(0xf0ead0)}, HEX(0xc0d6d8), HEX(0xffffff), 0},
	{16.0f, {HEX(0x4d86b4), HEX(0x92b6c6), HEX(0xdcd8bd), HEX(0xf7dfa8)}, HEX(0xcfd0c0), HEX(0xfff0d2), 0},
	{18.2f, {HEX(0x3c4f85), HEX(0x97709a), HEX(0xe88c6a), HEX(0xfbc266)}, HEX(0xc98a80), HEX(0xc99a8c), 0.35f},
	{19.8f, {HEX(0x1c2652), HEX(0x3f3b6e), HEX(0x8f5577), HEX(0xd98062)}, HEX(0x5a4a74), HEX(0x6d6590), 0.85f},
	{21.5f, {HEX(0x0d1535), HEX(0x182450), HEX(0x2c3966), HEX(0x4d4f79)}, HEX(0x2b3862), HEX(0x40508a), 1},
	{24.0f, {HEX(0x0b1230), HEX(0x152149), HEX(0x25355f), HEX(0x3d4a74)}, HEX(0x26345c), HEX(0x3b4a7d), 1}
};

typedef struct {
	float hour;
	float glow[3];
	float band;
	u32 veil_high;
	u32 veil_low;
	float veil;
	float disc[3]; /* light on the gilded sun or moon */
} Air;

static const Air airs[] = {
	{0.0f, {0.24f, 0.30f, 0.52f}, 0.25f, HEX(0x1d2850), HEX(0x33416c), 0.55f, {0.95f, 1.35f, 3.4f}},
	{4.8f, {0.26f, 0.30f, 0.50f}, 0.40f, HEX(0x232d58), HEX(0x5a5078), 0.60f, {0.95f, 1.30f, 3.0f}},
	{5.4f, {0.80f, 0.42f, 0.34f}, 0.80f, HEX(0x4a4676), HEX(0xb4707c), 0.80f, {1.9f, 1.0f, 0.5f}},
	{6.3f, {1.00f, 0.58f, 0.30f}, 0.95f, HEX(0xa77e9c), HEX(0xffb27a), 0.90f, {2.3f, 1.5f, 0.8f}},
	{8.0f, {0.80f, 0.70f, 0.50f}, 0.45f, HEX(0xeaf0ea), HEX(0xfff2d4), 0.70f, {2.5f, 2.1f, 1.4f}},
	{12.0f, {0.62f, 0.62f, 0.56f}, 0.15f, HEX(0xf4f9fc), HEX(0xffffff), 0.62f, {2.6f, 2.4f, 1.8f}},
	{16.0f, {0.80f, 0.68f, 0.44f}, 0.45f, HEX(0xf6eede), HEX(0xffeec8), 0.70f, {2.6f, 2.1f, 1.3f}},
	{18.2f, {1.00f, 0.50f, 0.20f}, 1.00f, HEX(0xc0587c), HEX(0xff9a44), 0.95f, {2.4f, 1.2f, 0.45f}},
	{19.2f, {0.95f, 0.36f, 0.22f}, 0.90f, HEX(0x74406e), HEX(0xe8684a), 0.90f, {1.9f, 0.9f, 0.5f}},
	{19.8f, {0.36f, 0.26f, 0.42f}, 0.55f, HEX(0x40336a), HEX(0x96506c), 0.80f, {1.0f, 1.25f, 2.6f}},
	{21.5f, {0.24f, 0.30f, 0.52f}, 0.25f, HEX(0x1f2a54), HEX(0x3a4470), 0.55f, {0.95f, 1.35f, 3.4f}},
	{24.0f, {0.24f, 0.30f, 0.52f}, 0.25f, HEX(0x1d2850), HEX(0x33416c), 0.55f, {0.95f, 1.35f, 3.4f}}
};

typedef struct {
	float hour;
	float light[ART_LIGHTS][3];
	float lamps;
	float haze[3];
	float mist;
} Mood;

/* Linear colors by solar hour. The moon shines from behind the town, as it stands in the sky. */
static const Mood moods[] = {
	{0,
	 {{0.030f, 0.046f, 0.105f}, {0}, {0.010f, 0.016f, 0.034f}, {0.026f, 0.040f, 0.082f}, {0}, {0.16f, 0.23f, 0.42f}},
	 1.0f,
	 {0.020f, 0.032f, 0.080f},
	 0.8f},
	{4.8f,
	 {{0.036f, 0.050f, 0.110f}, {0}, {0.012f, 0.018f, 0.036f}, {0.022f, 0.034f, 0.070f}, {0}, {0.13f, 0.18f, 0.34f}},
	 1.0f,
	 {0.030f, 0.042f, 0.095f},
	 1.1f},
	{6.3f,
	 {{0.19f, 0.19f, 0.29f}, {1.25f, 0.58f, 0.27f}, {0}, {0}, {0}, {1.10f, 0.55f, 0.28f}},
	 0.55f,
	 {0.52f, 0.31f, 0.29f},
	 1.5f},
	{8.0f,
	 {{0.27f, 0.31f, 0.41f}, {1.15f, 0.84f, 0.52f}, {0.40f, 0.33f, 0.24f}, {0}, {0}, {0.35f, 0.26f, 0.16f}},
	 0,
	 {0.52f, 0.55f, 0.54f},
	 1.0f},
	{12.0f,
	 {{0.29f, 0.35f, 0.46f}, {0}, {0.98f, 0.89f, 0.72f}, {0.26f, 0.23f, 0.18f}, {0}, {0.12f, 0.11f, 0.09f}},
	 0,
	 {0.42f, 0.57f, 0.70f},
	 0.75f},
	{16.0f,
	 {{0.28f, 0.32f, 0.41f},
	  {0},
	  {0.10f, 0.09f, 0.07f},
	  {1.06f, 0.88f, 0.60f},
	  {0.28f, 0.21f, 0.13f},
	  {0.16f, 0.13f, 0.08f}},
	 0,
	 {0.52f, 0.54f, 0.50f},
	 0.85f},
	{18.2f,
	 {{0.20f, 0.18f, 0.30f}, {0}, {0}, {0.10f, 0.06f, 0.03f}, {1.40f, 0.60f, 0.24f}, {1.25f, 0.50f, 0.20f}},
	 0.45f,
	 {0.58f, 0.27f, 0.20f},
	 1.3f},
	{19.0f,
	 {{0.15f, 0.12f, 0.24f}, {0}, {0}, {0.05f, 0.04f, 0.05f}, {0.80f, 0.27f, 0.14f}, {1.10f, 0.34f, 0.20f}},
	 0.75f,
	 {0.42f, 0.16f, 0.17f},
	 1.4f},
	{19.8f,
	 {{0.10f, 0.10f, 0.21f}, {0}, {0}, {0.03f, 0.03f, 0.06f}, {0.10f, 0.05f, 0.05f}, {0.34f, 0.17f, 0.24f}},
	 0.95f,
	 {0.12f, 0.08f, 0.16f},
	 1.2f},
	{21.5f,
	 {{0.036f, 0.052f, 0.118f}, {0}, {0.010f, 0.016f, 0.034f}, {0.026f, 0.040f, 0.082f}, {0}, {0.17f, 0.23f, 0.42f}},
	 1.0f,
	 {0.026f, 0.036f, 0.090f},
	 0.8f},
	{24.0f,
	 {{0.030f, 0.046f, 0.105f}, {0}, {0.010f, 0.016f, 0.034f}, {0.026f, 0.040f, 0.082f}, {0}, {0.16f, 0.23f, 0.42f}},
	 1.0f,
	 {0.020f, 0.032f, 0.080f},
	 0.8f}
};

/* ---- Between the hours ---- */

/* Days are short in winter: stretch the hours around noon. */
static float solar(float hour, int season)
{
	static const float dawn[4] = {6.3f, 5.2f, 6.6f, 7.8f};
	static const float dusk[4] = {18.6f, 20.4f, 18.0f, 16.6f};
	float a = dawn[season];
	float b = dusk[season];

	if (hour < a) {
		return hour * 6.3f / a;
	}
	if (hour < b) {
		return 6.3f + (hour - a) * (18.2f - 6.3f) / (b - a);
	}
	return 18.2f + (hour - b) * (24 - 18.2f) / (24 - b);
}

void colors_at(Hour* out, float hour)
{
	int i = 0;
	int k;
	float t;

	while (hours[i + 1].hour < hour && i + 2 < COUNT(hours)) {
		i++;
	}
	t = clampf((hour - hours[i].hour) / (hours[i + 1].hour - hours[i].hour), 0, 1);
	out->hour = hour;
	for (k = 0; k < 4; k++) {
		out->sky[k] = color_mix(hours[i].sky[k], hours[i + 1].sky[k], t);
	}
	out->haze = color_mix(hours[i].haze, hours[i + 1].haze, t);
	out->light = color_mix(hours[i].light, hours[i + 1].light, t);
	out->night = hours[i].night + (hours[i + 1].night - hours[i].night) * t;
}

void light_at(ArtLight* out, float hour)
{
	const Mood* a = moods;
	float t;
	int i;
	int k;

	while (a[1].hour < hour && a + 2 < moods + COUNT(moods)) {
		a++;
	}
	t = clampf((hour - a[0].hour) / (a[1].hour - a[0].hour), 0, 1);
	for (k = 0; k < 3; k++) {
		for (i = 0; i < ART_LIGHTS; i++) {
			out->light[i][k] = a[0].light[i][k] + (a[1].light[i][k] - a[0].light[i][k]) * t;
		}
		out->haze[k] = a[0].haze[k] + (a[1].haze[k] - a[0].haze[k]) * t;
	}
	out->flat = 0;
	out->lamps = a[0].lamps + (a[1].lamps - a[0].lamps) * t;
	out->mist = a[0].mist + (a[1].mist - a[0].mist) * t;
}

static void air_at(Air* out, float hour)
{
	const Air* a = airs;
	float t;
	int k;

	while (a[1].hour < hour && a + 2 < airs + COUNT(airs)) {
		a++;
	}
	t = clampf((hour - a[0].hour) / (a[1].hour - a[0].hour), 0, 1);
	*out = a[0];
	for (k = 0; k < 3; k++) {
		out->glow[k] += (a[1].glow[k] - a[0].glow[k]) * t;
		out->disc[k] += (a[1].disc[k] - a[0].disc[k]) * t;
	}
	out->band += (a[1].band - a[0].band) * t;
	out->veil += (a[1].veil - a[0].veil) * t;
	out->veil_high = color_mix(a[0].veil_high, a[1].veil_high, t);
	out->veil_low = color_mix(a[0].veil_low, a[1].veil_low, t);
}

/* Sun and moon hurry past the spires of the church, so they are rarely behind them. */
static float light_x(float t)
{
	if (t < 0.3f) {
		return 704 + t / 0.3f * 122;
	}
	if (t < 0.42f) {
		return 826 + (t - 0.3f) / 0.12f * 228;
	}
	return 1054 + (t - 0.42f) / 0.58f * 96;
}

static void place_light(float h)
{
	float t;

	town.moon = h < 5.4f || h > 19.2f;
	if (town.moon) {
		t = (h > 12 ? h - 19.2f : h + 24 - 19.2f) / 10.2f;
		town.lamp_y = 262 - 40 * (float) sin(t * PI);
	}
	else {
		t = (h - 5.4f) / 13.8f;
		town.lamp_y = 424 - 214 * (float) sin(clampf(t * 1.04f - 0.02f, 0, 1) * PI);
	}
	town.lamp_x = light_x(t);
	if (town.moon) {
		/* It climbs over the two spires, so that no cross hides its face. */
		town.lamp_y -= 32 * smooth(clampf(1 - (float) fabs(town.lamp_x - 900) / 58, 0, 1));
		town.lamp_y -= 38 * smooth(clampf(1 - (float) fabs(town.lamp_x - 963) / 58, 0, 1));
	}
}

/* ---- Materials ---- */

u32 lit(u32 base, float distance, float shade)
{
	u32 c = color_mul(base, town.now.light);

	if (shade > 0) {
		c = color_mix(c, HEX(0x180f1c), shade);
	}
	else if (shade < 0) {
		c = color_mix(c, color_mul(HEX(0xfff6dc), town.now.light), -shade);
	}
	return color_mix(c, town.now.haze, distance);
}

u32 ink(float distance)
{
	return color_mix(color_mix(INK, HEX(0x0a0c1c), town.now.night * 0.7f), town.now.haze, distance * 0.9f);
}

u32 cloth_light(void)
{
	return color_mix(town.now.light, HEX(0xffffff), 0.14f);
}

/* ---- This moment ---- */

/* People, flags and boats darken with the town and flare up with a burst. */
static void light_people(float hour)
{
	Hour* now = &town.now;
	float flash = town.flash[0] + town.flash[1] + town.flash[2];

	colors_at(now, hour);
	now->light = color_mix(now->light, hours[0].light, town.dim);
	now->light = color_mix(now->light, HEX(0x5d6878), 0.4f * town.rain * (1 - now->night));
	now->light = color_mix(now->light, HEX(0xffffff), clampf(flash * 0.3f, 0, 0.6f));
	now->haze = color_mix(now->haze, hours[0].haze, town.dim);
}

static void light_town(ArtLight* light, float hour)
{
	ArtLight dark;
	float storm = town.rain;
	int i;
	int k;

	light_at(light, hour);
	light_at(&dark, 23);
	for (k = 0; k < 3; k++) {
		for (i = 0; i < ART_LIGHTS; i++) {
			float* c = &light->light[i][k];

			*c += (dark.light[i][k] * 1.2f - *c) * town.dim;
			*c *= i == ART_SKY ? 1 - 0.3f * storm : 1 - 0.85f * storm;
		}
		light->haze[k] += (dark.haze[k] - light->haze[k]) * town.dim;
		light->haze[k] *= 1 - 0.35f * storm;
		light->light[ART_SKY][k] += 0.55f * town.flash[k];
		light->light[ART_BEHIND][k] += 1.9f * town.flash[k];
	}
	light->lamps += (1 - light->lamps) * (town.dim > storm * 0.4f ? town.dim : storm * 0.4f);
	light->mist += 1.4f * storm;
	light->grey = 0.62f * (town.dim > town.now.night ? town.dim : town.now.night);
}

static void light_disc(ArtLight* light, const Air* air)
{
	int k;

	memset(light, 0, sizeof(*light));
	for (k = 0; k < 3; k++) {
		light->light[ART_SKY][k] = air->disc[k] / 1.2f * (1 - 0.6f * town.dim) * (1 - 0.7f * town.rain);
	}
}

/* Clouds are whiter than anything below them, and light passes through them. */
static void light_clouds(ArtLight* light)
{
	float day = (1 - town.now.night) * (1 - 0.7f * town.rain);
	int i;
	int k;

	for (k = 0; k < 3; k++) {
		for (i = 0; i < ART_LIGHTS; i++) {
			light->light[i][k] *= 1 + 0.65f * day;
		}
		light->light[ART_SKY][k] += light->haze[k] * 0.40f * day + light->light[ART_BEHIND][k] * 0.12f;
	}
}

/* Thunderclouds keep the light out: lead gray below, a pale rim above, and white inside at a flash. */
static void light_storm(ArtLight* light)
{
	static const float lead[3] = {0.34f, 0.40f, 0.52f};
	int k;

	for (k = 0; k < 3; k++) {
		light->light[ART_SKY][k] =
			light->light[ART_SKY][k] * (1 - (1 - lead[k]) * town.rain * (1 - town.now.night)) + 0.7f * town.flash[k];
		light->light[ART_BEHIND][k] += 1.2f * town.flash[k];
	}
}

static void look_of_sky(Sky* sky, const Air* air)
{
	float storm = town.rain;
	int i;
	int k;

	for (i = 0; i < 4; i++) {
		sky->stops[i] = color_mix(town.now.sky[i], HEX(0x3d4757), storm * 0.62f * (1 - town.now.night));
		/* For the fireworks night falls early. */
		sky->stops[i] = color_mix(sky->stops[i], hours[0].sky[i], clampf(town.dim * 1.2f, 0, 1));
	}
	sky->x = town.lamp_x + MARGIN;
	sky->y = town.lamp_y;
	for (k = 0; k < 3; k++) {
		sky->glow[k] = air->glow[k] * (1 - 0.8f * storm) * (1 - 0.9f * town.dim);
		sky->flash[k] = clampf(0.5f * town.flash[k], 0, 0.8f);
	}
	sky->band = air->band;
	sky->veil_high = air->veil_high;
	sky->veil_low = air->veil_low;
	sky->veil = air->veil * (1 - 0.7f * town.dim);
	sky->stars = clampf(((town.dim > town.now.night ? town.dim : town.now.night) - 0.4f) / 0.6f, 0, 1) * (1 - storm);
	sky->dim = 0;
}

int set_daylight(Sky* sky)
{
	ArtLight light;
	Air air;
	float hour = solar(town.hour, town.season);
	int changed;

	light_people(hour);
	place_light(hour);
	air_at(&air, hour);
	light_disc(&light, &air);
	changed = art_light(SET_DISC, &light);
	light_town(&light, hour);
	changed |= art_light(SET_TOWN, &light);
	light_clouds(&light);
	changed |= art_light(SET_CLOUD, &light);
	light_storm(&light);
	changed |= art_light(SET_STORM, &light);
	look_of_sky(sky, &air);
	return changed;
}
