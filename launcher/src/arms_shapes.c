#include "arms_shapes.h"

#include <math.h>

/* ---- Charges, one unit high to each side of the origin ---- */

/* A clockwise bar between two points. */
static void bar(Gfx* g, float x0, float y0, float x1, float y1, float w)
{
	float dx = x1 - x0;
	float dy = y1 - y0;
	float n = (float) sqrt(dx * dx + dy * dy);

	if (n <= 0) {
		return;
	}
	dx *= w / 2 / n;
	dy *= w / 2 / n;
	gfx_move(g, x0 + dy, y0 - dx);
	gfx_line(g, x1 + dy, y1 - dx);
	gfx_line(g, x1 - dy, y1 + dx);
	gfx_line(g, x0 - dy, y0 + dx);
}

static void hole_rect(Gfx* g, float x, float y, float w, float h)
{
	gfx_move(g, x, y);
	gfx_line(g, x, y + h);
	gfx_line(g, x + w, y + h);
	gfx_line(g, x + w, y);
}

static void key(Gfx* g)
{
	gfx_ellipse(g, -0.24f, -0.6f, 0.2f, 0.2f);
	gfx_ellipse(g, 0.24f, -0.6f, 0.2f, 0.2f);
	gfx_ellipse(g, 0, -0.8f, 0.2f, 0.2f);
	gfx_rect(g, -0.2f, -0.72f, 0.4f, 0.36f);
	gfx_hole(g, 0, -0.62f, 0.13f, 0.13f);
	gfx_rect(g, -0.2f, -0.38f, 0.4f, 0.12f);
	gfx_rect(g, -0.095f, -0.28f, 0.19f, 1.26f);
	gfx_rect(g, 0.09f, 0.4f, 0.4f, 0.2f);
	gfx_rect(g, 0.09f, 0.74f, 0.4f, 0.2f);
	gfx_rect(g, 0.33f, 0.4f, 0.16f, 0.54f);
}

static void hammer(Gfx* g)
{
	static const float head[] = {
		-0.78f,
		-0.6f,
		-0.34f,
		-0.86f,
		0.5f,
		-0.86f,
		0.5f,
		-0.92f,
		0.7f,
		-0.92f,
		0.7f,
		-0.3f,
		0.5f,
		-0.3f,
		0.5f,
		-0.36f,
		-0.34f,
		-0.36f
	};

	gfx_poly(g, head, 9);
	gfx_move(g, -0.1f, -0.4f);
	gfx_line(g, 0.1f, -0.4f);
	gfx_line(g, 0.14f, 0.98f);
	gfx_line(g, -0.14f, 0.98f);
}

static void anvil(Gfx* g)
{
	gfx_move(g, -1, -0.5f);
	gfx_line(g, -0.4f, -0.5f);
	gfx_line(g, -0.4f, -0.6f);
	gfx_line(g, 0.86f, -0.6f);
	gfx_line(g, 0.86f, -0.24f);
	gfx_quad(g, 0.3f, -0.16f, 0.28f, 0.2f);
	gfx_quad(g, 0.32f, 0.44f, 0.66f, 0.5f);
	gfx_line(g, 0.66f, 0.76f);
	gfx_line(g, -0.6f, 0.76f);
	gfx_line(g, -0.6f, 0.5f);
	gfx_quad(g, -0.26f, 0.44f, -0.22f, 0.2f);
	gfx_quad(g, -0.26f, -0.1f, -0.46f, -0.14f);
	gfx_quad(g, -0.84f, -0.18f, -1, -0.5f);
}

static void shears(Gfx* g)
{
	int side;

	for (side = -1; side <= 1; side += 2) {
		Matrix keep = g->m;

		gfx_scale(g, (float) side, 1);
		gfx_ellipse(g, 0.4f, 0.7f, 0.28f, 0.28f);
		gfx_hole(g, 0.4f, 0.7f, 0.15f, 0.15f);
		gfx_move(g, 0.16f, 0.56f);
		gfx_line(g, -0.1f, 0.05f);
		gfx_line(g, -0.36f, -0.96f);
		gfx_line(g, -0.02f, -0.5f);
		gfx_line(g, 0.12f, -0.02f);
		gfx_line(g, 0.36f, 0.46f);
		g->m = keep;
	}
}

