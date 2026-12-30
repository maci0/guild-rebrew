#include "candle.h"
#include "sparks.h"
#include "view.h"

#include <math.h>
#include <string.h>

/* ---- The title and the buttons of the window ---- */

static u32 sky_ink(void)
{
	return color_mix(HEX(0x2a1c18), HEX(0xf6ead0), scene_ink());
}

static void draw_title(void)
{
	static const u32 ink[2] = {HEX(0x2a1c18), HEX(0xf6ead0)};
	Gfx g;
	float x = 215;
	float w;
	int i;

	for (i = 0; i < 2; i++) {
		if (!image_new(view.title + i, (int) (430 * view.zoom), (int) (124 * view.zoom))) {
			return;
		}
		gfx_begin(&g, view.title + i, view.zoom);
		text_draw(&g, FACE_TITLE, 82, x, 80, ALIGN_CENTER, ink[i], "Europa 1400");
		w = text_width(&g, FACE_LABEL, 24, tr(S_SUBTITLE));
		text_draw(&g, FACE_LABEL, 24, x, 114, ALIGN_CENTER, ink[i], tr(S_SUBTITLE));
		gfx_move(&g, x - w / 2 - 14, 107);
		gfx_line(&g, x - w / 2 - 64, 107);
		gfx_pen(&g, 2.2f, 1.2f, 0.4f, ink[i]);
		gfx_move(&g, x + w / 2 + 14, 107);
		gfx_line(&g, x + w / 2 + 64, 107);
		gfx_pen(&g, 2.2f, 1.2f, 0.4f, ink[i]);
		gfx_end(&g);
	}
	scene_title(view.title, 707, 32);
}

static void top_spots(void)
{
	static const Spot fixed[TOP_SPOTS] = {
		{ID_LAUNCHER, 1036, 12, 34, 28},
		{ID_LAUNCHER + 1, 1072, 12, 34, 28},
		{ID_MINIMIZE, 1118, 10, 34, 32},
		{ID_CLOSE, 1156, 10, 34, 32}
	};

	memcpy(view.spot, fixed, sizeof(fixed));
	if (view.spots < TOP_SPOTS) {
		view.spots = TOP_SPOTS;
	}
}

static void buttons(Gfx* g, u32 c, int shadow)
{
	int i;

	for (i = 0; i < 2; i++) {
		float x = 1053 + (float) i * 36;
		float on = ui.german == i ? 1.0f : 0.0f;

		text_draw(
			g,
			FACE_LABEL,
			18,
			x,
			32,
			ALIGN_CENTER,
			color_alpha(c, 0.82f + 0.18f * clampf(on + view.heat[ID_LAUNCHER + i], 0, 1)),
			i ? "DE" : "EN"
		);
		if (ui.german == i) {
			charter_flourish(g, x - 11, 38, 22, 1, c);
		}
	}
	gfx_rect(g, 1070.6f, 19, 0.8f, 14);
	gfx_fill(g, color_alpha(c, 0.4f));
	for (i = 0; i < 2; i++) {
		float heat = view.heat[ID_MINIMIZE + i];

		if (heat > 0.01f && !shadow) {
			gfx_ellipse(g, 1135 + (float) i * 38, 26, 14, 14);
			gfx_fill(g, color_alpha(i ? HEX(0xb3261e) : c, i ? heat : heat * 0.22f));
		}
	}
	gfx_move(g, 1128, 30);
	gfx_quad(g, 1135, 28.6f, 1142, 29.8f);
	gfx_pen(g, 1.4f, 2.3f, 1.2f, c);
	c = shadow ? c : color_mix(c, HEX(0xfff4e0), view.heat[ID_CLOSE]);
	gfx_move(g, 1167, 20);
	gfx_quad(g, 1172, 26, 1179, 32);
	gfx_pen(g, 1.4f, 2.4f, 1.2f, c);
	gfx_move(g, 1179, 20);
	gfx_quad(g, 1173, 27, 1167, 32.4f);
	gfx_pen(g, 1.4f, 2.4f, 1.2f, c);
	if (view.keys && view.focus >= ID_LAUNCHER && view.focus <= ID_CLOSE) {
		static const float mid[4] = {1053, 1089, 1135, 1173};
		float a;

		for (a = 0; a < 6.28f; a += 0.45f) {
			gfx_ellipse(g, mid[view.focus - ID_LAUNCHER] + 17 * (float) cos(a), 26 + 17 * (float) sin(a), 1.2f, 1.2f);
		}
		gfx_fill(g, c);
	}
}

