#include "arms.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static const u32 colors[TINCTURES] =
	{HEX(0xe3ad2b), HEX(0xefe9da), HEX(0xa8261c), HEX(0x1f4e86), HEX(0x2f6b3c), HEX(0x2a2420), HEX(0x6d2c62)};

u32 tincture_color(int tincture)
{
	return colors[tincture];
}

/* The salt gives the recommended rules a handsome shield. */
#ifndef SALT
#define SALT 0xf495u
#endif

static u32 pick(u32* hash, u32 n)
{
	u32 h = *hash;

	h ^= h >> 15;
	h *= 0x85ebca6bu;
	h ^= h >> 13;
	h *= 0xc2b2ae35u;
	h ^= h >> 16;
	*hash = h + 0x9e3779b9u;
	return (h >> 8) % n;
}

void arms_make(Arms* arms, u32 rules)
{
	u32 hash = SALT;
	int metal_field;

	hash = rules * 0x01000193u ^ hash * 0x9e3779b1u;
	metal_field = pick(&hash, 3) == 0;
	arms->field = (int) pick(&hash, FIELDS);
	if (metal_field) {
		/* Two metals side by side hardly differ, so such a field has one. */
		arms->tincture[0] = (int) pick(&hash, 2);
		arms->field = FIELD_PLAIN;
		arms->charge_tincture = GULES + (int) pick(&hash, 5);
	}
	else {
		arms->tincture[0] = GULES + (int) pick(&hash, 5);
		arms->charge_tincture = (int) pick(&hash, 2);
	}
	arms->tincture[1] = arms->tincture[0];
	if (arms->field != FIELD_PLAIN) {
		arms->tincture[1] = GULES + (arms->tincture[0] - GULES + 1 + (int) pick(&hash, 4)) % 5;
	}
	arms->charge = (int) pick(&hash, CHARGES);
	arms->count = pick(&hash, 4) == 0 ? 3 : 1;
	arms->extra = (int) pick(&hash, EXTRAS);
	arms->extra_tincture = metal_field ? arms->charge_tincture : arms->charge_tincture == OR ? ARGENT : OR;
}

void arms_code(u32 rules, char* out)
{
	static const char digits[] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";
	int i;

	for (i = 4; i >= 0; i--) {
		out[i] = digits[rules & 31];
		rules >>= 5;
	}
	out[5] = 0;
}

/* ---- Blazon ---- */

static const char* const english_tincture[TINCTURES] = {"or", "argent", "gules", "azure", "vert", "sable", "purpure"};
static const char* const german_tincture[TINCTURES] =
	{"Gold", "Silber", "Rot", "Blau", "Gr\xc3\xbcn", "Schwarz", "Purpur"};
static const char* const german_adjective[TINCTURES] =
	{"golden", "silbern", "rot", "blau", "gr\xc3\xbcn", "schwarz", "purpurn"};
static const char* const english_field[FIELDS] =
	{"", "Per pale %1 and %2", "Per fess %1 and %2", "Per bend %1 and %2", "Quarterly %1 and %2"};
static const char* const german_field[FIELDS] = {
	"",
	"Gespalten von %1 und %2",
	"Geteilt von %1 und %2",
	"Schr\xc3\xa4g geteilt von %1 und %2",
	"Geviert von %1 und %2"
};
static const char* const english_charge[CHARGES][2] = {
	{"a key", "keys"},
	{"a hammer", "hammers"},
	{"an anvil", "anvils"},
	{"a pair of shears", "pairs of shears"},
	{"a goblet", "goblets"},
	{"a flask", "flasks"},
	{"a tower", "towers"},
	{"a rose", "roses"},
	{"a star", "stars"},
	{"a fleur-de-lis", "fleurs-de-lis"},
	{"a crown", "crowns"},
	{"a pair of scales", "pairs of scales"}
};
/* Gender ending, singular, plural. */
static const char* const german_charge[CHARGES][3] = {
	{"er", "Schl\xc3\xbcssel", "Schl\xc3\xbcssel"},
	{"er", "Hammer", "H\xc3\xa4mmer"},
	{"er", "Amboss", "Ambosse"},
	{"e", "Schere", "Scheren"},
	{"er", "Kelch", "Kelche"},
	{"e", "Phiole", "Phiolen"},
	{"er", "Turm", "T\xc3\xbcrme"},
	{"e", "Rose", "Rosen"},
	{"er", "Stern", "Sterne"},
	{"e", "Lilie", "Lilien"},
	{"e", "Krone", "Kronen"},
	{"e", "Waage", "Waagen"}
};