static void goblet(Gfx* g)
{
	gfx_move(g, -0.58f, -0.92f);
	gfx_line(g, 0.58f, -0.92f);
	gfx_cubic(g, 0.62f, -0.3f, 0.5f, 0.02f, 0.12f, 0.12f);
	gfx_line(g, 0.12f, 0.5f);
	gfx_quad(g, 0.2f, 0.7f, 0.52f, 0.78f);
	gfx_line(g, 0.52f, 0.94f);
	gfx_line(g, -0.52f, 0.94f);
	gfx_line(g, -0.52f, 0.78f);
	gfx_quad(g, -0.2f, 0.7f, -0.12f, 0.5f);
	gfx_line(g, -0.12f, 0.12f);
	gfx_cubic(g, -0.5f, 0.02f, -0.62f, -0.3f, -0.58f, -0.92f);
	gfx_ellipse(g, 0, 0.31f, 0.24f, 0.12f);
}

static void flask(Gfx* g)
{
	gfx_rect(g, -0.26f, -0.96f, 0.52f, 0.14f);
	gfx_move(g, -0.16f, -0.86f);
	gfx_line(g, 0.16f, -0.86f);
	gfx_line(g, 0.16f, -0.24f);
	gfx_cubic(g, 0.5f, -0.1f, 0.66f, 0.2f, 0.62f, 0.5f);
	gfx_cubic(g, 0.56f, 0.86f, 0.3f, 0.96f, 0, 0.96f);
	gfx_cubic(g, -0.3f, 0.96f, -0.56f, 0.86f, -0.62f, 0.5f);
	gfx_cubic(g, -0.66f, 0.2f, -0.5f, -0.1f, -0.16f, -0.24f);
	gfx_move(g, -0.46f, 0.3f);
	gfx_quad(g, -0.2f, 0.42f, 0, 0.3f);
	gfx_quad(g, 0.24f, 0.18f, 0.46f, 0.3f);
	gfx_line(g, 0.42f, 0.2f);
	gfx_quad(g, 0.2f, 0.06f, -0.02f, 0.18f);
	gfx_quad(g, -0.22f, 0.3f, -0.42f, 0.18f);
}

static void tower(Gfx* g)
{
	static const float wall[] = {-0.62f, -0.94f, -0.34f, -0.94f, -0.34f, -0.74f, -0.14f, -0.74f, -0.14f,
								 -0.94f, 0.14f,  -0.94f, 0.14f,  -0.74f, 0.34f,  -0.74f, 0.34f,  -0.94f,
								 0.62f,  -0.94f, 0.62f,  -0.46f, 0.46f,  -0.36f, 0.46f,  0.66f,  0.6f,
								 0.94f,  -0.6f,  0.94f,  -0.46f, 0.66f,  -0.46f, -0.36f, -0.62f, -0.46f};

	gfx_poly(g, wall, 18);
	gfx_move(g, 0.17f, 0.94f);
	gfx_line(g, 0.17f, 0.52f);
	gfx_quad(g, 0.16f, 0.36f, 0, 0.26f);
	gfx_quad(g, -0.16f, 0.36f, -0.17f, 0.52f);
	gfx_line(g, -0.17f, 0.94f);
	hole_rect(g, -0.26f, -0.24f, 0.13f, 0.28f);
	hole_rect(g, 0.13f, -0.24f, 0.13f, 0.28f);
}

static void rose(Gfx* g)
{
	int i;

	for (i = 0; i < 5; i++) {
		float t = (float) i * 1.2566f - 1.5708f;
		float b = t + 0.6283f;

		gfx_ellipse(g, 0.55f * (float) cos(t), 0.55f * (float) sin(t), 0.38f, 0.38f);
		gfx_move(g, 0.99f * (float) cos(b), 0.99f * (float) sin(b));
		gfx_line(g, 0.5f * (float) cos(b + 0.3f), 0.5f * (float) sin(b + 0.3f));
		gfx_line(g, 0.5f * (float) cos(b - 0.3f), 0.5f * (float) sin(b - 0.3f));
	}
	gfx_ellipse(g, 0, 0, 0.36f, 0.36f);
	for (i = 0; i < 5; i++) {
		float t = (float) i * 1.2566f - 1.5708f;

		gfx_hole(g, 0.62f * (float) cos(t), 0.62f * (float) sin(t), 0.13f, 0.13f);
	}
	gfx_hole(g, 0, 0, 0.29f, 0.29f);
	gfx_ellipse(g, 0, 0, 0.18f, 0.18f);
}

