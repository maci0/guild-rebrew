#include "celestial.h"

#include "light.h"
#include "sparks.h"

#include <math.h>

/* ---- The sun and the moon ---- */

#define RAYS 11
#define RAY_LENGTH 250
static Point tips[RAYS][2];
static u32 ray_inner, ray_outer;

static void place_rays(void)
{
	/* Long soft beams turn slowly around the sun. */
	int i;
	float r = RAY_LENGTH;
	u32 c = color_mix(HEX(0xfff0c0), HEX(0xffb070), clampf(town.now.night * 2, 0, 1));
	float power = (0.1f + 0.12f * clampf(town.now.night * 3, 0, 1)) * (1 - town.rain) * (1 - town.curtain);

	ray_inner = 0;
	if (town.moon || town.now.night > 0.75f || power < 0.01f) {
		return;
	}
	ray_inner = color_alpha(c, power * 2.4f);
	ray_outer = color_alpha(c, 0);
	for (i = 0; i < RAYS; i++) {
		/* The old gfx_move call rounded both x87 values to float before drawing. */
		volatile float a = town.seconds * 0.028f + (float) i * 2 * PI / RAYS;
		volatile float w = 0.07f + 0.05f * (float) sin(town.seconds * 0.31f + (float) i * 2.1f);

		tips[i][0].x = town.lamp_x + r * (float) cos(a - w);
		tips[i][0].y = town.lamp_y + r * (float) sin(a - w);
		tips[i][1].x = town.lamp_x + r * (float) cos(a + w);
		tips[i][1].y = town.lamp_y + r * (float) sin(a + w);
	}
}

void celestial_rays(Gfx* g)
{
	int i;
	float r = RAY_LENGTH;

	if (!ray_inner || !seen(g, town.lamp_x - r, town.lamp_y - r, 2 * r, 2 * r)) {
		return;
	}
	for (i = 0; i < RAYS; i++) {
		gfx_move(g, town.lamp_x, town.lamp_y);
		gfx_line(g, tips[i][0].x, tips[i][0].y);
		gfx_line(g, tips[i][1].x, tips[i][1].y);
	}
	gfx_fill_radial(g, town.lamp_x, town.lamp_y, r, ray_inner, ray_outer);
}

/* The gilded sun or the moon. */
void celestial_lamp(Gfx* g)
{
	int which = town.moon ? ART_MOON : ART_SUN;
	const ArtFrame* f = art_frame(which);
	Matrix keep = g->m;
	float s = town.moon ? 1 : 0.94f + 0.02f * (float) sin(town.seconds * 0.9f);

	gfx_translate(g, town.lamp_x, town.lamp_y);
	gfx_scale(g, s, s);
	/* Rain veils it. The sun sets for the fireworks. */
	g->alpha = (1 - 0.5f * town.rain) * (town.moon ? 1 : 1 - smooth(town.curtain));
	if (g->alpha > 0.004f) {
		gfx_picture(g, town.picture + which, f->x, f->y);
	}
	g->alpha = 1;
	g->m = keep;
}

/* ---- Stars ---- */

#define STARS 22
static struct {
	float x, y, radius, power;
} stars[STARS];
static int star_count;

static void place_stars(void)
{
	u32 state = 1400;
	int i;

	star_count = 0;
	if (town.now.night < 0.6f) {
		return;
	}
	for (i = 0; i < STARS; i++) {
		float x = rnd_float(&state, 636, SCENE_W);
		float y = rnd_float(&state, 8, 300);
		float a = (float) sin(town.seconds * rnd_float(&state, 0.6f, 1.9f) + (float) i * 2.4f);

		if (a > 0.1f && !(x > 716 && x < 1128 && y > 44 && y < 156)) {
			stars[star_count].x = x;
			stars[star_count].y = y;
			stars[star_count].radius = 4.6f * a + 1;
			stars[star_count].power = 0.8f * a * (town.now.night - 0.6f) * 2.5f * (1 - town.rain);
			star_count++;
		}
	}
}

void celestial_twinkle(Gfx* g)
{
	int i;
	for (i = 0; i < star_count; i++) {
		light_glow(g, stars[i].x, stars[i].y, stars[i].radius, HEX(0xdfe8ff), stars[i].power);
	}
}

static struct {
	float age; /* 0 to 1 while it falls, 0 when there is none */
	float next_in;
	Point at;
} falling_star;