static void add_field(char* out, const char* pattern, const char* first, const char* second)
{
	size_t n = strlen(out);

	while (*pattern) {
		if (*pattern == '%') {
			const char* s = pattern[1] == '1' ? first : second;

			strcpy(out + n, s);
			n += strlen(s);
			pattern += 2;
		}
		else {
			out[n++] = *pattern++;
			out[n] = 0;
		}
	}
}

void arms_blazon(const Arms* arms, int german, char* out)
{
	int many = arms->count > 1;

	out[0] = 0;
	if (german) {
		if (arms->field == FIELD_PLAIN) {
			strcat(out, "In ");
			strcat(out, german_tincture[arms->tincture[0]]);
			strcat(out, " ");
		}
		else {
			add_field(
				out,
				german_field[arms->field],
				german_tincture[arms->tincture[0]],
				german_tincture[arms->tincture[1]]
			);
			strcat(out, ", darin ");
		}
		strcat(out, many ? "drei " : german_charge[arms->charge][0][1] ? "ein " : "eine ");
		strcat(out, german_adjective[arms->charge_tincture]);
		strcat(out, many ? "e" : german_charge[arms->charge][0]);
		strcat(out, " ");
		strcat(out, german_charge[arms->charge][many ? 2 : 1]);
		if (arms->extra != EXTRA_NONE) {
			strcat(out, arms->extra == EXTRA_CHIEF ? " unter " : " in ");
			strcat(out, german_adjective[arms->extra_tincture]);
			strcat(out, arms->extra == EXTRA_CHIEF ? "em Schildhaupt" : "em Bord");
		}
		return;
	}
	if (arms->field == FIELD_PLAIN) {
		strcat(out, english_tincture[arms->tincture[0]]);
		out[0] = (char) (out[0] - 'a' + 'A');
	}
	else {
		add_field(
			out,
			english_field[arms->field],
			english_tincture[arms->tincture[0]],
			english_tincture[arms->tincture[1]]
		);
	}
	strcat(out, many ? ", three " : ", ");
	strcat(out, english_charge[arms->charge][many]);
	strcat(out, " ");
	strcat(out, english_tincture[arms->charge_tincture]);
	if (arms->extra == EXTRA_CHIEF) {
		strcat(out, ", a chief ");
	}
	else if (arms->extra == EXTRA_BORDURE) {
		strcat(out, " within a bordure ");
	}
	if (arms->extra != EXTRA_NONE) {
		strcat(out, english_tincture[arms->extra_tincture]);
	}
}

/* ---- Shapes ---- */

void shield_path(Gfx* g, float x, float y, float w)
{
	float h = w * SHIELD_TALL;

	gfx_move(g, x, y);
	gfx_line(g, x + w, y);
	gfx_line(g, x + w, y + h * 0.45f);
	gfx_cubic(g, x + w, y + h * 0.74f, x + w * 0.76f, y + h * 0.9f, x + w * 0.5f, y + h);
	gfx_cubic(g, x + w * 0.24f, y + h * 0.9f, x, y + h * 0.74f, x, y + h * 0.45f);
}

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

/* The half or the quarters of the field that carry the second tincture. */
static void second_path(Gfx* g, int field, float x, float y, float w, float h)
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

typedef struct {
	float x[3];
	float y[3];
	float r;
} Places;

static void place_charges(const Arms* arms, float x, float y, float w, float h, Places* p)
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

static u32 darker(u32 color, float t)
{
	return color_mix(color, HEX(0x1d100b), t);
}

void arms_end(ArmsPaint* paint)
{
	gfx_end(&paint->brush);
	image_free(&paint->face);
	image_free(&paint->cloth);
	image_free(&paint->flag);
	free(paint->mask);
	free(paint->tone);
	memset(paint, 0, sizeof(*paint));
}

/* Cloth shading is fixed in the fabric, before the rows shift with the wind.
 * The extra column catches the last pixel of the interpolated mask. */
static u32 cloth_tone(ArmsPaint* paint, int from, int j, float t)
{
	int w = paint->face.w;
	u8* value = paint->tone + j * (w + 1) + from;

	if (!*value) {
		float x = (float) from / (float) w;
		float shade = 0.5f + 0.32f * (float) sin(x * 9.5f + t * 1.7f + 0.5f) + 0.36f * noise2(x * 30, t * 38, 71);

		*value = (u8) (255 - 88 * clampf(shade - 0.1f, 0, 1));
	}
	return 0xff000000u | (u32) *value * 0x10101u;
}

/* Draws into a layer first, because the pieces of the shield are cut to its outline. Paint on cloth follows
 * its bulge, which moves the lower end `bulge` pixels to the right, and takes its folds. */