static void draw_top(Gfx* g)
{
	Matrix keep;
	u32 other;

	if ((float) g->clip.x1 <= 1000 * g->zoom || (float) g->clip.y0 >= 56 * g->zoom) {
		return;
	}
	keep = g->m;
	other = color_mix(HEX(0xfff3da), HEX(0x0a0f24), scene_ink());
	/* A thin edge in the opposite tone keeps the letters apart from clouds. */
	gfx_translate(g, 0.5f, 0.8f);
	buttons(g, color_alpha(other, 0.5f), 1);
	g->m = keep;
	buttons(g, sky_ink(), 0);
}

/* ---- The charter over the town ---- */

/* The part of the frame that the charter hides, which takes one look at each finished sheet. */
static Box covered_paper(int ox, int oy)
{
	float z = view.zoom;
	Box b = box_make((int) (48 * z), (int) (48 * z), (int) (616 * z), (int) (682 * z));
	Box paper = box_make(b.x0 - ox, b.y0 - oy, b.x1 - ox, b.y1 - oy);

	return image_hides_back(&view.sheet, paper) ? b : box_make(0, 0, 0, 0);
}

/* Lays the charter over the town, some rows at a time. */
typedef struct {
	Image* frame;
	int x;
	int y;
	int controls;
	float gloom;
	Box previous;
	Box direct;
	int edge; /* the charter is not unrolled below */
} Compose;

static void compose(void* data, Box rows)
{
	const Compose* c = (const Compose*) data;
	Image sheet = view.sheet;
	const Box* direct = &c->direct;

	if (c->y + sheet.h > c->edge) {
		sheet.h = c->edge - c->y;
	}
	/* Only skip complete candle spans. At the torn edges the light
	 * still needs the paper blended over the town. */
	if (!box_empty(direct) && rows.y0 >= direct->y0 && rows.y1 <= direct->y1 && rows.x0 <= c->x &&
		rows.x1 >= direct->x1) {
		Box left = rows;
		Box right = rows;

		left.x1 = direct->x0;
		right.x0 = direct->x1;
		image_compose(c->frame, &view.stage, &sheet, c->x, c->y, left);
		image_compose(c->frame, &view.stage, &sheet, c->x, c->y, right);
	}
	else {
		direct = 0;
		image_compose(c->frame, &view.stage, &sheet, c->x, c->y, rows);
	}
	rows.y1 = rows.y1 < c->edge ? rows.y1 : c->edge;
	if (rows.y1 > rows.y0 && c->gloom >= 0.04f) {
		candle_light(c->frame, &rows, c->x, c->y, c->gloom, direct);
	}
	/* The first 48 units contain the entire button row, including the focus ring. */
	if (c->controls && !rows.y0 && rows.x1 > 1000 * view.zoom) {
		gfx_reuse(&view.controls, c->frame, view.zoom);
		view.controls.clip = rows;
		draw_top(&view.controls);
	}
}

static void draw_seal(Gfx* g, int ox, int oy)
{
	if (view.stamped || view.intro < 0) {
		seal_ribbon(g, SEAL_X, SEAL_Y, &view.arms, view.seconds);
	}
	seal_draw(g, SEAL_X + (float) ox / view.zoom, SEAL_Y + (float) oy / view.zoom, view.press);
}

/* On partial redraws the seal is stationary and no sparks cover it.
 * Preserve each clip's original path coverage, including the overlap. */
static void previous_seal(void* data)
{
	const Compose* c = (const Compose*) data;

	gfx_reuse(&view.overlay, c->frame, view.zoom);
	view.overlay.clip = c->previous;
	draw_seal(&view.overlay, 0, 0);
}