static void star(Gfx* g)
{
	int i;

	for (i = 0; i < 12; i++) {
		float t = (float) i * 0.5236f - 1.5708f;
		float r = i & 1 ? 0.5f : 1;

		if (i == 0) {
			gfx_move(g, r * (float) cos(t), r * (float) sin(t));
		}
		else {
			gfx_line(g, r * (float) cos(t), r * (float) sin(t));
		}
	}
	gfx_hole(g, 0, 0, 0.16f, 0.16f);
}

static void lily(Gfx* g)
{
	int side;

	gfx_move(g, 0, -1);
	gfx_cubic(g, 0.12f, -0.72f, 0.34f, -0.6f, 0.32f, -0.3f);
	gfx_cubic(g, 0.3f, -0.08f, 0.14f, 0.02f, 0.13f, 0.24f);
	gfx_line(g, -0.13f, 0.24f);
	gfx_cubic(g, -0.14f, 0.02f, -0.3f, -0.08f, -0.32f, -0.3f);
	gfx_cubic(g, -0.34f, -0.6f, -0.12f, -0.72f, 0, -1);
	for (side = -1; side <= 1; side += 2) {
		Matrix keep = g->m;

		gfx_scale(g, (float) side, 1);
		gfx_move(g, 0.17f, 0.24f);
		gfx_cubic(g, 0.2f, -0.12f, 0.34f, -0.5f, 0.64f, -0.5f);
		gfx_cubic(g, 0.94f, -0.48f, 1, -0.14f, 0.82f, 0.02f);
		gfx_cubic(g, 0.72f, 0.1f, 0.56f, 0.06f, 0.56f, -0.08f);
		gfx_cubic(g, 0.68f, -0.02f, 0.76f, -0.16f, 0.64f, -0.22f);
		gfx_cubic(g, 0.48f, -0.26f, 0.42f, 0, 0.42f, 0.24f);
		gfx_move(g, 0.08f, 0.42f);
		gfx_line(g, 0.4f, 0.42f);
		gfx_cubic(g, 0.42f, 0.6f, 0.52f, 0.64f, 0.6f, 0.62f);
		gfx_cubic(g, 0.5f, 0.82f, 0.2f, 0.8f, 0.14f, 0.6f);
		g->m = keep;
	}
	gfx_rect(g, -0.5f, 0.24f, 1, 0.18f);
	gfx_move(g, -0.13f, 0.42f);
	gfx_line(g, 0.13f, 0.42f);
	gfx_cubic(g, 0.14f, 0.7f, 0.06f, 0.84f, 0, 0.98f);
	gfx_cubic(g, -0.06f, 0.84f, -0.14f, 0.7f, -0.13f, 0.42f);
}

static void crown(Gfx* g)
{
	int i;

	gfx_move(g, -0.72f, 0.66f);
	gfx_line(g, -0.96f, -0.5f);
	gfx_line(g, -0.5f, 0);
	gfx_line(g, -0.38f, -0.34f);
	gfx_line(g, -0.22f, -0.04f);
	gfx_line(g, 0, -0.76f);
	gfx_line(g, 0.22f, -0.04f);
	gfx_line(g, 0.38f, -0.34f);
	gfx_line(g, 0.5f, 0);
	gfx_line(g, 0.96f, -0.5f);
	gfx_line(g, 0.72f, 0.66f);
	gfx_ellipse(g, -0.96f, -0.56f, 0.13f, 0.13f);
	gfx_ellipse(g, 0.96f, -0.56f, 0.13f, 0.13f);
	gfx_ellipse(g, 0, -0.84f, 0.15f, 0.15f);
	gfx_ellipse(g, -0.38f, -0.4f, 0.09f, 0.09f);
	gfx_ellipse(g, 0.38f, -0.4f, 0.09f, 0.09f);
	for (i = -1; i <= 1; i++) {
		gfx_hole(g, (float) i * 0.42f, 0.36f, 0.1f, 0.1f);
	}
}