static void cut_to_mask(Gfx* g, ArmsPaint* paint, int x0, int y0, float bulge)
{
	const Image* layer = &paint->face;
	const u8* mask = paint->mask;
	int room = bulge != 0 ? (int) fabs(bulge) + 2 : 0;
	int i;
	int j;
	int width = layer->w + 2 * room;
	Image out;
	Box clip = g->clip;

	/* The sail widens and narrows by a few pixels as it bends. Keep the
	 * widest buffer and pack the current rows at their actual stride. */
	if (paint->cloth.w < width || paint->cloth.h != layer->h) {
		image_new(&paint->cloth, width, layer->h);
	}
	out = paint->cloth;
	out.w = width;
	for (j = clip.y0 > y0 ? clip.y0 - y0 : 0; j < layer->h && y0 + j < clip.y1; j++) {
		float t = (float) j / (float) layer->h;
		float shift = bulge * (t * t - 0.3f) + (float) room;
		int whole = below(shift);
		u32 part = (u32) ((shift - (float) whole) * 256);

		for (i = 0; i < width; i++) {
			int from = i - whole;
			u32 right = from >= 0 && from < layer->w ? mask[j * layer->w + from] : 0;
			u32 left = from >= 1 && from <= layer->w ? mask[j * layer->w + from - 1] : 0;
			u32 m = (right * (256 - part) + left * part) >> 8;
			u32 p;

			if (!m) {
				out.px[j * width + i] = 0;
				continue;
			}
			p = layer->px[j * layer->w + (from < 0 ? 0 : from >= layer->w ? layer->w - 1 : from)];
			if (room) {
				u32 before = from >= 1 && from <= layer->w ? layer->px[j * layer->w + from - 1] : p;

				p = color_mul(color_mix(p, before, (float) part / 256), cloth_tone(paint, from, j, t));
			}
			m += m >> 7;
			out.px[j * width + i] =
				((p & 0x00ff00ffu) * m >> 8 & 0x00ff00ffu) | ((p >> 8 & 0x00ff00ffu) * m & 0xff00ff00u);
		}
	}
	image_blend(g->im, &out, x0 - room, y0, &clip, g->alpha);
}

static void shield_face(Gfx* g, ArmsPaint* paint, float x, float y, float w, u32 light, float bulge)
{
	const Arms* arms = paint->design;
	float h = w * SHIELD_TALL;
	float zoom = gfx_zoom(g);
	int x0 = below(x * g->m.a + g->m.e) - 1;
	int y0 = below(y * g->m.d + g->m.f) - 1;
	int pw = (int) (w * zoom) + 4;
	int ph = (int) (h * zoom) + 4;
	Image* layer = &paint->face;
	Gfx* l = &paint->brush;
	Places p;
	int i;
	float line = w * 0.022f;

	/* Cloth shifts pixels horizontally. The border can reach beyond the face. */
	if (y0 >= g->clip.y1 || y0 + ph <= g->clip.y0) {
		return;
	}
	if (layer->w != pw || layer->h != ph) {
		image_new(layer, pw, ph);
		free(paint->mask);
		free(paint->tone);
		paint->mask = (u8*) gfx_alloc((unsigned int) (pw * ph));
		paint->tone = (u8*) gfx_alloc((unsigned int) ((pw + 1) * ph));
	}
	else {
		memset(paint->mask, 0, (size_t) (pw * ph));
	}
	image_clear(layer, colors[arms->tincture[0]]);
	gfx_reuse(l, layer, zoom);
	l->m.e = x * g->m.a + g->m.e - (float) x0 - x * zoom;
	l->m.f = y * g->m.d + g->m.f - (float) y0 - y * zoom;
	shield_path(l, x, y, w);
	gfx_mask(l, paint->mask, pw, ph);
	if (arms->field != FIELD_PLAIN) {
		second_path(l, arms->field, x, y, w, h);
		gfx_fill(l, colors[arms->tincture[1]]);
	}
	if (arms->extra == EXTRA_CHIEF) {
		gfx_rect(l, x, y, w, h * 0.27f);
		gfx_fill(l, colors[arms->extra_tincture]);
		gfx_rect(l, x, y + h * 0.27f, w, line);
		gfx_fill(l, HEX(0x2a1a12));
	}
	else if (arms->extra == EXTRA_BORDURE) {
		shield_path(l, x, y, w);
		gfx_line(l, x, y);
		gfx_stroke(l, w * 0.17f, HEX(0x2a1a12));
		shield_path(l, x, y, w);
		gfx_line(l, x, y);
		gfx_stroke(l, w * 0.17f - line * 2, colors[arms->extra_tincture]);
	}
	place_charges(arms, x, y, w, h, &p);
	for (i = 0; i < arms->count; i++) {
		u32 c = colors[arms->charge_tincture];

		charge_path(l, arms->charge, p.x[i], p.y[i] + line, p.r);
		gfx_fill(l, color_alpha(HEX(0x1d100b), 0.45f));
		charge_path(l, arms->charge, p.x[i], p.y[i], p.r);
		gfx_fill_linear(
			l,
			p.x[i] - p.r,
			p.y[i] - p.r,
			color_mix(c, HEX(0xffffff), arms->charge_tincture <= ARGENT ? 0.3f : 0.12f),
			p.x[i] + p.r,
			p.y[i] + p.r,
			darker(c, 0.12f)
		);
	}
	/* Light from the upper left, shade on the other side. */
	gfx_rect(l, x, y, w, h);
	gfx_fill_linear(l, x, y, 0x30fff4d8u, x + w, y + h, 0x00fff4d8u);
	gfx_rect(l, x + w / 2, y, w / 2, h);
	gfx_fill_linear(l, x + w / 2, y, 0x001d100bu, x + w, y, 0x381d100bu);
	for (i = 0; i < pw * ph; i++) {
		layer->px[i] = color_mul(layer->px[i], light);
	}
	cut_to_mask(g, paint, x0, y0, bulge * zoom);
}