static Compose composition(Image* frame, int shake_x, int shake_y, float edge)
{
	float z = view.zoom;
	Compose c;

	memset(&c, 0, sizeof(c));
	c.frame = frame;
	c.gloom = scene_gloom();
	c.x = (int) (SHEET_X * z) + shake_x;
	c.y = (int) (SHEET_Y * z) + shake_y;
	c.edge = (int) (edge * z);
	return c;
}

/* The candle interpolates in groups of 16 pixels from the left edge of the sheet. */
static Box whole_groups(Box cover, int left)
{
	cover.x0 = left + (cover.x0 - left + 15) / 16 * 16;
	cover.x1 -= (cover.x1 - left) % 16;
	return cover;
}

/* The shadow of the matrix as it comes down. */
static void matrix_shadow(Gfx* g)
{
	float t = (view.intro - STAMP + 0.2f) / 0.2f;
	float r = SEAL_R * (1.9f - 0.95f * t);

	gfx_ellipse(g, SEAL_X + 40 * (1 - t), SEAL_Y + 50 * (1 - t), r, r);
	gfx_fill(g, color_alpha(HEX(0x120806), 0.12f + 0.5f * t * t));
}

static int seal_visible(void)
{
	return view.intro < 0 || view.intro > POUR;
}

/* What lies over the charter: the roll at its end, the seal and the sparks. */
static void paint_over(Image* frame, int shake_x, int shake_y, float open, float edge)
{
	Gfx* g = &view.overlay;

	gfx_reuse(g, frame, view.zoom);
	if (open > 0) {
		charter_roll(g, edge, 5 + 15 * open);
	}
	if (seal_visible()) {
		Matrix keep = g->m;

		gfx_translate(g, (float) shake_x / view.zoom, (float) shake_y / view.zoom);
		draw_seal(g, shake_x, shake_y);
		if (view.intro > STAMP - 0.2f && !view.stamped) {
			matrix_shadow(g);
		}
		g->m = keep;
	}
	sparks_over_charter(g);
}

static void paint_all(Image* frame, int sparkles)
{
	float z = view.zoom;
	/* How much of the charter is still rolled up, 1 to 0, and where it ends. */
	float open = view.intro >= 0 && view.intro < UNROLL ? 1 - view.intro / UNROLL : 0;
	float edge = open > 0 ? 64 + (SCENE_H - 34 - 64) * (1 - open * open * open) : SCENE_H;
	int shake_x = view.shake > 0 ? (int) (z * 5 * view.shake * (float) sin(view.shake * 47)) : 0;
	int shake_y = view.shake > 0 ? (int) (z * 6 * view.shake * (float) cos(view.shake * 53)) : 0;
	Compose c = composition(frame, shake_x, shake_y, edge);
	Box sky;
	Gfx g;

	c.controls = !sparkles && !open;
	gfx_begin(&g, &view.stage, z);
	g.clip = box_cut(box_make(0, 0, frame->w, frame->h), box_make(0, 0, view.stage.w, view.stage.h));
	if (c.gloom >= 0.04f && !open && !view.shake) {
		if (view.cover_old) {
			view.paper_cover = covered_paper(c.x, c.y);
			view.cover_old = 0;
		}
		if (!box_empty(&view.paper_cover)) {
			c.direct = whole_groups(view.paper_cover, c.x);
			/* Reflections still need the lower part of the town. */
			sky = view.paper_cover;
			sky.y1 = (int) (REFLECTION_TOP * z);
			g.covered = &sky;
		}
	}
	scene_live(&g, 0, &view.arms, 1, 0, compose, &c);
	gfx_end(&g);
	paint_over(frame, shake_x, shake_y, open, edge);
	if (!c.controls) {
		draw_top(&view.overlay);
	}
}

/* Paints only what moves around a charter at rest: the left edge with the town, then the top edge with the seal.
 * The bottom strip overlaps both pairs and samples their reflections. */
