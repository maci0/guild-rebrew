#include "cards.h"
#include "view.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void spot(int id, float x, float y, float w, float h)
{
	if (view.spots < (int) (sizeof(view.spot) / sizeof(view.spot[0]))) {
		Spot* s = view.spot + view.spots++;

		s->id = id;
		s->x = x;
		s->y = y;
		s->w = w;
		s->h = h;
	}
}

const Spot* spot_of(int id)
{
	int i;

	for (i = 0; i < view.spots; i++) {
		if (view.spot[i].id == id) {
			return view.spot + i;
		}
	}
	return 0;
}

int spot_at(float x, float y)
{
	int i;

	if (seal_hit(x - SEAL_X, y - SEAL_Y)) {
		return ID_PLAY;
	}
	/* Later spots lie on top. */
	for (i = view.spots - 1; i >= 0; i--) {
		const Spot* s = view.spot + i;

		if (x >= s->x && x < s->x + s->w && y >= s->y && y < s->y + s->h) {
			return s->id;
		}
	}
	return ID_NONE;
}

float pick(int id, int on)
{
	view.picked[id] = (unsigned char) (on != 0);
	return clampf(view.pick[id], 0, 1);
}

void heading(Gfx* g, float y, int s)
{
	text_draw(g, FACE_LABEL, 19, TEXT_LEFT, y, ALIGN_LEFT, RUBRIC, tr(s));
}

/* A word that belongs to a choice. The chosen one is ringed with ink. Returns where the next word starts. */
float option(Gfx* g, int id, float x, float y, const char* s, int chosen, int faint)
{
	float w = text_width(g, FACE_BOLD, 17, s);
	float t = pick(id, chosen);
	u32 c = color_mix(FADED, CHARTER_INK, clampf(t + view.heat[id], 0, 1));

	spot(id, x - 11, y - 19, w + 22, 27);
	text_draw(g, FACE_BOLD, 17, x, y, ALIGN_LEFT, faint ? color_alpha(c, 0.62f) : c, s);
	charter_circle(g, x - 11, y - 18.5f, w + 22, 25, t, color_alpha(RUBRIC, chosen ? 1 : t * 0.7f));
	if (!chosen) {
		charter_flourish(g, x, y + 5, w, view.heat[id], color_alpha(RUBRIC, 0.5f));
	}
	return x + w + 32;
}

/* An underlined word that does something at once. */
float action_link(Gfx* g, int id, int face, float size, float x, float y, const char* s)
{
	float w = text_width(g, face, size, s);
	u32 c = color_mix(LAPIS, RUBRIC, view.heat[id]);

	spot(id, x - 5, y - size, w + 10, size * 1.45f);
	text_draw(g, face, size, x, y, ALIGN_LEFT, c, s);
	gfx_move(g, x, y + 3.4f);
	gfx_quad(g, x + w * 0.5f, y + 2.6f, x + w, y + 3.6f);
	gfx_pen(g, 0.6f, 0.8f + 0.7f * view.heat[id], 0.5f, c);
	return x + w + 24;
}

void check(Gfx* g, int id, float x, float y, const char* s, int on)
{
	float w = text_width(g, FACE_BODY, 17, s);

	spot(id, x - 6, y - 18, w + 38, 26);
	charter_tick(g, x, y - 12.5f, 14, pick(id, on), view.heat[id]);
	text_draw(g, FACE_BODY, 17, x + 25, y, ALIGN_LEFT, CHARTER_INK, s);
}

void slider(Gfx* g, int id, float y, int label, int value)
{
	float x = CONTROL_X;
	float w = 210;
	float at = x + w * (float) value / 127;
	float r = 6.2f + 1.4f * view.heat[id];
	char text[16];
	int i;

	spot(id, x - 10, y - 17, w + 20, 25);
	text_draw(g, FACE_BODY, 17, TEXT_LEFT, y, ALIGN_LEFT, CHARTER_INK, tr(label));
	for (i = 0; i <= 10; i++) {
		gfx_rect(g, x + w * (float) i / 10 - 0.4f, y - (i % 5 ? 6.5f : 8), 0.8f, i % 5 ? 3.0f : 6.0f);
	}
	gfx_fill(g, color_alpha(CHARTER_INK, 0.45f));
	gfx_move(g, x, y - 5);
	gfx_line(g, x + w, y - 5);
	gfx_pen(g, 0.8f, 1, 0.8f, color_alpha(CHARTER_INK, 0.7f));
	gfx_move(g, x, y - 5);
	gfx_quad(g, (x + at) / 2, y - 5.8f, at, y - 5);
	gfx_pen(g, 1.2f, 2.8f, 2.6f, RUBRIC);
	/* The knob is a drop of wax. */
	gfx_ellipse(g, at + 0.6f, y - 3.6f, r + 0.8f, r + 0.6f);
	gfx_fill(g, color_alpha(HEX(0x2b1206), 0.3f));
	gfx_ellipse(g, at, y - 5, r, r);
	gfx_fill_radial(g, at - r * 0.4f, y - 5 - r * 0.5f, r * 1.9f, HEX(0xd8412f), HEX(0x6d1013));
	gfx_ellipse(g, at - r * 0.3f, y - 5 - r * 0.42f, r * 0.26f, r * 0.18f);
	gfx_fill(g, color_alpha(HEX(0xffffff), 0.75f));
	sprintf(text, "%d %%", (value * 100 + 63) / 127);
	text_draw(g, FACE_BODY, 15, x + w + 52, y, ALIGN_RIGHT, FADED, text);
}