void arms_draw(Gfx* g, ArmsPaint* paint, float x, float y, float w, u32 light, float bulge)
{
	shield_face(g, paint, x, y, w, light, bulge);
	shield_path(g, x, y, w);
	gfx_line(g, x, y);
	gfx_stroke(g, w * 0.035f, HEX(0x2a1a12));
}

/* A small flag in the wind: the arms without their extras, moved column by column. */
void arms_banner(Gfx* g, ArmsPaint* paint, float x, float y, float w, float h, float wave, u32 light)
{
	float zoom = gfx_zoom(g);
	int pw = (int) (w * zoom) + 1;
	int ph = (int) (h * zoom) + 1;
	int x0 = below(x * g->m.a + g->m.e + 0.5f);
	int y0 = below(y * g->m.d + g->m.f + 0.5f);
	int reach = (int) (h * 0.16f * zoom) + 1;
	const Arms* arms = paint->design;
	Image* flag = &paint->flag;
	int i;
	int j;

	/* Include the full bend of the cloth and its interpolated bottom row. */
	if (x0 >= g->clip.x1 || x0 + pw <= g->clip.x0 || y0 - reach >= g->clip.y1 || y0 + ph + reach < g->clip.y0) {
		return;
	}
	if (!flag->px || paint->flag_zoom != zoom || paint->flag_w != w || paint->flag_h != h ||
		paint->flag_light != light || memcmp(arms, &paint->flag_design, sizeof(*arms)) != 0) {
		Gfx* f = &paint->brush;

		if (flag->w != pw || flag->h != ph) {
			image_new(flag, pw, ph);
		}
		image_clear(flag, colors[arms->tincture[0]]);
		gfx_reuse(f, flag, zoom);
		if (arms->field != FIELD_PLAIN) {
			second_path(f, arms->field, 0, 0, w, h);
			gfx_fill(f, colors[arms->tincture[1]]);
		}
		charge_path(f, arms->charge, w * 0.46f, h * 0.5f, h * 0.36f);
		gfx_fill(f, colors[arms->charge_tincture]);
		for (i = 0; i < pw * ph; i++) {
			flag->px[i] = color_mul(flag->px[i], light);
		}
		paint->flag_design = *arms;
		paint->flag_zoom = zoom;
		paint->flag_w = w;
		paint->flag_h = h;
		paint->flag_light = light;
	}
	for (i = 0; i < pw; i++) {
		float t = (float) i / (float) pw;
		float bend = (float) sin(wave - t * 6) * t * h * 0.16f * zoom;
		float shade = (float) cos(wave - t * 6) * t * 0.35f;
		int whole = below(bend);
		u32 part = (u32) ((bend - (float) whole) * 256);
		int first = g->clip.y0 - y0 - 1 - whole;
		int end = g->clip.y1 - y0 - 1 - whole;
		for (j = first > -1 ? first : -1; j < ph && j < end; j++) {
			int px = x0 + i;
			int py = y0 + j + 1 + whole;
			u32 above = j >= 0 ? flag->px[j * pw + i] : 0;
			u32 below = j + 1 < ph ? flag->px[(j + 1) * pw + i] : 0;
			/* The row at py lies between two rows of the flag. */
			float cover = (above ? (float) part : 0) + (below ? (float) (256 - part) : 0);
			u32 c = above && below ? color_mix(below, above, (float) part / 256) : above ? above : below;

			if (cover > 0 && px >= g->clip.x0 && px < g->clip.x1) {
				u32* d = g->im->px + py * g->im->w + px;

				c = shade > 0 ? color_mix(c, HEX(0xfff4d8), shade * 0.5f) : color_mix(c, HEX(0x1d100b), -shade);
				*d = color_mix(*d, c, cover / 256);
			}
		}
	}
}

/* ---- Relief ---- */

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