static Retained paint_around(Image* frame)
{
	float z = view.zoom;
	Box stage = box_make(0, 0, view.stage.w, view.stage.h);
	Box left = box_make(0, 0, (int) (48 * z), frame->h);
	Box top = box_make(left.x1, 0, (int) (618 * z), (int) (42 * z));
	Compose c = composition(frame, 0, 0, SCENE_H);
	const Box* side[3];
	Box part[3];
	Retained keep;
	int i;

	part[0] = box_make((int) (616 * z), 0, frame->w, frame->h);
	part[1] = box_make((int) (510 * z), (int) (506 * z), (int) (618 * z), frame->h);
	part[2] = box_make((int) (46 * z), (int) (682 * z), (int) (512 * z), frame->h);
	side[0] = &left;
	side[1] = &top;
	side[2] = 0;
	c.controls = 1;
	/* previous_seal draws over the first two parts. The nearest corner of the last, (512, 682), is beyond the
	 * ribbons and the round shadow. */
	for (i = 0; i < 3; i++) {
		Gfx g;

		gfx_begin(&g, &view.stage, z);
		g.clip = box_cut(part[i], stage);
		if (i) {
			c.previous = part[i - 1];
		}
		scene_live(&g, side[i], &view.arms, i == 0, i ? previous_seal : 0, compose, &c);
		gfx_end(&g);
	}
	keep.paper = box_make(left.x1, top.y1, part[1].x0, part[2].y0);
	keep.above_seal = box_make(part[1].x0, top.y1, part[0].x0, part[1].y0);
	return keep;
}

/* ---- A frame ---- */

/* Lets the view come down from the stars. */
static void paint_fall(Image* frame)
{
	float t = clampf(view.fall / fall_time(), 0, 1);

	if (!view.falling) {
		/* The stars take over the color of the sky, which this step paints. */
		scene_step(0, 0);
		view.falling = 1;
		scene_fall_open();
	}
	/* It starts at rest, rushes and settles. */
	t = t * t * t * (t * (6 * t - 15) + 10);
	scene_fall(frame, &view.stage, &view.arms, FALL_H * (1 - t));
	view.all_old = 1;
}

static void light_seal(void)
{
	float glow = view.heat[ID_PLAY] * 0.55f;

	if (ui.state == STATE_STARTING) {
		glow = 0.6f + 0.4f * (float) sin(view.seconds * 6);
	}
	else if (view.melt < 1) {
		glow = 1 - view.melt;
	}
	seal_light(view.light, view.melt, glow);
}

static void follow_the_hour(float hour)
{
	if (!view.still_old && (float) fabs(hour - view.shown_hour) <= 0.05f && ui.season == view.shown_season) {
		return;
	}
	view.shown_hour = hour;
	view.shown_season = ui.season;
	scene_paint(view.zoom, hour, ui.season);
	if (view.still_old) {
		draw_title();
	}
	view.still_old = 0;
	view.all_old = 1;
}

Retained ui_paint(Image* frame)
{
	Retained keep = {{0, 0, 0, 0}, {0, 0, 0, 0}};
	float hour = (float) fmod(ui.hour + view.shift, 24);
	int sparkles = sparks_charter_alive();

	if (view.zoom <= 0) {
		return keep;
	}
	follow_the_hour(hour);
	if (view.fall >= 0) {
		paint_fall(frame);
		return keep;
	}
	scene_clock((int) hour, view.shift_to > 0 ? (int) ((hour - (float) below(hour)) * 60) : ui.minute);
	top_spots();
	if (view.sheet_old) {
		draw_sheet();
		view.sheet_old = 0;
		view.all_old = 1;
	}
	if (view.intro >= 0 || view.shake > 0 || sparkles || view.sparkled || (ui.motion && scene_gloom() > 0.04f)) {
		view.all_old = 1;
	}
	view.sparkled = sparkles;
	/* The seal can be drawn by a worker. Finish lighting it before the scene jobs begin. */
	if (seal_visible()) {
		light_seal();
	}
	if (view.all_old) {
		view.all_old = 0;
		paint_all(frame, sparkles);
		return keep;
	}
	return paint_around(frame);
}
