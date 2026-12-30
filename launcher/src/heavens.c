#include "heavens.h"

#include "black_hole.h"
#include "dragon.h"
#include "light.h"
#include "scene.h"
#include "sound.h"

#include <math.h>

#define COMET_X 737.0f
#define COMET_Y 236.0f
#define COMET_LEFT 628.0f
#define COMET_TOP 44.0f
#define COMET_LENGTH 186.0f

static struct {
	Image picture;
	float zoom;  /* of the picture */
	float crown; /* seconds that the crown still shines */
} comet;

/* Paints the comet once for each size: a straight blue tail of gas and a wide bent one of dust. */
static void paint_comet(void)
{
	static const float gas[3] = {0.36f, 0.66f, 1};
	static const float dust[3] = {1, 0.84f, 0.62f};
	float ax = -0.42f;
	float ay = -0.9075f;
	int x;
	int y;
	int i;

	comet.zoom = town.zoom;
	if (!image_new(&comet.picture, (int) (136 * town.zoom), (int) (216 * town.zoom))) {
		return;
	}
	for (y = 0; y < comet.picture.h; y++) {
		for (x = 0; x < comet.picture.w; x++) {
			float dx = COMET_LEFT + ((float) x + 0.5f) / town.zoom - COMET_X;
			float dy = COMET_TOP + ((float) y + 0.5f) / town.zoom - COMET_Y;
			float s = (dx * ax + dy * ay) / COMET_LENGTH;
			float c = dx * -ay + dy * ax; /* to the right of the axis */
			float r = (float) sqrt(dx * dx + dy * dy);
			float blue = 0;
			float gold = 0;
			float white = (float) exp(-r * r / 9) + 0.5f * (float) exp(-r / 7);
			float most = 0;
			float v[3];

			if (s > -0.02f && s < 1) {
				float at = s < 0 ? 0 : s;
				float w = 2 + at * 10;
				float d = c / w;
				float fade = (1 - at) * smooth(clampf((s + 0.02f) * 30, 0, 1));

				blue = (float) exp(-d * d) * fade * (0.5f + 0.7f * noise2(d * 3.2f + 40, at * 2.2f, 61));
				w = 3 + at * 27;
				d = (c - at * at * 34) / w;
				/* The dust has a sharp edge toward the gas and a soft one behind. */
				d *= d < 0 ? 1.7f : 0.92f;
				gold = (float) exp(-d * d) * fade * fade * (0.62f + 0.6f * noise2(d * 5.5f + 80, at * 3.4f - d, 62));
			}
			for (i = 0; i < 3; i++) {
				v[i] = clampf(0.5f * blue * gas[i] + 0.6f * gold * dust[i] + white * (0.7f + 0.3f * gas[i]), 0, 1);
				most = v[i] > most ? v[i] : most;
			}
			most *= 255;
			comet.picture.px[y * comet.picture.w + x] = (u32) (int) most << 24 | (u32) (int) (v[0] * 255) << 16 |
														(u32) (int) (v[1] * 255) << 8 | (u32) (int) (v[2] * 255);
		}
	}
}

void heavens_ready(void)
{
	if (comet.zoom != town.zoom) {
		paint_comet();
	}
}

static float comet_light(void)
{
	if (town.season == WINTER || !comet.picture.px) {
		return 0;
	}
	return clampf((town.now.night - 0.7f) * 3.4f, 0, 1) * (1 - town.rain) * (1 - hole_pull());
}

static void draw_comet(Gfx* g)
{
	float power = comet_light();

	if (power < 0.02f || !seen(g, COMET_LEFT, COMET_TOP, 136, 216)) {
		return;
	}
	power *= 0.93f + 0.07f * (float) sin(town.seconds * 0.9f);
	image_blend(g->im, &comet.picture, (int) (COMET_LEFT * town.zoom), (int) (COMET_TOP * town.zoom), &g->clip, power);
}

/* Seven sparks fly out of the comet and stitch a crown in the sky. */
static void draw_crown(Gfx* g)
{
	static const Point crown[] = {{786, 225}, {774, 183}, {800, 202}, {819, 168}, {838, 202}, {864, 183}, {852, 225}};
	float age = 4 - comet.crown;
	float fade = clampf(comet.crown, 0, 1) * comet_light();
	int i;

	if (fade <= 0 || !seen(g, 716, 132, 170, 126)) {
		return;
	}
	for (i = 0; i < 7; i++) {
		float t = age - i * 0.11f;
		float f = smooth(clampf(t * 1.6f, 0, 1));
		float x = COMET_X + (crown[i].x - COMET_X) * f;
		float y = COMET_Y + (crown[i].y - COMET_Y) * f - 96 * f * (1 - f);
		float shine = fade * (0.8f + 0.2f * (float) sin(7 * t));

		if (t <= 0) {
			break;
		}
		if (i && f > 0.8f) {
			gfx_move(g, crown[i - 1].x, crown[i - 1].y);
			gfx_line(g, x, y);
			if (i == 6) {
				gfx_line(g, crown[0].x, crown[0].y);
			}
			gfx_stroke(g, 1, color_alpha(HEX(0xffce75), fade * (f - 0.8f) * 3));
		}
		light_glow(g, x, y, i == 3 ? 16.0f : 10.0f, HEX(0xffb441), shine);
		gfx_move(g, x - 3, y);
		gfx_line(g, x + 3, y);
		gfx_move(g, x, y - 5);
		gfx_line(g, x, y + 5);
		gfx_stroke(g, 1.3f, color_alpha(HEX(0xfff9db), shine));
	}
}

int heavens_at(float x, float y)
{
	if (hole_pull() > 0) {
		return ON_NOTHING;
	}
	if (dragon_at(x, y)) {
		return ON_DRAGON;
	}
	if (fabs(x - COMET_X) < 17 && fabs(y - COMET_Y) < 17 && comet_light() >= 0.02f) {
		return ON_COMET;
	}
	return ON_NOTHING;
}

void heavens_click(int what, float x)
{
	if (what == ON_DRAGON) {
		dragon_tease(x);
	}
	else if (what == ON_COMET) {
		comet.crown = 4;
		sound_play(SOUND_STAR, 0.6f, sound_pan(x));
	}
}

void heavens_draw(Gfx* g)
{
	draw_comet(g);
	if (comet.crown > 0) {
		draw_crown(g);
	}
	dragon_draw(g);
}

int heavens_step(float step)
{
	if (comet.crown > 0) {
		comet.crown -= step;
	}
	dragon_step(step);
	return hole_step(step);
}

void heavens_free(void)
{
	image_free(&comet.picture);
	comet.zoom = 0;
	comet.crown = 0;
	dragon_free();
	hole_free();
}
