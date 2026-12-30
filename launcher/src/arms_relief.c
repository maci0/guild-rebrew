/* The arms as an engraver cuts them into the matrix of a seal. */
#include "arms_shapes.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* How engravers show tinctures without color: dots for gold, upright lines for red, level lines for blue and so on. */
static int hatch(int tincture, float x, float y, float step)
{
	float a = 1e9f;
	float b;
	float width = step * 0.36f;

	switch (tincture) {
	case OR: {
		float u = (float) (below(y / step) & 1) * step / 2;
		float dx = (float) fmod(x + u + step * 64, step) - step / 2;
		float dy = (float) fmod(y + step * 64, step) - step / 2;

		a = (float) sqrt(dx * dx + dy * dy);
		width = step * 0.26f;
		break;
	}
	case ARGENT:
		return 0;
	case GULES:
		a = (float) fabs(fmod(x + step * 64, step) - step / 2);
		break;
	case AZURE:
		a = (float) fabs(fmod(y + step * 64, step) - step / 2);
		break;
	case VERT:
		a = (float) fabs(fmod((x - y) * 0.7071f + step * 128, step) - step / 2);
		break;
	case PURPURE:
		a = (float) fabs(fmod((x + y) * 0.7071f + step * 128, step) - step / 2);
		break;
	case SABLE:
		a = (float) fabs(fmod(x + step * 64, step) - step / 2);
		b = (float) fabs(fmod(y + step * 64, step) - step / 2);
		a = a < b ? a : b;
		break;
	}
	return (int) (clampf(width / 2 + 0.5f - a, 0, 1) * 255);
}

static void add_hatch(const u8* area, u8* line, int mw, int mh, int tincture, float step)
{
	int i;
	int j;

	for (j = 0; j < mh; j++) {
		for (i = 0; i < mw; i++) {
			if (area[j * mw + i] > 127) {
				line[j * mw + i] = (u8) hatch(tincture, (float) i, (float) j, step);
			}
		}
	}
}

void arms_relief(Gfx* g, const Arms* arms, float x, float y, float w, u8* high, u8* line, int mw, int mh)
{
	float h = w * SHIELD_TALL;
	float step = 3.4f * gfx_zoom(g);
	u8* area = (u8*) gfx_alloc((unsigned int) (mw * mh));
	u8* inside = (u8*) gfx_alloc((unsigned int) (mw * mh));
	Places p;
	int i;

	if (step < 3) {
		step = 3;
	}
	shield_path(g, x, y, w);
	gfx_mask(g, inside, mw, mh);
	add_hatch(inside, line, mw, mh, arms->tincture[0], step);
	if (arms->field != FIELD_PLAIN) {
		second_path(g, arms->field, x, y, w, h);
		gfx_mask(g, area, mw, mh);
		add_hatch(area, line, mw, mh, arms->tincture[1], step);
	}
	if (arms->extra == EXTRA_CHIEF) {
		memset(area, 0, (size_t) (mw * mh));
		gfx_rect(g, x, y, w, h * 0.27f);
		gfx_mask(g, area, mw, mh);
		add_hatch(area, line, mw, mh, arms->extra_tincture, step);
	}
	for (i = 0; i < mw * mh; i++) {
		if (inside[i] < 200) {
			line[i] = 0;
		}
	}
	shield_path(g, x, y, w);
	gfx_line(g, x, y);
	gfx_stroke_mask(g, w * 0.05f, high, mw, mh);
	if (arms->extra == EXTRA_BORDURE) {
		shield_path(g, x + w * 0.085f, y + w * 0.085f, w * 0.83f);
		gfx_line(g, x + w * 0.085f, y + w * 0.085f);
		gfx_stroke_mask(g, w * 0.03f, high, mw, mh);
	}
	else if (arms->extra == EXTRA_CHIEF) {
		gfx_rect(g, x, y + h * 0.27f, w, w * 0.035f);
		gfx_mask(g, high, mw, mh);
	}
	place_charges(arms, x, y, w, h, &p);
	memset(area, 0, (size_t) (mw * mh));
	for (i = 0; i < arms->count; i++) {
		charge_path(g, arms->charge, p.x[i], p.y[i], p.r * 1.12f);
		gfx_mask(g, high, mw, mh);
		charge_path(g, arms->charge, p.x[i], p.y[i], p.r * 1.3f);
		gfx_mask(g, area, mw, mh);
	}
	/* The hatching stops short of the charge, which would drown in it. */
	for (i = 0; i < mw * mh; i++) {
		if (area[i] > 40 || high[i] > 40) {
			line[i] = 0;
		}
	}
	free(area);
	free(inside);
}