void field(Gfx* g, int which, float x, float y, float w, int used)
{
	int id = ID_FIELD + which;
	int on = view.edit == which;
	const char* s = ui.field[which];
	u32 line = color_mix(HEX(0x856d4f), RUBRIC, on ? 1 : view.heat[id]);
	Box keep = g->clip;
	float at = 0;

	if (on) {
		char head[FIELD_MAX];
		float spare = text_width(g, FACE_ITALIC, 18, s) - w + 2;

		/* A long text moves so that the caret stays in sight. */
		memcpy(head, s, (size_t) view.caret);
		head[view.caret] = 0;
		at = text_width(g, FACE_ITALIC, 18, head);
		view.slide = clampf(view.slide, at - w + 2, at > 14 ? at - 14 : 0);
		view.slide = clampf(view.slide, 0, spare > 0 ? spare : 0);
	}
	spot(id, x - 4, y - 19, w + 8, 26);
	gfx_rect(g, x - 3, y - 17, w + 6, 22);
	gfx_fill_linear(
		g,
		0,
		y - 17,
		color_alpha(HEX(0xffefc4), 0.12f + 0.3f * view.heat[id]),
		0,
		y + 5,
		color_alpha(HEX(0xfff3d2), on ? 0.85f : 0.55f + 0.3f * view.heat[id])
	);
	gfx_rect(g, x - 3, y + 4.5f, w + 6, on ? 1.4f : 1);
	gfx_fill(g, line);
	gfx_clip(g, x - 3, y - 17, w + 6, 24);
	text_draw(g, FACE_ITALIC, 18, x - (on ? view.slide : 0), y, ALIGN_LEFT, used || on ? CHARTER_INK : FADED, s);
	if (on && view.blink < 0.55f) {
		gfx_rect(g, x + at - view.slide + 0.4f, y - 14, 1.3f, 18);
		gfx_fill(g, RUBRIC);
	}
	g->clip = keep;
}

void row_glow(Gfx* g, float y, float w, float h, float heat)
{
	if (heat > 0.01f) {
		gfx_round(g, TEXT_LEFT - 8, y, w, h, 5);
		gfx_fill(g, color_alpha(HEX(0xfff6dc), 0.55f * heat));
	}
}

/* The same corner of the town for both editions. Light belongs to one of them only. */
void card(Gfx* g, float x, float y, float size, int classic)
{
	Matrix keep = g->m;

	gfx_translate(g, x, y);
	gfx_scale(g, size, size);
	gfx_picture(g, town_card(classic, classic ? 12.0f : view.card_hour), 0, 0);
	g->m = keep;
}

void badge(Gfx* g, float cx, float y, float w)
{
	charter_mantling(g, cx, y, w);
	view.badge.design = &view.arms;
	arms_draw(g, &view.badge, cx - w / 2, y, w, HEX(0xffffff), 0);
}

void rule_seal(Gfx* g, int compact)
{
	float cx = compact ? 559.0f : 180.0f;
	float baseline = compact ? 235.0f : 518.0f;
	float x = CONTROL_X;
	float action = 387;
	int label = compact ? S_COPY : S_COPY_CODE;
	const char* word;

	if (view.copy_time > 0) {
		label = view.copied ? S_COPIED : S_RETRY;
	}
	word = tr(label);
	if (compact) {
		badge(g, cx, 173, 32);
		x = cx;
		action = cx - text_width(g, FACE_BODY, 15, word) / 2;
	}
	else {
		text_draw(g, FACE_LABEL, 19, CONTROL_X, baseline, ALIGN_LEFT, RUBRIC, tr(S_RULES));
		x += text_width(g, FACE_LABEL, 19, tr(S_RULES)) + 13;
	}
	text_draw(
		g,
		FACE_BOLD,
		compact ? 16.0f : 19.0f,
		x,
		baseline,
		compact ? ALIGN_CENTER : ALIGN_LEFT,
		CHARTER_INK,
		view.code
	);
	action_link(g, ID_COPY, FACE_BODY, 15, action, baseline + (compact ? 20 : 0), word);
}

void focus_ring(Gfx* g)
{
	const Spot* s = view.keys && view.focus ? spot_of(view.focus) : 0;
	float x;
	float y;
	float inset;
	float w;
	float h;

	if (!s) {
		return;
	}
	inset = s->id == ID_PLAY ? 2.0f : -1.0f;
	w = s->id == ID_PLAY ? 508 - s->x : s->w - 2 * inset;
	h = s->h - 2 * inset;
	/* Dots of ink, one after the other. */
	for (x = 0; x < w; x += 5) {
		gfx_rect(g, s->x + inset + x, s->y + inset, 2.6f, 1.2f);
		gfx_rect(g, s->x + inset + x, s->y + inset + h, 2.6f, 1.2f);
	}
	for (y = 0; y < h; y += 5) {
		gfx_rect(g, s->x + inset, s->y + inset + y, 1.2f, 2.6f);
		gfx_rect(g, s->x + inset + w, s->y + inset + y, 1.2f, 2.6f);
	}
	gfx_fill(g, LAPIS);
}