static void scales(Gfx* g)
{
	int side;

	bar(g, 0, -0.72f, 0, 0.8f, 0.14f);
	gfx_ellipse(g, 0, -0.84f, 0.14f, 0.14f);
	gfx_rect(g, -0.38f, 0.78f, 0.76f, 0.16f);
	gfx_rect(g, -0.76f, -0.62f, 1.52f, 0.13f);
	for (side = -1; side <= 1; side += 2) {
		float x = (float) side * 0.68f;

		bar(g, x, -0.56f, x - 0.27f, 0.12f, 0.055f);
		bar(g, x, -0.56f, x + 0.27f, 0.12f, 0.055f);
		gfx_move(g, x - 0.35f, 0.1f);
		gfx_line(g, x + 0.35f, 0.1f);
		gfx_cubic(g, x + 0.3f, 0.42f, x - 0.3f, 0.42f, x - 0.35f, 0.1f);
	}
}

void charge_path(Gfx* g, int charge, float cx, float cy, float r)
{
	static void (*const draw[CHARGES])(
		Gfx*
	) = {key, hammer, anvil, shears, goblet, flask, tower, rose, star, lily, crown, scales};
	Matrix keep = g->m;

	gfx_translate(g, cx, cy);
	gfx_scale(g, r, r);
	draw[charge](g);
	g->m = keep;
}

/* ---- The shield ---- */

void shield_path(Gfx* g, float x, float y, float w)
{
	float h = w * SHIELD_TALL;

	gfx_move(g, x, y);
	gfx_line(g, x + w, y);
	gfx_line(g, x + w, y + h * 0.45f);
	gfx_cubic(g, x + w, y + h * 0.74f, x + w * 0.76f, y + h * 0.9f, x + w * 0.5f, y + h);
	gfx_cubic(g, x + w * 0.24f, y + h * 0.9f, x, y + h * 0.74f, x, y + h * 0.45f);
}

void second_path(Gfx* g, int field, float x, float y, float w, float h)
{
	switch (field) {
	case FIELD_PALE:
		gfx_rect(g, x + w / 2, y, w / 2, h);
		break;
	case FIELD_FESS:
		gfx_rect(g, x, y + h * 0.48f, w, h * 0.52f);
		break;
	case FIELD_BEND:
		gfx_move(g, x, y);
		gfx_line(g, x + w, y + w);
		gfx_line(g, x + w, y + h);
		gfx_line(g, x, y + h);
		break;
	case FIELD_QUARTERLY:
		gfx_rect(g, x + w / 2, y, w / 2, h * 0.48f);
		gfx_rect(g, x, y + h * 0.48f, w / 2, h * 0.52f);
		break;
	}
}

void place_charges(const Arms* arms, float x, float y, float w, float h, Places* p)
{
	float top = arms->extra == EXTRA_CHIEF ? 0.29f : arms->extra == EXTRA_BORDURE ? 0.06f : 0;
	float room = (1 - top) * h;
	float inset = arms->extra == EXTRA_BORDURE ? 0.84f : 1;

	if (arms->count == 1) {
		p->x[0] = x + w / 2;
		p->y[0] = y + top * h + room * (arms->extra == EXTRA_CHIEF ? 0.43f : 0.45f);
		p->r = (arms->extra == EXTRA_CHIEF ? 0.27f : 0.35f) * w * inset;
	}
	else {
		p->r = (arms->extra == EXTRA_CHIEF ? 0.155f : 0.19f) * w * inset;
		p->x[0] = x + w * (0.5f - 0.24f * inset);
		p->x[1] = x + w * (0.5f + 0.24f * inset);
		p->x[2] = x + w / 2;
		p->y[0] = y + top * h + room * 0.26f;
		p->y[1] = p->y[0];
		p->y[2] = y + top * h + room * 0.68f;
	}
}