void celestial_shooting_star(Gfx* g)
{
	float t = falling_star.age;
	float x;
	float y;
	float a;

	if (t <= 0 || t > 1 || town.now.night < 0.8f) {
		return;
	}
	x = falling_star.at.x + t * 170;
	y = falling_star.at.y + t * 62;
	a = (float) sin(t * PI);
	gfx_move(g, x - 60 * a, y - 22 * a);
	gfx_line(g, x, y);
	gfx_pen(g, 0.2f, 0.8f, 1.8f, color_alpha(HEX(0xfff6dc), 0.8f * a));
	light_glow(g, x, y, 7, HEX(0xfff0c8), 0.9f * a);
}

/* A star falls now and then. */
void celestial_step(float step)
{
	falling_star.age = falling_star.age > 0 ? falling_star.age + step * 1.25f : 0;
	if (falling_star.age > 1) {
		falling_star.age = 0;
	}
	falling_star.next_in -= step;
	if (falling_star.next_in < 0) {
		falling_star.next_in = roll(6, 17);
		falling_star.age = 0.01f;
		falling_star.at.x = roll(640, 1040);
		falling_star.at.y = roll(166, 236);
	}
}

/* ---- Clouds ---- */

typedef struct {
	short x, y; /* its middle */
	float size;
	float speed;
} Drift;

typedef struct {
	const Image* image;
	float x, y, sx, sy, alpha;
	Box bounds;
} Cloud;

static Cloud sky_clouds[ART_STORM - ART_CLOUD + 4];
static int cloud_count;

static void place_cloud(const Image* image, float x, float y, float sx, float sy, float alpha)
{
	Cloud* c = sky_clouds + cloud_count++;
	float w = (float) image->w * sy / 2;
	float h = (float) image->h * sy / 2;

	c->image = image;
	c->x = x;
	c->y = y;
	c->sx = sx;
	c->sy = sy;
	c->alpha = alpha;
	/* Mirroring changes only the sign of sx. Allow for picture rounding at both edges. */
	c->bounds = box_make(
		(int) (x * town.zoom - w) - 2,
		(int) (y * town.zoom - h) - 2,
		(int) (x * town.zoom + w) + 3,
		(int) (y * town.zoom + h) + 3
	);
}

static void place_clouds(void)
{
	static const Drift fair[ART_STORM - ART_CLOUD] = {
		{690, 268, 0.72f, 1.9f},
		{1010, 316, 0.80f, 1.3f},
		{1130, 214, 0.62f, 2.8f},
		{840, 338, 0.52f, 0.9f},
		{590, 226, 0.66f, 3.3f}
	};
	static const Drift storm[4] =
		{{760, 262, 1.0f, -1}, {1070, 268, 1.05f, 1}, {920, 232, 0.86f, 1}, {640, 284, 0.9f, -1}};
	float alpha = 1 - 0.68f * smooth(town.curtain);
	int i;

	cloud_count = 0;
	for (i = 0; i < ART_STORM - ART_CLOUD; i++) {
		const Image* im = town.picture + ART_CLOUD + i;
		float half = (float) im->w / town.zoom / 2;
		float w = half * fair[i].size;
		/* They cross the sky and come back from the left. */
		float x = 560 - w +
				  (float) fmod((float) fair[i].x - 560 + w + town.seconds * fair[i].speed, SCENE_W - 560 + 2 * w + 20);

		place_cloud(im, x, fair[i].y, fair[i].size, fair[i].size, alpha);
	}
	for (i = 0; i < 4 && town.rain > 0.01f; i++) {
		const Image* im = town.picture + ART_STORM + (i & 1);
		float away = (1 - smooth(town.rain)) * 90 * storm[i].speed;

		place_cloud(
			im,
			(float) storm[i].x + away + 7 * (float) sin(town.seconds * 0.2f + (float) i),
			(float) storm[i].y - 18 * (1 - town.rain),
			i > 1 ? -storm[i].size : storm[i].size,
			storm[i].size,
			clampf(town.rain * 1.3f, 0, 1)
		);
	}
}

void celestial_clouds(Gfx* g)
{
	Matrix keep = g->m;
	int i;

	for (i = 0; i < cloud_count; i++) {
		const Cloud* c = sky_clouds + i;
		const Image* im = c->image;
		Box b = box_cut(c->bounds, g->clip);

		if (box_empty(&b)) {
			continue;
		}
		g->alpha = c->alpha;
		gfx_translate(g, c->x, c->y);
		gfx_scale(g, c->sx, c->sy);
		gfx_picture(g, im, (float) -im->w / town.zoom / 2, (float) -im->h / town.zoom / 2);
		g->m = keep;
	}
	g->alpha = 1;
}

void celestial_ready(void)
{
	place_rays();
	place_stars();
	place_clouds();
}
