#include "scene.h"

#include "effects.h"
#include "life.h"
#include "town.h"

#include <math.h>

void scene_paint(float zoom, float hour, int season)
{
	sc.season = season;
	sc.zoom = zoom;
	town_paint(hour);
}

void scene_title(const Image* title, float x, float y)
{
	sc.title = title;
	sc.title_at.x = x;
	sc.title_at.y = y;
}

void scene_bells(void)
{
	life_doves();
}

void scene_clock(int hour, int minute)
{
	sc.clock_hour = hour;
	sc.clock_minute = minute;
}

void scene_step(float step, const Point* mouse)
{
	static const float depth[LAYERS] = {0, 2.2f, 4.6f, 8.6f};
	static Point last;
	float lean = mouse ? clampf((mouse->x - 600) / 600, -1, 1) : 0.25f * (float) sin(sc.seconds * 0.13f);
	int i;

	sc.seconds += step;
	for (i = 1; i < LAYERS; i++) {
		sc.off[i] += (-lean * depth[i] - sc.off[i]) * clampf(step * 4, 0, 1);
	}
	if (mouse && step > 0) {
		float way = (float) fabs(mouse->x - last.x) + (float) fabs(mouse->y - last.y);

		/* A finger drawn through the river leaves a wake. */
		if (scene_at(mouse->x, mouse->y) == ON_WATER && way > 1) {
			int n = (int) clampf(way / 7, 1, 9);

			for (i = 0; i < n; i++) {
				float t = (float) (i + 1) / (float) n;

				fx_touch(last.x + (mouse->x - last.x) * t, last.y + (mouse->y - last.y) * t, 0.8f);
			}
		}
		last = *mouse;
	}
	life_stir(step);
	fx_step(step);
}

static void layer(Gfx* g, int i)
{
	static const float top[LAYERS] = {0, 250, 176, 320};
	Box b = g->clip;
	int y = (int) (top[i] * sc.zoom);

	if (b.y0 < y) {
		b.y0 = y;
	}
	image_blend(g->im, sc.layer + i, (int) floor((sc.off[i] - MARGIN) * sc.zoom + 0.5f), 0, &b, 1);
}

void scene_live(Gfx* g, const Arms* arms)
{
	layer(g, LAYER_SKY);
	fx_sky(g);
	layer(g, LAYER_HILLS);
	life_hills(g);
	layer(g, LAYER_BACK);
	life_back(g);
	layer(g, LAYER_FRONT);
	life_front(g, arms);
	fx_mist(g);
	fx_water(g);
	life_river(g, arms);
	life_bank(g, sc.seconds);
	fx_weather(g);
}

int scene_at(float x, float y)
{
	float dx = x - sc.lamp_x;
	float dy = y - sc.lamp_y;

	if (dx * dx + dy * dy < 46 * 46) {
		return ON_LIGHT;
	}
	if (x < 640) {
		return ON_NOTHING;
	}
	if (y > WATER_Y + 3) {
		return ON_WATER;
	}
	if (x > 878 && x < 992 && y > 190 && y < 400) {
		return ON_CHURCH;
	}
	return y > 176 && y < 330 ? ON_CLOUD : ON_NOTHING;
}

void scene_click(float x, float y)
{
	switch (scene_at(x, y)) {
	case ON_CLOUD:
		fx_shower();
		break;
	case ON_CHURCH:
		life_doves();
		break;
	case ON_WATER:
		fx_splash(x, y);
		break;
	default:
		break;
	}
}

void scene_celebrate(const Arms* arms, float seconds)
{
	life_doves();
	fx_fireworks(arms, seconds);
}

float scene_gloom(void)
{
	float night = clampf(sc.now.night * 1.1f, 0, 1);
	float dark = sc.dim > sc.rain * 0.3f ? sc.dim : sc.rain * 0.3f;

	return night > dark ? night : dark;
}

float scene_flash(void)
{
	return fx_flash();
}

void scene_free(void)
{
	int i;

	for (i = 0; i < LAYERS; i++) {
		image_free(sc.layer + i);
	}
	for (i = 0; i < CLOUDS; i++) {
		image_free(&sc.cloud[i].im);
	}
	for (i = 0; i < STORMS; i++) {
		image_free(&sc.storm[i].im);
	}
	life_free();
}
