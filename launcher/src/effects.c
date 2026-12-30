#include "effects.h"

#include "aurora.h"
#include "celestial.h"
#include "fireworks.h"
#include "heavens.h"
#include "light.h"
#include "river.h"
#include "sparks.h"
#include "weather.h"

#include <math.h>

void effects_ready(int width)
{
	sparks_ready();
	celestial_ready();
	aurora_ready(width);
	weather_ready();
	river_ready(width);
}

/* The name of the game hangs behind the clouds, in dark or in light ink. */
static void draw_title(Gfx* g)
{
	float ink = scene_ink();
	int x = (int) (town.title_at.x * town.zoom);
	int y = (int) (town.title_at.y * town.zoom);

	if (ink < 1) {
		image_blend(g->im, town.title, x, y, &g->clip, 1);
	}
	if (ink > 0) {
		image_blend(g->im, town.title + 1, x, y, &g->clip, ink);
	}
}

void effects_sky(Gfx* g)
{
	aurora_draw(g);
	celestial_twinkle(g);
	celestial_rays(g);
	weather_rainbow(g);
	celestial_lamp(g);
	celestial_shooting_star(g);
	heavens_draw(g);
	if (town.title) {
		draw_title(g);
	}
	celestial_clouds(g);
	weather_lightning(g);
	if (burst_light.power > 0.02f) {
		light_glow(g, burst_light.at.x, burst_light.at.y, 190, burst_light.color, 0.34f * burst_light.power);
	}
	sparks_draw(g, SPARK_SKY_LAYER);
}

void effects_mist(Gfx* g)
{
	weather_fog(g, 500, WATER_Y);
}

void effects_weather(Gfx* g)
{
	sparks_draw(g, SPARK_RAIN_LAYER);
	weather_draw(g);
}

float effects_flash(void)
{
	return burst_light.power > bolt_light * 0.8f ? burst_light.power : bolt_light * 0.8f;
}

/* Bursts and bolts light the walls, too. Lightning flickers, fire does not. */
static void flash_town(void)
{
	static const float white[3] = {0.80f, 0.86f, 1.15f};
	int i;

	for (i = 0; i < 3; i++) {
		float c = (float) (burst_light.color >> (16 - 8 * i) & 255) / 255;

		town.flash[i] = c * c * burst_light.power * burst_light.power * 0.75f +
						white[i] * bolt_light * bolt_light * (0.65f + 0.35f * (float) sin(bolt_light * 40));
	}
}

void effects_step(float step)
{
	sparks_step(step);
	burst_light.power = toward(burst_light.power, 0, step * 2.2f);
	bolt_light = toward(bolt_light, 0, step * 3.4f);
	flash_town();
	fireworks_step(step);
	weather_step(step);
	river_step(step);
	celestial_step(step);
}
