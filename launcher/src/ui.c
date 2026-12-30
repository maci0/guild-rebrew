#include "ui.h"

#include "charter.h"
#include "effects.h"
#include "scene.h"
#include "seal.h"
#include "sound.h"
#include "text.h"

#include <emmintrin.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Columns of the text on the charter. */
#define L 130.0f
#define R 596.0f
#define COL 252.0f
#define SEAL_X 604.0f
#define SEAL_Y 602.0f
#define LIST_TOP 158.0f
#define LIST_LOW 684.0f
#define SCROLL_X 514.0f
#define SCROLL_LOW 668.0f
#define TOP_SPOTS 4

enum {
	PLAY_INITIAL,
	PLAY_BADGE,
	PLAY_CARDS,
	PLAY_ORNAMENTS
};

enum {
	ID_NONE,
	ID_TAB = 1,
	ID_LAUNCHER = 5, /* English, German */
	ID_MINIMIZE = 7,
	ID_CLOSE,
	ID_PLAY,
	ID_LANGUAGE = 10,
	ID_EDITION = 12,
	ID_SCREEN = 14,
	ID_SIZE = 16,
	ID_MISSING = 19,
	ID_RECOMMENDED,
	ID_ALL,
	ID_NO_FIX,
	ID_SLIDER = 24,
	ID_INTRO = 28,
	ID_TOOLTIPS,
	ID_INVERT,
	ID_JOIN,
	ID_MOTION,
	ID_SOUND,
	ID_FIELD = 34,
	ID_ADD = 40,
	ID_SEARCH,
	ID_SCROLL,
	ID_COPY,
	ID_FIX = 64,
	ID_GAME = 128,
	ID_OPEN = 144,
	ID_FORGET = 160,
	IDS = 176
};

typedef struct {
	int id;
	float x;
	float y;
	float w;
	float h;
} Spot;

Ui ui;

static struct {
	float zoom;
	Image stage; /* the town alone, which the river mirrors */
	Gfx controls;
	Gfx overlay;
	Gfx ornaments[PLAY_ORNAMENTS];
	float sheen;
	int card_season;
	Image paper;
	Image sheet;
	Box paper_cover;
	int cover_old;
	Image vine;
	Image initial;
	float painted_growth[FIXES_MAX];
	Image title[2]; /* in dark and in light ink */
	Arms arms;
	ArmsPaint badge;
	u32 rules;
	char code[6];
	float copy_time;
	int copied;
	Spot spot[TOP_SPOTS + 96];
	int spots;
	/* Hover and choice of each control, moving toward their targets. */
	float heat[IDS];
	float pick[IDS];
	unsigned char picked[IDS];
	float grown[FIXES_MAX];
	float turn;
	float melt;
	float press;
	double elapsed;
	float seconds;
	float blink;
	float scroll;
	float scroll_to;
	float scroll_max;
	Point mouse;
	int inside;
	Point light;
	int hover;
	int down;
	int focus;
	int keys; /* the focus shows only after a key */
	int edit;
	int caret;
	float slide; /* how far a long text has moved to the left */
	float grab;
	float shift; /* hours the player pushed the sun ahead */
	float shift_to;
	float shown_hour;
	int shown_season;
	int still_old;
	int sheet_old;
	int all_old;
	int sparkled;
	float fall; /* seconds since the first star, or -1 */
	int falling;
	float intro; /* seconds since the start, or -1 when all is in place */
	int stamped;
	float shake;
	float embers;
	float card_hour; /* of the light on the card */
	double heard;    /* when the last hover sounded */
} u;

static const char* tr(int s)
{
	return strings[s][ui.german != 0];
}

/* ---- Games and fixes ---- */

const Game* ui_game(void)
{
	int i = ui.chosen[ui.language];

	return i >= 0 && i < ui.games ? ui.game + i : 0;
}

int ui_module(void)
{
	const Game* game = ui_game();

	return game && game->exe[ui.edition][0] ? game->module[ui.edition] : -1;
}

/* For the list: without a game, show what the T&L edition would get. */
static int shown_module(void)
{
	static const int modules[2][2] = {{FIX_GOLDTL, FIX_GOLD}, {FIX_GOLDDETL, FIX_GOLDDE}};
	const Game* game = ui_game();

	return game && game->exe[ui.edition][0] ? game->module[ui.edition] : modules[ui.language][ui.edition];
}

static int offered(int fix)
{
	int m = shown_module();

	return m >= 0 && fix_table[fix].spans[m] != 0;
}

int ui_fix_active(int fix)
{
	return ui.fix_on[fix] && offered(fix);
}

static int active_fixes(void)
{
	int i;
	int n = 0;

	for (i = 0; i < fix_count; i++) {
		n += ui_fix_active(i);
	}
	return n;
}

static void read_rules(void)
{
	u32 rules = 0;
	int i;
	char legend[80];

	for (i = 0; i < fix_count; i++) {
		if (fix_table[i].rule && ui_fix_active(i)) {
			rules |= 1u << fix_table[i].bit;
		}
	}
	if (rules == u.rules && u.code[0]) {
		return;
	}
	u.rules = rules;
	u.copy_time = 0;
	arms_make(&u.arms, rules);
	arms_code(rules, u.code);
	sprintf(legend, "SIGILLVM · GILDAE · %s · ANNO · MCD · ", u.code);
	seal_shape(u.zoom, &u.arms, legend);
	u.melt = 0;
	if (u.intro >= 0 && !u.stamped) {
		seal_pour(0);
	}
}

void ui_changed(void)
{
	u.sheet_old = 1;
	if (u.zoom > 0) {
		read_rules();
	}
}

void ui_notice(int string, int bad)
{
	ui.notice = string;
	ui.notice_bad = bad;
	u.sheet_old = 1;
}

/* ---- Controls ---- */

static void spot(int id, float x, float y, float w, float h)
{
	if (u.spots < (int) (sizeof(u.spot) / sizeof(u.spot[0]))) {
		Spot* s = u.spot + u.spots++;

		s->id = id;
		s->x = x;
		s->y = y;
		s->w = w;
		s->h = h;
	}
}

static float pick(int id, int on)
{
	u.picked[id] = (unsigned char) (on != 0);
	return clampf(u.pick[id], 0, 1);
}

static float heading(Gfx* g, float y, int s)
{
	text_draw(g, FACE_LABEL, 19, L, y, ALIGN_LEFT, RUBRIC, tr(s));
	return y;
}

/* A word that belongs to a choice. The chosen one is ringed with ink. Returns where the next word starts. */
static float option(Gfx* g, int id, float x, float y, const char* s, int chosen, int faint)
{
	float w = text_width(g, FACE_BOLD, 17, s);
	float t = pick(id, chosen);
	u32 c = color_mix(FADED, INK_, clampf(t + u.heat[id], 0, 1));

	spot(id, x - 11, y - 19, w + 22, 27);
	text_draw(g, FACE_BOLD, 17, x, y, ALIGN_LEFT, faint ? color_alpha(c, 0.62f) : c, s);
	charter_circle(g, x - 11, y - 18.5f, w + 22, 25, t, color_alpha(RUBRIC, chosen ? 1 : t * 0.7f));
	if (!chosen) {
		charter_flourish(g, x, y + 5, w, u.heat[id], color_alpha(RUBRIC, 0.5f));
	}
	return x + w + 32;
}

/* An underlined word that does something at once. */
static float link_(Gfx* g, int id, int face, float size, float x, float y, const char* s)
{
	float w = text_width(g, face, size, s);
	u32 c = color_mix(LAPIS, RUBRIC, u.heat[id]);

	spot(id, x - 5, y - size, w + 10, size * 1.45f);
	text_draw(g, face, size, x, y, ALIGN_LEFT, c, s);
	gfx_move(g, x, y + 3.4f);
	gfx_quad(g, x + w * 0.5f, y + 2.6f, x + w, y + 3.6f);
	gfx_pen(g, 0.6f, 0.8f + 0.7f * u.heat[id], 0.5f, c);
	return x + w + 24;
}

static float check(Gfx* g, int id, float x, float y, const char* s, int on)
{
	float w = text_width(g, FACE_BODY, 17, s);

	spot(id, x - 6, y - 18, w + 38, 26);
	charter_tick(g, x, y - 12.5f, 14, pick(id, on), u.heat[id]);
	text_draw(g, FACE_BODY, 17, x + 25, y, ALIGN_LEFT, INK_, s);
	return x + w + 25;
}

static void slider(Gfx* g, int id, float y, int label, int value)
{
	float x = COL;
	float w = 210;
	float at = x + w * (float) value / 127;
	float r = 6.2f + 1.4f * u.heat[id];
	char text[16];
	int i;

	spot(id, x - 10, y - 17, w + 20, 25);
	text_draw(g, FACE_BODY, 17, L, y, ALIGN_LEFT, INK_, tr(label));
	for (i = 0; i <= 10; i++) {
		gfx_rect(g, x + w * (float) i / 10 - 0.4f, y - (i % 5 ? 6.5f : 8), 0.8f, i % 5 ? 3.0f : 6.0f);
	}
	gfx_fill(g, color_alpha(INK_, 0.45f));
	gfx_move(g, x, y - 5);
	gfx_line(g, x + w, y - 5);
	gfx_pen(g, 0.8f, 1, 0.8f, color_alpha(INK_, 0.7f));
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

static void field(Gfx* g, int which, float x, float y, float w, int used)
{
	int id = ID_FIELD + which;
	int on = u.edit == which;
	const char* s = ui.field[which];
	u32 line = color_mix(HEX(0x856d4f), RUBRIC, on ? 1 : u.heat[id]);
	Box keep = g->clip;
	float at = 0;

	if (on) {
		char head[FIELD_MAX];
		float spare = text_width(g, FACE_ITALIC, 18, s) - w + 2;

		/* A long text moves so that the caret stays in sight. */
		memcpy(head, s, (size_t) u.caret);
		head[u.caret] = 0;
		at = text_width(g, FACE_ITALIC, 18, head);
		u.slide = clampf(u.slide, at - w + 2, at > 14 ? at - 14 : 0);
		u.slide = clampf(u.slide, 0, spare > 0 ? spare : 0);
	}
	spot(id, x - 4, y - 19, w + 8, 26);
	gfx_rect(g, x - 3, y - 17, w + 6, 22);
	gfx_fill_linear(
		g,
		0,
		y - 17,
		color_alpha(HEX(0xffefc4), 0.12f + 0.3f * u.heat[id]),
		0,
		y + 5,
		color_alpha(HEX(0xfff3d2), on ? 0.85f : 0.55f + 0.3f * u.heat[id])
	);
	gfx_rect(g, x - 3, y + 4.5f, w + 6, on ? 1.4f : 1);
	gfx_fill(g, line);
	gfx_clip(g, x - 3, y - 17, w + 6, 24);
	text_draw(g, FACE_ITALIC, 18, x - (on ? u.slide : 0), y, ALIGN_LEFT, used || on ? INK_ : FADED, s);
	if (on && u.blink < 0.55f) {
		gfx_rect(g, x + at - u.slide + 0.4f, y - 14, 1.3f, 18);
		gfx_fill(g, RUBRIC);
	}
	g->clip = keep;
}

/* ---- Pages ---- */

/* The same corner of the town for both editions. Light belongs to one of them only. */
static void card(Gfx* g, float x, float y, float size, int classic)
{
	Matrix keep = g->m;

	gfx_translate(g, x, y);
	gfx_scale(g, size, size);
	gfx_picture(g, scene_card(classic, classic ? 12.0f : u.card_hour), 0, 0);
	g->m = keep;
}

const char* ui_rules_code(void)
{
	return u.code;
}

void ui_copy_result(int success)
{
	u.copied = success;
	u.copy_time = 2;
	u.sheet_old = 1;
	if (success) {
		sound_play(SOUND_TICK, 0.45f, -0.3f);
		if (ui.motion) {
			fx_gold(ui.page == PAGE_PLAY ? 180.0f : 559.0f, ui.page == PAGE_PLAY ? 524.0f : 204.0f, 12, 38);
		}
	}
}

static void badge(Gfx* g, float cx, float y, float w)
{
	charter_mantling(g, cx, y, w);
	u.badge.design = &u.arms;
	arms_draw(g, &u.badge, cx - w / 2, y, w, HEX(0xffffff), 0);
}

static void rule_seal(Gfx* g, int compact)
{
	float cx = compact ? 559.0f : 180.0f;
	float baseline = compact ? 235.0f : 518.0f;
	float x = COL;
	float action = 387;
	int label = compact ? S_COPY : S_COPY_CODE;
	const char* word;

	if (u.copy_time > 0) {
		label = u.copied ? S_COPIED : S_RETRY;
	}
	word = tr(label);
	if (compact) {
		badge(g, cx, 173, 32);
		x = cx;
		action = cx - text_width(g, FACE_BODY, 15, word) / 2;
	}
	else {
		text_draw(g, FACE_LABEL, 19, COL, baseline, ALIGN_LEFT, RUBRIC, tr(S_RULES));
		x += text_width(g, FACE_LABEL, 19, tr(S_RULES)) + 13;
	}
	text_draw(g, FACE_BOLD, compact ? 16.0f : 19.0f, x, baseline, compact ? ALIGN_CENTER : ALIGN_LEFT, INK_, u.code);
	link_(g, ID_COPY, FACE_BODY, 15, action, baseline + (compact ? 20 : 0), word);
}

static float play_sheen(void)
{
	return u.inside ? clampf((u.mouse.x - 60) / 900, 0, 1) : 0.35f + 0.2f * (float) sin(u.seconds * 0.4f);
}

static float card_x(int i)
{
	return L + 5 + (float) i * 240;
}

/* The three ornaments occupy separate rows. Keep the two miniatures
 * together because scene_card uses the same canvas for both. */
static void play_art(void* data, int part)
{
	const Gfx* page = (const Gfx*) data;
	Gfx* g = u.ornaments + part;
	const Game* game = ui_game();
	int i;

	gfx_reuse(g, page->im, page->zoom);
	g->m = page->m;
	g->alpha = page->alpha;
	if (part == PLAY_INITIAL) {
		charter_initial(g, L, 122, 76, tr(S_INITIAL), u.sheen, &u.initial);
		return;
	}
	if (part == PLAY_BADGE) {
		badge(g, 180, 508, 48);
		return;
	}
	for (i = 0; i < 2; i++) {
		float cx = card_x(i);
		float t = clampf(u.pick[ID_EDITION + i], 0, 1);
		float lift = u.heat[ID_EDITION + i];
		int gone = game && !game->exe[i][0];

		charter_frame(g, cx, 256, SCENE_CARD_W, SCENE_CARD_H, t, u.sheen);
		card(g, cx, 256, 1, i == EDITION_CLASSIC);
		if (t < 0.99f || gone) {
			gfx_rect(g, cx, 256, SCENE_CARD_W, SCENE_CARD_H);
			gfx_fill(g, color_alpha(HEX(0xe9d8b2), gone ? 0.72f : 0.42f * (1 - t) * (1 - lift * 0.8f)));
		}
	}
}

static void page_play(Gfx* g)
{
	static const char* const sizes[3] = {"800 × 600", "1024 × 768", "1152 × 864"};
	const Game* game = ui_game();
	float x;
	int i;

	u.sheen = play_sheen();
	u.card_season = ui.season;
	gfx_each(play_art, g, PLAY_ORNAMENTS);
	text_block(g, FACE_ITALIC, 18, L + 86, 137, R - L - 86, 21.5f, INK_, tr(S_PREAMBLE), 1);

	heading(g, 230, S_LANGUAGE);
	x = option(g, ID_LANGUAGE, COL, 230, "English", ui.language == ENGLISH, ui.chosen[ENGLISH] < 0);
	option(g, ID_LANGUAGE + 1, x, 230, "Deutsch", ui.language == GERMAN, ui.chosen[GERMAN] < 0);

	for (i = 0; i < 2; i++) {
		float cx = card_x(i);
		float w = SCENE_CARD_W;
		float t = pick(ID_EDITION + i, ui.edition == i);
		int gone = game && !game->exe[i][0];

		spot(ID_EDITION + i, cx - 6, 247, w + 12, 150);
		text_draw(
			g,
			FACE_BOLD,
			18,
			cx,
			366,
			ALIGN_LEFT,
			color_mix(INK_, RUBRIC, t),
			tr(i == EDITION_TL ? S_TL : S_CLASSIC)
		);
		text_block(
			g,
			FACE_BODY,
			14.5f,
			cx,
			384,
			w,
			16.5f,
			color_mix(FADED, INK_, t),
			gone ? tr(S_NO_EDITION) : tr(i == EDITION_TL ? S_TL_TEXT : S_CLASSIC_TEXT),
			1
		);
	}

	heading(g, 438, S_SCREEN);
	x = option(g, ID_SCREEN, COL, 438, tr(S_FULL), ui.set[SET_FULL], 0);
	option(g, ID_SCREEN + 1, x, 438, tr(S_WINDOW), !ui.set[SET_FULL], 0);
	heading(g, 474, S_SIZE);
	for (x = COL, i = 0; i < 3; i++) {
		x = option(g, ID_SIZE + i, x, 474, sizes[i], ui.set[SET_SIZE] == i, 0) - 4;
	}

	rule_seal(g, 0);
	{
		char blazon[200];
		int lines;

		arms_blazon(&u.arms, ui.german, blazon);
		lines = text_block(g, FACE_ITALIC, 16, COL, 539, 250, 18, INK_, blazon, 1);
		text_block(
			g,
			FACE_BODY,
			14.5f,
			COL,
			541 + (float) lines * 18,
			250,
			16.5f,
			FADED,
			tr(u.rules ? S_RULES_TEXT : S_RULES_NONE),
			1
		);
	}
}

static void play_line(Gfx* g)
{
	const Game* game = ui_game();
	const char* word = tr(S_PLAY);
	float w = text_width(g, FACE_TITLE, 52, word);
	float x = 508 - w;
	float hot = u.heat[ID_PLAY];
	char text[160];
	u32 c = INK_;
	int link = 0;

	spot(ID_PLAY, x - 12, 610, 700 - x, 74);
	if (ui.state == STATE_IDLE && ui.notice >= 0) {
		strcpy(text, tr(ui.notice));
		c = ui.notice_bad ? RUBRIC : INK_;
	}
	else if (ui.state != STATE_IDLE) {
		strcpy(text, tr(ui.state == STATE_STARTING ? S_STARTING : S_RUNNING));
	}
	else if (!game) {
		if (ui.searching) {
			strcpy(text, tr(S_SEARCHING));
		}
		else {
			static const char* const names[2][2] = {{"English", "Englisch"}, {"German", "Deutsch"}};

			sprintf(text, tr(S_MISSING), names[ui.language][ui.german]);
			link = 1;
		}
		c = RUBRIC;
	}
	else if (!game->exe[ui.edition][0]) {
		strcpy(text, tr(S_NO_EDITION));
		c = RUBRIC;
	}
	else if (ui_module() < 0) {
		strcpy(text, tr(game->wrapped ? S_WRAPPED : S_UNKNOWN));
	}
	else {
		int n = active_fixes();

		sprintf(text, tr(n == 0 ? S_READY_NONE : n == 1 ? S_READY_ONE : S_READY), n);
	}
	{
		int lines = text_block(g, FACE_BODY, 15.5f, L, 0, x - L - 24, 18, c, text, 0);
		float y = 658 - (float) (lines - 1 + link) * 18;

		text_block(g, FACE_BODY, 15.5f, L, y, x - L - 24, 18, c, text, 1);
		if (link) {
			link_(g, ID_MISSING, FACE_BODY, 15.5f, L, 660, tr(S_MISSING_LINK));
		}
	}
	text_draw(g, FACE_TITLE, 52, x, 660, ALIGN_LEFT, color_mix(game ? INK_ : FADED, RUBRIC, hot), word);
	charter_flourish(g, x, 670, 508 - x, 1, color_alpha(RUBRIC, 0.35f + 0.65f * hot));
}

static void fade_edge(float y0, float y1)
{
	/* The list sinks into the parchment from y0, where it shows, to y1, where it is gone. */
	int a = (int) (((y0 < y1 ? y0 : y1) - SHEET_Y) * u.zoom);
	int b = (int) (((y0 < y1 ? y1 : y0) - SHEET_Y) * u.zoom);
	int from = (int) ((117 - SHEET_X) * u.zoom);
	int to = (int) ((606 - SHEET_X) * u.zoom);
	int y;
	int x;

	for (y = a; y < b && y < u.sheet.h; y++) {
		float t = (float) (y - a) / (float) (b - a);
		u32* o = u.sheet.px + y * u.sheet.w;
		const u32* p = u.paper.px + y * u.sheet.w;

		if (y0 > y1) {
			t = 1 - t;
		}
		for (x = from; x < to; x++) {
			o[x] = color_mix(o[x], p[x], t);
		}
	}
}

static void scroll_bar(Gfx* g, float top, float low)
{
	float share = (low - top) / (low - top + u.scroll_max);
	float h = (low - top) * share;
	float y = top + (low - top - h) * (u.scroll_max > 0 ? u.scroll / u.scroll_max : 0);

	if (u.scroll_max < 1) {
		return;
	}
	spot(ID_SCROLL, SCROLL_X - 7, top, 14, low - top);
	gfx_rect(g, SCROLL_X - 0.4f, top, 0.8f, low - top);
	gfx_fill(g, color_alpha(INK_, 0.35f));
	gfx_move(g, SCROLL_X, y);
	gfx_quad(g, SCROLL_X + 0.5f, y + h / 2, SCROLL_X - 0.2f, y + h);
	gfx_pen(g, 1.6f, 4.7f + 1.4f * u.heat[ID_SCROLL], 1.6f, RUBRIC);
}

static void page_fixes(Gfx* g)
{
	char text[80];
	float x;
	float y;
	int pass;
	int i;
	Box keep = g->clip;

	sprintf(text, tr(S_FIXES_ON), active_fixes(), fix_count);
	text_draw(g, FACE_BODY, 17, L, 134, ALIGN_LEFT, INK_, text);
	x = R - 4 - text_width(g, FACE_BODY, 16, tr(S_RECOMMENDED)) - text_width(g, FACE_BODY, 16, tr(S_ALL)) -
		text_width(g, FACE_BODY, 16, tr(S_NONE)) - 48;
	x = link_(g, ID_RECOMMENDED, FACE_BODY, 16, x, 134, tr(S_RECOMMENDED));
	x = link_(g, ID_ALL, FACE_BODY, 16, x, 134, tr(S_ALL));
	link_(g, ID_NO_FIX, FACE_BODY, 16, x, 134, tr(S_NONE));
	rule_seal(g, 1);

	gfx_clip(g, 118, LIST_TOP - 10, 490, LIST_LOW - LIST_TOP + 10);
	y = LIST_TOP + 14 - u.scroll;
	for (pass = 0; pass < 2; pass++) {
		heading(g, y, pass ? S_RULE : S_COMFORT);
		text_draw(
			g,
			FACE_ITALIC,
			15.5f,
			L + text_width(g, FACE_LABEL, 19, tr(pass ? S_RULE : S_COMFORT)) + 12,
			y,
			ALIGN_LEFT,
			FADED,
			""
		);
		text_draw(g, FACE_ITALIC, 15.5f, L, y + 19, ALIGN_LEFT, FADED, tr(pass ? S_RULE_TEXT : S_COMFORT_TEXT));
		y += 46;
		for (i = 0; i < fix_count; i++) {
			const Fix* f = fix_table + i;
			int id = ID_FIX + i;
			int can = offered(i);
			float wide = 348;
			int lines;
			float h;

			if (f->rule != pass) {
				continue;
			}
			lines = text_block(g, FACE_BODY, 15, L + 28, y, wide, 17.5f, 0, f->text[ui.german], 0);
			h = 22 + (float) lines * 17.5f;
			if (y > LIST_TOP - 40 - h && y < LIST_LOW + 30) {
				float heat = u.heat[id];
				u32 c = can ? INK_ : FADED;

				if (can) {
					float top = y - 17 < LIST_TOP - 8 ? LIST_TOP - 8 : y - 17;
					float end = y - 17 + h > LIST_LOW ? LIST_LOW : y - 17 + h;

					if (end > top + 6) {
						spot(id, L - 6, top, wide + 40, end - top);
					}
				}
				if (heat > 0.01f) {
					gfx_round(g, L - 8, y - 18, wide + 44, h + 1, 5);
					gfx_fill(g, color_alpha(HEX(0xfff6dc), 0.55f * heat));
				}
				charter_tick(g, L, y - 13, 15, can ? pick(id, ui.fix_on[i]) : 0, heat);
				text_draw(
					g,
					FACE_BOLD,
					17,
					L + 28,
					y,
					ALIGN_LEFT,
					color_mix(c, RUBRIC, heat * 0.8f),
					f->title[ui.german]
				);
				if (!can) {
					text_draw(
						g,
						FACE_ITALIC,
						14,
						L + 28 + text_width(g, FACE_BOLD, 17, f->title[ui.german]) + 10,
						y,
						ALIGN_LEFT,
						FADED,
						tr(S_NOT_HERE)
					);
				}
				text_block(
					g,
					FACE_BODY,
					15,
					L + 28,
					y + 18.5f,
					wide,
					17.5f,
					color_mix(FADED, INK_, can ? 0.35f + 0.5f * heat : 0),
					f->text[ui.german],
					1
				);
			}
			y += h + 10;
		}
		y += 16;
	}
	u.scroll_max = y + u.scroll - LIST_LOW - 6;
	if (u.scroll_max < 0) {
		u.scroll_max = 0;
	}
	g->clip = keep;
	fade_edge(LIST_TOP + 4, LIST_TOP - 10);
	fade_edge(LIST_LOW - 20, LIST_LOW);
	scroll_bar(g, LIST_TOP, SCROLL_LOW);
}

static void page_settings(Gfx* g)
{
	const Game* game = ui_game();
	float x;

	heading(g, 136, S_SOUND);
	slider(g, ID_SLIDER, 162, S_MASTER, ui.set[SET_MASTER]);
	slider(g, ID_SLIDER + 1, 192, S_MUSIC, ui.set[SET_MUSIC]);
	slider(g, ID_SLIDER + 2, 222, S_EFFECTS, ui.set[SET_EFFECTS]);
	slider(g, ID_SLIDER + 3, 252, S_SPEECH, ui.set[SET_SPEECH]);

	heading(g, 296, S_HABITS);
	check(g, ID_INTRO, L, 322, tr(S_INTRO), ui.set[SET_INTRO]);
	check(g, ID_TOOLTIPS, L, 350, tr(S_TOOLTIPS), ui.set[SET_TOOLTIPS]);
	check(g, ID_INVERT, L, 378, tr(S_INVERT), ui.set[SET_INVERT]);

	heading(g, 422, S_NETWORK);
	text_draw(g, FACE_BODY, 17, L, 450, ALIGN_LEFT, INK_, tr(S_NAME));
	field(g, FIELD_NAME, COL - 28, 450, 130, 1);
	text_draw(g, FACE_BODY, 17, COL + 118, 450, ALIGN_LEFT, INK_, tr(S_FAMILY));
	x = COL + 118 + text_width(g, FACE_BODY, 17, tr(S_FAMILY)) + 12;
	field(g, FIELD_FAMILY, x, 450, R - 8 - x, 1);
	check(g, ID_JOIN, L, 484, tr(S_JOIN), ui.join);
	text_draw(g, FACE_BODY, 17, L + 25, 514, ALIGN_LEFT, ui.join ? INK_ : FADED, tr(S_ADDRESS));
	x = L + 25 + text_width(g, FACE_BODY, 17, tr(S_ADDRESS)) + 10;
	field(g, FIELD_ADDRESS, x, 514, 150, ui.join);
	x += 170;
	text_draw(g, FACE_BODY, 17, x, 514, ALIGN_LEFT, ui.join ? INK_ : FADED, tr(S_PORT));
	field(g, FIELD_PORT, x + text_width(g, FACE_BODY, 17, tr(S_PORT)) + 10, 514, 52, ui.join);

	heading(g, 558, S_LAUNCHER);
	check(g, ID_MOTION, L, 584, tr(S_MOTION), ui.motion);
	check(g, ID_SOUND, COL + 118, 584, tr(S_SOUNDS), ui.sound);
	if (!game) {
		text_block(g, FACE_ITALIC, 15.5f, L, 608, 370, 18, RUBRIC, tr(S_NEEDS_GAME), 1);
	}
}

/* A folder on one line. If it is too long, folders in the middle give way. */
static void draw_path(Gfx* g, float x, float y, float width, u32 color, const char* folder)
{
	char text[280];
	const char* tail_ = folder;

	if (text_width(g, FACE_BODY, 15, folder) <= width || strlen(folder) < 4) {
		text_draw(g, FACE_BODY, 15, x, y, ALIGN_LEFT, color, folder);
		return;
	}
	for (tail_ = strchr(folder + 3, '\\'); tail_; tail_ = strchr(tail_ + 1, '\\')) {
		sprintf(text, "%.3s…%s", folder, tail_);
		if (text_width(g, FACE_BODY, 15, text) <= width) {
			text_draw(g, FACE_BODY, 15, x, y, ALIGN_LEFT, color, text);
			return;
		}
	}
	text_draw_fit(g, FACE_BODY, 15, x, y, width, color, folder);
}

static void page_games(Gfx* g)
{
	float y = 176;
	float pitch;
	int i;

	text_draw(g, FACE_ITALIC, 16, L, 134, ALIGN_LEFT, FADED, tr(S_GAMES_TEXT));
	if (!ui.games) {
		charter_frame(g, L + 92, 176, 1.32f * SCENE_CARD_W, 1.32f * SCENE_CARD_H, 1, 0.5f);
		card(g, L + 92, 176, 1.32f, 0);
		text_draw(
			g,
			FACE_LABEL,
			26,
			(L + R) / 2,
			350,
			ALIGN_CENTER,
			INK_,
			tr(ui.searching ? S_SEARCHING : S_GAMES_EMPTY)
		);
		text_block(g, FACE_BODY, 17, L + 40, 380, R - L - 80, 21, INK_, tr(S_GAMES_HOW), 1);
		y = 470;
	}
	/* Many games share the room above the seal: their rows lose the third line. */
	pitch = ui.games > 5 ? 340.0f / (float) ui.games : 74;
	for (i = 0; i < ui.games; i++) {
		const Game* game = ui.game + i;
		static const char* const shops[3] = {"", "GOG", "Steam"};
		int id = ID_GAME + i;
		int known = game->module[0] >= 0 || game->module[1] >= 0;
		/* One copy starts: the chosen one of the chosen language. */
		int used = ui.language == game->language && ui.chosen[game->language] == i;
		float t = pick(id, used);
		float heat = u.heat[id];
		float right = R - 6 - text_width(g, FACE_BODY, 15, tr(S_OPEN));
		float links = game->by_hand ? right - text_width(g, FACE_BODY, 15, tr(S_FORGET)) - 20 : right;
		const char* title = game->language == GERMAN ? "Die Gilde · Gold-Edition" : "The Guild · Gold Edition";
		char line[200];

		spot(id, L - 6, y - 18, R - L + 4, pitch - 6);
		if (i) {
			gfx_move(g, L + 56, y - 24);
			gfx_line(g, R - 4, y - 24);
			gfx_stroke(g, 0.7f, color_alpha(HEX(0x856d4f), 0.34f));
		}
		if (heat > 0.01f) {
			gfx_round(g, L - 8, y - 20, R - L + 8, pitch - 7, 5);
			gfx_fill(g, color_alpha(HEX(0xfff6dc), 0.55f * heat));
		}
		/* The language as a small initial, gilded on the copy that starts. */
		charter_frame(g, L + 4, y - 14, 34, 34, t, 0.5f);
		gfx_rect(g, L + 4, y - 14, 34, 34);
		gfx_fill_linear(g, L, y - 14, HEX(0x2b659a), L + 34, y + 20, HEX(0x173a60));
		text_draw(
			g,
			FACE_TITLE,
			24,
			L + 21,
			y + 11.5f,
			ALIGN_CENTER,
			PARCHMENT,
			game->language == GERMAN ? "DE" : "EN"
		);
		text_draw(g, FACE_BOLD, 18, L + 56, y, ALIGN_LEFT, color_mix(INK_, RUBRIC, heat * 0.8f), title);
		if (used) {
			float at = L + 56 + text_width(g, FACE_BOLD, 18, title) + 13;

			if (at + 25 + text_width(g, FACE_ITALIC, 15.5f, tr(S_IN_USE)) < links) {
				text_draw(
					g,
					FACE_ITALIC,
					15.5f,
					at + 15,
					y,
					ALIGN_LEFT,
					color_alpha(RUBRIC, clampf(t, 0, 1)),
					tr(S_IN_USE)
				);
			}
			gfx_move(g, at, y - 6);
			gfx_quad(g, at + 2.4f, y - 3.4f, at + 3.8f, y - 0.6f);
			gfx_quad(g, at + 6, y - 7.6f, at + 11.4f, y - 13.4f);
			gfx_pen(g, 1.2f, 2.8f, 0.8f, color_alpha(RUBRIC, clampf(t, 0, 1)));
		}
		draw_path(g, L + 56, y + 19, R - L - 62, color_mix(FADED, INK_, 0.5f), game->folder);
		if (pitch > 60) {
			if (game->broken_paths) {
				text_draw_fit(g, FACE_ITALIC, 15, L + 56, y + 37, R - L - 62, RUBRIC, tr(S_REPAIR));
			}
			else {
				sprintf(
					line,
					"%s%s%s · %s",
					shops[game->shop],
					game->shop ? " · " : "",
					game->exe[0][0] && game->exe[1][0] ? tr(S_BOTH) : tr(game->exe[EDITION_TL][0] ? S_TL : S_CLASSIC),
					tr(known           ? S_KNOWN
					   : game->wrapped ? S_STEAM
									   : S_STRANGE)
				);
				text_draw_fit(g, FACE_BODY, 15, L + 56, y + 37, R - L - 62, FADED, line);
			}
		}
		link_(g, ID_OPEN + i, FACE_BODY, 15, right, y, tr(S_OPEN));
		if (game->by_hand) {
			link_(g, ID_FORGET + i, FACE_BODY, 15, links, y, tr(S_FORGET));
		}
		y += pitch;
	}
	charter_rule(g, L, y - 14, R - L);
	{
		float x = link_(g, ID_ADD, FACE_LABEL, 20, L, y + 20, tr(S_ADD));

		if (ui.searching) {
			text_draw(g, FACE_LABEL, 20, x, y + 20, ALIGN_LEFT, FADED, tr(S_SEARCHING));
		}
		else {
			link_(g, ID_SEARCH, FACE_LABEL, 20, x, y + 20, tr(S_SEARCH));
		}
	}
}

static void tabs(Gfx* g)
{
	float size = 26;
	float w[PAGES];
	float sum = 0;
	float gap;
	float x = L;
	int i;

	for (i = 0; i < PAGES; i++) {
		w[i] = text_width(g, FACE_TITLE, size, tr(S_TAB_PLAY + i));
		sum += w[i];
	}
	gap = clampf((R - 40 - L - sum) / 3, 12, 40);
	for (i = 0; i < PAGES; i++) {
		float t = pick(ID_TAB + i, ui.page == i);
		float heat = u.heat[ID_TAB + i];

		spot(ID_TAB + i, x - gap / 2, 56, w[i] + gap, 44);
		text_draw(
			g,
			FACE_TITLE,
			size,
			x,
			84,
			ALIGN_LEFT,
			color_mix(color_mix(FADED, INK_, heat), RUBRIC, t),
			tr(S_TAB_PLAY + i)
		);
		charter_flourish(g, x - 2, 93, w[i] + 4, ui.page == i ? t : 0, RUBRIC);
		x += w[i] + gap;
	}
}

static void focus_ring(Gfx* g)
{
	int i;

	if (!u.keys || !u.focus) {
		return;
	}
	for (i = 0; i < u.spots; i++) {
		const Spot* s = u.spot + i;

		if (s->id == u.focus) {
			float x;
			float y;
			float inset = s->id == ID_PLAY ? 2.0f : -1.0f;
			float w = s->id == ID_PLAY ? 508 - s->x : s->w - 2 * inset;
			float h = s->h - 2 * inset;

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
			return;
		}
	}
}

static void draw_vine(Gfx* g)
{
	int redraw = !u.vine.px;
	int i;

	/* A negative growth value delays a leaf. It still looks like growth zero. */
	for (i = 0; i < fix_count; i++) {
		float growth = clampf(u.grown[i], 0, 1);

		if (growth != u.painted_growth[i]) {
			u.painted_growth[i] = growth;
			redraw = 1;
		}
	}
	if (redraw) {
		charter_vine(g, u.painted_growth, fix_count);
		if (!u.vine.px) {
			image_new(&u.vine, (int) ((L - SHEET_X) * u.zoom), u.sheet.h);
		}
		image_copy(&u.vine, &u.sheet, 0);
	}
	else {
		image_copy(&u.sheet, &u.vine, 0);
	}
}

static void draw_sheet(void)
{
	Gfx g;
	int i;

	u.cover_old = 1;
	memset(u.picked, 0, sizeof(u.picked));
	u.spots = TOP_SPOTS;
	image_copy(&u.sheet, &u.paper, 0);
	gfx_begin(&g, &u.sheet, u.zoom);
	gfx_translate(&g, -SHEET_X, -SHEET_Y);
	draw_vine(&g);
	tabs(&g);
	charter_rule(&g, L, 106, R - L);
	g.alpha = smooth(clampf(u.turn, 0, 1));
	switch (ui.page) {
	case PAGE_PLAY:
		page_play(&g);
		break;
	case PAGE_FIXES:
		page_fixes(&g);
		break;
	case PAGE_SETTINGS:
		page_settings(&g);
		break;
	default:
		page_games(&g);
		break;
	}
	g.alpha = 1;
	if (ui.page != PAGE_FIXES) {
		play_line(&g);
	}
	else {
		spot(ID_PLAY, SEAL_X - SEAL_R, SEAL_Y - SEAL_R, SEAL_R * 2, SEAL_R * 2);
	}
	focus_ring(&g);
	gfx_end(&g);
	for (i = 0; i < u.spots; i++) {
		if (u.spot[i].id == u.focus) {
			return;
		}
	}
	u.focus = 0;
}

/* Check the finished sheet once per redraw. */
static Box covered_paper(int ox, int oy)
{
	float z = u.zoom;
	Box b = box_make((int) (48 * z), (int) (48 * z), (int) (616 * z), (int) (682 * z));
	Box paper = box_make(b.x0 - ox, b.y0 - oy, b.x1 - ox, b.y1 - oy);

	return image_hides_back(&u.sheet, paper) ? b : box_make(0, 0, 0, 0);
}

/* ---- The window around the charter ---- */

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
		if (!image_new(u.title + i, (int) (430 * u.zoom), (int) (124 * u.zoom))) {
			return;
		}
		gfx_begin(&g, u.title + i, u.zoom);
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
	scene_title(u.title, 707, 32);
}

static void top_spots(void)
{
	static const Spot fixed[TOP_SPOTS] = {
		{ID_LAUNCHER, 1036, 12, 34, 28},
		{ID_LAUNCHER + 1, 1072, 12, 34, 28},
		{ID_MINIMIZE, 1118, 10, 34, 32},
		{ID_CLOSE, 1156, 10, 34, 32}
	};

	memcpy(u.spot, fixed, sizeof(fixed));
	if (u.spots < TOP_SPOTS) {
		u.spots = TOP_SPOTS;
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
			color_alpha(c, 0.82f + 0.18f * clampf(on + u.heat[ID_LAUNCHER + i], 0, 1)),
			i ? "DE" : "EN"
		);
		if (ui.german == i) {
			charter_flourish(g, x - 11, 38, 22, 1, c);
		}
	}
	gfx_rect(g, 1070.6f, 19, 0.8f, 14);
	gfx_fill(g, color_alpha(c, 0.4f));
	for (i = 0; i < 2; i++) {
		float heat = u.heat[ID_MINIMIZE + i];

		if (heat > 0.01f && !shadow) {
			gfx_ellipse(g, 1135 + (float) i * 38, 26, 14, 14);
			gfx_fill(g, color_alpha(i ? HEX(0xb3261e) : c, i ? heat : heat * 0.22f));
		}
	}
	gfx_move(g, 1128, 30);
	gfx_quad(g, 1135, 28.6f, 1142, 29.8f);
	gfx_pen(g, 1.4f, 2.3f, 1.2f, c);
	c = shadow ? c : color_mix(c, HEX(0xfff4e0), u.heat[ID_CLOSE]);
	gfx_move(g, 1167, 20);
	gfx_quad(g, 1172, 26, 1179, 32);
	gfx_pen(g, 1.4f, 2.4f, 1.2f, c);
	gfx_move(g, 1179, 20);
	gfx_quad(g, 1173, 27, 1167, 32.4f);
	gfx_pen(g, 1.4f, 2.4f, 1.2f, c);
	if (u.keys && u.focus >= ID_LAUNCHER && u.focus <= ID_CLOSE) {
		static const float mid[4] = {1053, 1089, 1135, 1173};
		float a;

		for (a = 0; a < 6.28f; a += 0.45f) {
			gfx_ellipse(g, mid[u.focus - ID_LAUNCHER] + 17 * (float) cos(a), 26 + 17 * (float) sin(a), 1.2f, 1.2f);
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

#ifdef _MSC_VER
#define LIGHT_INLINE __forceinline
#else
#define LIGHT_INLINE
#endif

static LIGHT_INLINE __m128i light_four(__m128i source, __m128i light, __m128i warm)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i opaque = _mm_set1_epi32((int) 0xff000000u);
	__m128i low, high;

	/* Light fits in nine bits. Shift it by seven and warmth by
	 * one so the high product gives (light * warmth) >> 8.
	 * Unpack each source byte into the high byte for the same scale. */
	light = _mm_or_si128(_mm_slli_epi32(light, 7), _mm_slli_epi32(light, 23));
	low = _mm_mulhi_epu16(_mm_unpacklo_epi32(light, light), warm);
	high = _mm_mulhi_epu16(_mm_unpackhi_epi32(light, light), warm);
	low = _mm_mulhi_epu16(_mm_unpacklo_epi8(zero, source), low);
	high = _mm_mulhi_epu16(_mm_unpackhi_epi8(zero, source), high);
	return _mm_or_si128(_mm_packus_epi16(low, high), opaque);
}

/* By night a candle near the mouse lights the parchment. */
static void candle(Image* frame, const Box* clip, int ox, int oy, float gloom, const Box* direct)
{
	float flash = scene_flash() * gloom;
	float z = u.zoom;
	float cx = u.inside && u.mouse.x < 760 ? u.mouse.x : 420;
	float cy = u.inside && u.mouse.x < 760 ? u.mouse.y : 330;
	float flicker = 1 + (noise1(u.seconds * 5, 91) - 0.5f) * 0.07f * gloom;
	float least = 1 - 0.4f * gloom + 0.3f * flash;
	/* Candlelight is amber: little green is missing, much blue. */
	u32 warm_red = (u32) (256 + 10 * gloom);
	u32 warm_green = (u32) (256 - 17 * gloom);
	u32 warm_blue = (u32) (256 - 52 * gloom);
	Box b = box_cut(*clip, box_make(ox, oy, ox + u.sheet.w, oy + u.sheet.h));
	const __m128i warm = _mm_slli_epi16(
		_mm_set_epi16(
			0,
			(short) warm_red,
			(short) warm_green,
			(short) warm_blue,
			0,
			(short) warm_red,
			(short) warm_green,
			(short) warm_blue
		),
		1
	);
	const __m128i threshold = _mm_set1_epi32(199);
	int x;
	int y;

	for (y = b.y0; y < b.y1; y++) {
		const u32* s = u.sheet.px + (y - oy) * u.sheet.w;
		u32* o = frame->px + y * frame->w;
		float dy = ((float) y / z - cy) / 230;
		int from = 0;
		int to = 0;

		for (x = b.x0; x < b.x1; x += 16) {
			int i;
			int end = x + 16 < b.x1 ? x + 16 : b.x1;
			float dx = ((float) (x + 16) / z - cx) / 230;
			float k = least + (1.05f - least) * flicker / (1 + (dx * dx + dy * dy) * 0.95f);

			int delta;
			int base;
			__m128i levels;
			__m128i step;

			to = (int) (k * 65536);
			if (x == b.x0) {
				dx = ((float) x / z - cx) / 230;
				from = (int) ((least + (1.05f - least) * flicker / (1 + (dx * dx + dy * dy) * 0.95f)) * 65536);
			}
			/* Keep four extra bits until the final shift. Bias falling spans
			 * so division by 16 still truncates toward zero. */
			delta = to - from;
			base = 16 * from + (delta < 0 ? 15 : 0);
			levels = _mm_set_epi32(base + 3 * delta, base + 2 * delta, base + delta, base);
			step = _mm_set1_epi32(4 * delta);
			if (direct && x >= direct->x0 && x < direct->x1) {
				for (i = x; i < x + 16; i += 4) {
					__m128i source = _mm_loadu_si128((const __m128i*) (s + (i - ox)));
					__m128i lit = light_four(source, _mm_srli_epi32(levels, 12), warm);

					_mm_storeu_si128((__m128i*) (o + i), lit);
					levels = _mm_add_epi32(levels, step);
				}
				from = to;
				continue;
			}
			for (i = x; i + 4 <= end; i += 4) {
				__m128i cover = _mm_loadu_si128((const __m128i*) (s + (i - ox)));
				__m128i mask = _mm_cmpgt_epi32(_mm_srli_epi32(cover, 24), threshold);
				__m128i light = _mm_srli_epi32(levels, 12);
				__m128i source, lit;

				levels = _mm_add_epi32(levels, step);
				if (!_mm_movemask_epi8(mask)) {
					continue;
				}
				source = _mm_loadu_si128((const __m128i*) (o + i));
				lit = light_four(source, light, warm);
				_mm_storeu_si128(
					(__m128i*) (o + i),
					_mm_or_si128(_mm_and_si128(mask, lit), _mm_andnot_si128(mask, source))
				);
			}
			for (; i < end; i++) {
				u32 c = o[i];
				u32 cover = s[i - ox] >> 24;
				u32 l = (u32) (from + (to - from) * (i - x) / 16) >> 8;
				u32 red;
				u32 green;
				u32 blue;

				if (cover < 200) {
					continue;
				}
				red = (c >> 16 & 255) * (l * warm_red >> 8) >> 8;
				green = (c >> 8 & 255) * (l * warm_green >> 8) >> 8;
				blue = (c & 255) * (l * warm_blue >> 8) >> 8;
				o[i] = 0xff000000u | (red > 255 ? 255 : red) << 16 | (green > 255 ? 255 : green) << 8 |
					   (blue > 255 ? 255 : blue);
			}
			from = to;
		}
	}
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
	Image sheet = u.sheet;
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
		image_compose(c->frame, &u.stage, &sheet, c->x, c->y, left);
		image_compose(c->frame, &u.stage, &sheet, c->x, c->y, right);
	}
	else {
		direct = 0;
		image_compose(c->frame, &u.stage, &sheet, c->x, c->y, rows);
	}
	rows.y1 = rows.y1 < c->edge ? rows.y1 : c->edge;
	if (rows.y1 > rows.y0 && c->gloom >= 0.04f) {
		candle(c->frame, &rows, c->x, c->y, c->gloom, direct);
	}
	/* The first 48 units contain the entire button row, including the focus ring. */
	if (c->controls && !rows.y0 && rows.x1 > 1000 * u.zoom) {
		gfx_reuse(&u.controls, c->frame, u.zoom);
		u.controls.clip = rows;
		draw_top(&u.controls);
	}
}

/* The fall from the stars is long once and short at every other start. */
static float fall_time(void)
{
	return ui.met ? 2.4f : 5.0f;
}

#define UNROLL 0.95f
#define POUR 0.78f
#define STAMP 1.3f

static void draw_seal(Gfx* g, int ox, int oy)
{
	if (u.stamped || u.intro < 0) {
		seal_ribbon(g, SEAL_X, SEAL_Y, &u.arms, u.seconds);
	}
	seal_draw(g, SEAL_X + (float) ox / u.zoom, SEAL_Y + (float) oy / u.zoom, u.press);
}

/* On partial redraws the seal is stationary and no sparks cover it.
 * Preserve each clip's original path coverage, including the overlap. */
static void previous_seal(void* data)
{
	const Compose* c = (const Compose*) data;

	gfx_reuse(&u.overlay, c->frame, u.zoom);
	u.overlay.clip = c->previous;
	draw_seal(&u.overlay, 0, 0);
}

Retained ui_paint(Image* frame)
{
	Retained keep = {{0, 0, 0, 0}, {0, 0, 0, 0}};
	Box part[3];
	Box left;
	Box top;
	const Box* side[3] = {0, 0, 0};
	int parts = 0;
	int i;
	float z = u.zoom;
	float hour = (float) fmod(ui.hour + u.shift, 24);
	int sparkles = fx_over_alive();
	float open = u.intro >= 0 && u.intro < UNROLL ? 1 - u.intro / UNROLL : 0;
	float edge_y = SCENE_H;
	int ox = 0;
	int oy = 0;

	if (z <= 0) {
		return keep;
	}
	if (u.still_old || (float) fabs(hour - u.shown_hour) > 0.05f || ui.season != u.shown_season) {
		u.shown_hour = hour;
		u.shown_season = ui.season;
		scene_paint(z, hour, ui.season);
		if (u.still_old) {
			draw_title();
		}
		u.still_old = 0;
		u.all_old = 1;
	}
	if (u.fall >= 0) {
		float t = clampf(u.fall / fall_time(), 0, 1);

		if (!u.falling) {
			/* The stars take over the color of the sky, which this step paints. */
			scene_step(0, 0);
			u.falling = 1;
			scene_fall_open();
		}
		/* It starts at rest, rushes and settles. */
		t = t * t * t * (t * (6 * t - 15) + 10);
		scene_fall(frame, &u.stage, &u.arms, FALL_H * (1 - t));
		u.all_old = 1;
		return keep;
	}
	scene_clock((int) hour, u.shift_to > 0 ? (int) ((hour - (float) below(hour)) * 60) : ui.minute);
	top_spots();
	if (u.sheet_old) {
		draw_sheet();
		u.sheet_old = 0;
		u.all_old = 1;
	}
	if (u.intro >= 0 || u.shake > 0 || sparkles || u.sparkled || (ui.motion && scene_gloom() > 0.04f)) {
		u.all_old = 1;
	}
	u.sparkled = sparkles;
	if (open > 0) {
		edge_y = 64 + (SCENE_H - 34 - 64) * (1 - open * open * open);
	}
	if (u.shake > 0) {
		ox = (int) (z * 5 * u.shake * (float) sin(u.shake * 47));
		oy = (int) (z * 6 * u.shake * (float) cos(u.shake * 53));
	}
	if (u.all_old) {
		part[parts++] = box_make(0, 0, frame->w, frame->h);
		u.all_old = 0;
	}
	else {
		/* Draw the left edge with the town, then the top edge with the seal.
		 * The bottom strip overlaps both pairs and samples their reflections. */
		left = box_make(0, 0, (int) (48 * z), frame->h);
		top = box_make(left.x1, 0, (int) (618 * z), (int) (42 * z));
		side[0] = &left;
		side[1] = &top;
		part[parts++] = box_make((int) (616 * z), 0, frame->w, frame->h);
		part[parts++] = box_make((int) (510 * z), (int) (506 * z), (int) (618 * z), frame->h);
		part[parts++] = box_make((int) (46 * z), (int) (682 * z), (int) (512 * z), frame->h);
		keep.paper = box_make(left.x1, top.y1, part[1].x0, part[2].y0);
		keep.above_seal = box_make(part[1].x0, top.y1, part[0].x0, part[1].y0);
	}
	/* The seal can be drawn by a worker. Finish lighting it before the scene jobs begin. */
	if (u.intro < 0 || u.intro > POUR) {
		seal_light(
			u.light,
			u.melt,
			ui.state == STATE_STARTING ? 0.6f + 0.4f * (float) sin(u.seconds * 6)
			: u.melt < 1               ? 1 - u.melt
									   : u.heat[ID_PLAY] * 0.55f
		);
	}
	for (i = 0; i < parts; i++) {
		Gfx* g = &u.overlay;
		Gfx s;
		Compose c;
		Box sky;

		c.controls = !sparkles && !open;
		c.frame = frame;
		c.gloom = scene_gloom();
		c.x = (int) (SHEET_X * z) + ox;
		c.y = (int) (SHEET_Y * z) + oy;
		c.edge = (int) (edge_y * z);
		gfx_begin(&s, &u.stage, z);
		s.clip = box_cut(part[i], box_make(0, 0, u.stage.w, u.stage.h));
		c.direct = box_make(0, 0, 0, 0);
		if (parts == 1 && c.gloom >= 0.04f && !open && !u.shake) {
			if (u.cover_old) {
				u.paper_cover = covered_paper(c.x, c.y);
				u.cover_old = 0;
			}
			if (!box_empty(&u.paper_cover)) {
				/* The candle interpolates in groups of 16 from the left edge of the sheet. */
				c.direct = u.paper_cover;
				c.direct.x0 = c.x + (c.direct.x0 - c.x + 15) / 16 * 16;
				c.direct.x1 -= (c.direct.x1 - c.x) % 16;
				/* Reflections still need the lower part of the town. */
				sky = u.paper_cover;
				sky.y1 = (int) (REFLECTION_TOP * z);
				s.covered = &sky;
			}
		}
		if (i) {
			c.previous = part[i - 1];
		}
		scene_live(&s, side[i], &u.arms, i == 0, i ? previous_seal : 0, compose, &c);
		gfx_end(&s);
		/* On partial frames previous_seal handles both clips. The nearest
		 * corner (512, 682) is beyond the ribbons and the round shadow. */
		if (parts > 1) {
			continue;
		}
		gfx_reuse(g, frame, z);
		if (open > 0) {
			charter_roll(g, edge_y, 5 + 15 * open);
		}
		if (u.intro < 0 || u.intro > POUR) {
			Matrix keep = g->m;

			gfx_translate(g, (float) ox / z, (float) oy / z);
			draw_seal(g, ox, oy);
			if (u.intro > STAMP - 0.2f && !u.stamped) {
				/* The shadow of the matrix as it comes down. */
				float t = (u.intro - STAMP + 0.2f) / 0.2f;
				float r = SEAL_R * (1.9f - 0.95f * t);

				gfx_ellipse(g, SEAL_X + 40 * (1 - t), SEAL_Y + 50 * (1 - t), r, r);
				gfx_fill(g, color_alpha(HEX(0x120806), 0.12f + 0.5f * t * t));
			}
			g->m = keep;
		}
		fx_over(g);
		if (!c.controls) {
			draw_top(g);
		}
	}
	return keep;
}

/* ---- Time ---- */

static int find(float x, float y)
{
	int i;

	if (seal_hit(x - SEAL_X, y - SEAL_Y)) {
		return ID_PLAY;
	}
	/* Later spots lie on top. */
	for (i = u.spots - 1; i >= 0; i--) {
		const Spot* s = u.spot + i;

		if (x >= s->x && x < s->x + s->w && y >= s->y && y < s->y + s->h) {
			return s->id;
		}
	}
	return ID_NONE;
}

static int approach(float* v, float to, float step)
{
	if (*v == to) {
		return 0;
	}
	*v = *v < to ? (*v + step > to ? to : *v + step) : (*v - step < to ? to : *v - step);
	return 1;
}

/* The view falls from the stars to the river. */
static void fall(float seconds)
{
	if (u.fall == 0) {
		sound_play(SOUND_STAR, 0.7f, 0);
	}
	u.fall += seconds;
	if (u.fall >= fall_time()) {
		u.fall = -1;
		u.all_old = 1;
		scene_fall_close();
	}
}

/* The charter unrolls, wax drops on it, and the seal comes down. */
static void opening(float seconds)
{
	u.shake = clampf(u.shake - seconds * 3.2f, 0, 1);
	if (u.intro < 0) {
		return;
	}
	if (u.intro == 0) {
		sound_play(SOUND_UNROLL, 0.7f, -0.4f);
	}
	if (u.intro < POUR && u.intro + seconds >= POUR) {
		sound_play(SOUND_POUR, 0.7f, 0);
	}
	u.intro += seconds;
	if (!u.stamped && u.intro > POUR) {
		seal_pour(clampf((u.intro - POUR) / (STAMP - POUR - 0.12f), 0, 1));
		if (u.intro > STAMP) {
			u.stamped = 1;
			u.code[0] = 0;
			read_rules();
			u.melt = 0.45f;
			u.shake = 1;
			sound_play(SOUND_STAMP, 0.9f, 0);
			fx_gold(SEAL_X, SEAL_Y, 130, 330);
			fx_splash(700, WATER_Y + 34);
			scene_bells();
		}
	}
	if (u.intro > STAMP + 1) {
		u.intro = -1;
	}
}

/* A new gold leaf glitters, and hot wax throws embers. */
static void sparkle(float seconds)
{
	u.embers += seconds * (u.melt < 1 ? 90 : ui.state == STATE_STARTING ? 60 : u.heat[ID_PLAY] * 16);
	if (u.intro >= 0 && !u.stamped) {
		u.embers = 0;
	}
	while (u.embers > 1) {
		float a = noise1(u.seconds * 31 + u.embers * 7, 5) * 12.6f;

		u.embers -= 1;
		fx_ember(SEAL_X + SEAL_R * 0.86f * (float) cos(a), SEAL_Y + SEAL_R * 0.86f * (float) sin(a));
	}
}

int ui_tick(float seconds)
{
	int i;
	int moved = 0;
	int sheet = 0;
	Point to;

	seconds = clampf(seconds, 0, 0.1f);
	if (u.copy_time > 0) {
		u.copy_time -= seconds;
		sheet = u.copy_time <= 0;
	}
	/* The page may have moved under a mouse that stands still. */
	if (u.inside && !u.down) {
		u.hover = find(u.mouse.x, u.mouse.y);
	}
	if (ui.motion) {
		u.elapsed += seconds;
		u.seconds = (float) u.elapsed;
		scene_step(seconds, u.inside ? &u.mouse : 0);
		scene_sound(ui.state == STATE_IDLE ? 1.0f : 0.5f);
		if (u.fall >= 0) {
			fall(seconds);
			return 1;
		}
		opening(seconds);
		sparkle(seconds);
	}
	else if (u.intro >= 0) {
		u.fall = -1;
		u.intro = -1;
		u.stamped = 1;
	}
	else {
		scene_sound(0);
	}
	for (i = 1; i < IDS; i++) {
		int on = i == u.hover || (u.keys && i == u.focus);
		int m = approach(u.heat + i, on ? 1.0f : 0.0f, seconds * (on ? 9 : 5));

		m |= approach(u.pick + i, u.picked[i] ? 1.0f : 0.0f, seconds * (u.picked[i] ? 4 : 8));
		moved |= m;
		if (m && !(i >= ID_LAUNCHER && i <= ID_CLOSE)) {
			sheet = 1;
		}
	}
	for (i = 0; i < fix_count; i++) {
		float was = u.grown[i];

		sheet |= approach(u.grown + i, ui_fix_active(i) ? 1.0f : 0.0f, seconds * 3);
		if (was < 0 && u.grown[i] >= 0 && ui.motion && ui_fix_active(i)) {
			Point p = charter_leaf(i, fix_count);

			fx_gold(p.x, p.y, 12, 46);
			sound_play(SOUND_LEAF, 0.16f, sound_pan(p.x));
		}
	}
	sheet |= approach(&u.turn, 1, seconds * 5);
	moved |= approach(&u.melt, 1, seconds * (u.intro >= 0 ? 4 : 1.4f));
	moved |= approach(&u.press, u.down == ID_PLAY && u.hover == ID_PLAY ? 1.0f : 0.0f, seconds * 9);
	if (u.shift != u.shift_to) {
		moved |= approach(&u.shift, u.shift_to, seconds * 2.4f);
	}
	if (scene_hole_closed()) {
		/* Time ran slower near the hole: outside, the night is over. */
		u.shift_to = u.shift + (float) fmod(31.5f - (float) fmod(ui.hour + u.shift, 24), 24);
		ui_notice(S_HOLE, 0);
	}
	if (u.shift >= 24) {
		u.shift -= 24;
		u.shift_to -= 24;
	}
	u.scroll_to = clampf(u.scroll_to, 0, u.scroll_max);
	if ((float) fabs(u.scroll_to - u.scroll) > 0.3f) {
		u.scroll += (u.scroll_to - u.scroll) * clampf(seconds * 16, 0, 1);
		sheet = 1;
	}
	else if (u.scroll != u.scroll_to) {
		u.scroll = u.scroll_to;
		sheet = 1;
	}
	if (u.edit >= 0) {
		float b = u.blink;

		u.blink = (float) fmod(u.blink + seconds, 1.1f);
		if ((b < 0.55f) != (u.blink < 0.55f)) {
			sheet = 1;
		}
	}
	/* The sun crosses the card with the mouse and rests in the late afternoon. */
	if (ui.page == PAGE_PLAY || !ui.games) {
		float hour = 17.3f;

		if (u.inside && u.hover == ID_EDITION + EDITION_TL) {
			hour = 5.9f + 15 * clampf((u.mouse.x - L - 5) / SCENE_CARD_W, 0, 1);
		}
		if ((float) fabs(hour - u.card_hour) > 0.03f) {
			u.card_hour += (hour - u.card_hour) * clampf(seconds * 7, 0, 1);
			sheet = 1;
		}
	}
	/* The lamp follows the mouse, or stands at the upper left. */
	to.x = u.inside ? u.mouse.x - SEAL_X : -210;
	to.y = u.inside ? u.mouse.y - SEAL_Y : -250;
	if ((float) fabs(to.x - u.light.x) + (float) fabs(to.y - u.light.y) > 1) {
		float k = clampf(seconds * 10, 0, 1);

		u.light.x += (to.x - u.light.x) * k;
		u.light.y += (to.y - u.light.y) * k;
		moved = 1;
	}
	if (sheet) {
		u.sheet_old = 1;
	}
	/* Vertical motion still moves the light across the town and wax.
	 * Only the horizontal position moves the gold on the sheet. */
	if (ui.page == PAGE_PLAY && u.inside && moved) {
		if (u.sheen != play_sheen() || u.card_season != ui.season) {
			u.sheet_old = 1;
		}
		u.all_old = 1;
	}
	return moved || sheet || ui.state == STATE_STARTING;
}

/* ---- Input ---- */

static void go(int page)
{
	int i;

	if (page == ui.page) {
		return;
	}
	sound_play(SOUND_PAGE, 0.5f, -0.4f);
	ui.page = page;
	u.turn = 0;
	u.scroll = 0;
	u.scroll_to = 0;
	u.scroll_max = 0;
	u.edit = -1;
	/* The quill fills in the new page from the top. */
	for (i = ID_LANGUAGE; i < IDS; i++) {
		u.pick[i] = i >= ID_FIX && i < ID_GAME ? -0.07f * (float) (i - ID_FIX) : -0.3f;
	}
	u.sheet_old = 1;
}

static Command set_slider(void)
{
	int i = u.down - ID_SLIDER;
	int v = (int) (clampf((u.mouse.x - COL) / 210, 0, 1) * 127 + 0.5f);

	if (ui.set[SET_MASTER + i] != v) {
		if (ui.set[SET_MASTER + i] / 6 != v / 6) {
			/* The bead clicks louder as the volume grows. */
			sound_play(SOUND_SLIDE, 0.15f + 0.5f * (float) v / 127, sound_pan(u.mouse.x));
		}
		ui.set[SET_MASTER + i] = v;
		u.sheet_old = 1;
	}
	return CMD_NONE;
}

static void set_scroll(void)
{
	float low = SCROLL_LOW;
	float share = (low - LIST_TOP) / (low - LIST_TOP + u.scroll_max);
	float h = (low - LIST_TOP) * share;

	u.scroll_to = clampf((u.mouse.y - u.grab - LIST_TOP) / (low - LIST_TOP - h), 0, 1) * u.scroll_max;
}

void ui_mouse(float x, float y)
{
	int i;

	u.mouse.x = x;
	u.mouse.y = y;
	u.inside = 1;
	if (u.down >= ID_SLIDER && u.down < ID_SLIDER + 4) {
		set_slider();
		return;
	}
	if (u.down == ID_SCROLL) {
		set_scroll();
		return;
	}
	i = find(x, y);
	if (i != u.hover && i && u.elapsed - u.heard > 0.05) {
		sound_play(SOUND_HOVER, i == ID_PLAY ? 0.9f : 0.55f, sound_pan(x));
		u.heard = u.elapsed;
	}
	u.hover = i;
}

void ui_mouse_leave(void)
{
	u.inside = 0;
	if (!u.down) {
		u.hover = 0;
	}
}

int ui_hot(void)
{
	int what = u.hover ? ON_NOTHING : scene_at(u.mouse.x, u.mouse.y);

	return u.hover != 0 || what == ON_LIGHT || (ui.motion && what != ON_NOTHING);
}

static void edit(int which)
{
	if (u.edit != which) {
		u.slide = 0;
	}
	u.edit = which;
	u.caret = (int) strlen(ui.field[which]);
	u.blink = 0;
	u.sheet_old = 1;
}

static void place_caret(void)
{
	/* The caret goes to the letter under the mouse. */
	Gfx g;
	int i;
	const char* s = ui.field[u.edit];
	int n = (int) strlen(s);
	float best = 1e6f;
	float x = 0;

	for (i = 0; i < u.spots; i++) {
		if (u.spot[i].id == ID_FIELD + u.edit) {
			x = u.spot[i].x + 4 - u.slide;
		}
	}
	gfx_begin(&g, &u.sheet, u.zoom);
	for (i = 0; i <= n; i++) {
		char head[FIELD_MAX];
		float d;

		if ((s[i] & 0xc0) == 0x80) {
			continue;
		}
		memcpy(head, s, (size_t) i);
		head[i] = 0;
		d = (float) fabs(x + text_width(&g, FACE_ITALIC, 18, head) - u.mouse.x);
		if (d < best) {
			best = d;
			u.caret = i;
		}
	}
	gfx_end(&g);
}

/* Any key or click ends the fall. */
static int land(void)
{
	if (u.fall < 0) {
		return 0;
	}
	u.fall = fall_time();
	return 1;
}

static void tick(int on)
{
	sound_play(on ? SOUND_TICK : SOUND_UNTICK, 0.6f, -0.5f);
}

static Command activate(int id)
{
	int i;

	u.sheet_old = 1;
	if (u.intro >= 0) {
		u.intro = u.stamped ? -1 : STAMP;
	}
	if (id != ID_PLAY && ui.notice >= 0 && !(id >= ID_TAB && id < ID_TAB + PAGES)) {
		ui.notice = -1;
	}
	if (id >= ID_FIX && id < ID_FIX + fix_count) {
		int f = id - ID_FIX;
		Point p = charter_leaf(f, fix_count);

		ui.fix_on[f] ^= 1;
		sound_play(ui.fix_on[f] ? SOUND_TICK : SOUND_UNTICK, 0.6f, -0.5f);
		if (ui.motion && ui.fix_on[f]) {
			/* Gold flies from the tick to its leaf. */
			for (i = 0; i < u.spots; i++) {
				if (u.spot[i].id == id) {
					fx_stream(L + 8, u.spot[i].y + 12, p.x, p.y, HEX(0xffc84a));
				}
			}
			u.grown[f] = -1.7f;
		}
		else if (ui.motion) {
			fx_gold(p.x, p.y, 6, 20);
		}
		read_rules();
		return CMD_SAVE;
	}
	if (id >= ID_GAME && id < ID_GAME + ui.games) {
		int g = id - ID_GAME;

		sound_play(SOUND_CIRCLE, 0.6f, -0.4f);
		ui.chosen[ui.game[g].language] = g;
		ui.language = ui.game[g].language;
		read_rules();
		return CMD_SELECT;
	}
	if (id >= ID_OPEN && id < ID_OPEN + ui.games) {
		ui.target = id - ID_OPEN;
		return CMD_OPEN;
	}
	if (id >= ID_FORGET && id < ID_FORGET + ui.games) {
		ui.target = id - ID_FORGET;
		return CMD_FORGET;
	}
	if (id >= ID_FIELD && id < ID_FIELD + FIELDS_) {
		edit(id - ID_FIELD);
		return CMD_NONE;
	}
	if (id >= ID_TAB && id < ID_TAB + PAGES) {
		go(id - ID_TAB);
		return CMD_NONE;
	}
	switch (id) {
	case ID_LAUNCHER:
	case ID_LAUNCHER + 1:
		if (ui.german != id - ID_LAUNCHER) {
			sound_play(SOUND_PAGE, 0.4f, 0.6f);
			ui.german = id - ID_LAUNCHER;
			u.turn = 0.2f;
			u.still_old = 1;
		}
		return CMD_SAVE;
	case ID_MINIMIZE:
		return CMD_MINIMIZE;
	case ID_COPY:
		return CMD_COPY_CODE;
	case ID_CLOSE:
		return CMD_CLOSE;
	case ID_PLAY:
		if (ui.state != STATE_IDLE) {
			return CMD_NONE;
		}
		if (!ui_game()) {
			go(PAGE_GAMES);
			return CMD_NONE;
		}
		if (!ui_game()->exe[ui.edition][0]) {
			go(PAGE_PLAY);
			return CMD_NONE;
		}
		ui.notice = -1;
		sound_play(SOUND_STAMP, 0.9f, 0);
		sound_play(SOUND_FANFARE, 0.6f, 0.2f);
		if (ui.motion) {
			u.shake = 0.8f;
			fx_gold(SEAL_X, SEAL_Y, 120, 300);
			scene_celebrate(&u.arms, 9);
		}
		return CMD_PLAY;
	case ID_LANGUAGE:
	case ID_LANGUAGE + 1:
		sound_play(SOUND_CIRCLE, 0.6f, -0.5f);
		ui.language = id - ID_LANGUAGE;
		read_rules();
		return CMD_SELECT;
	case ID_EDITION:
	case ID_EDITION + 1:
		sound_play(SOUND_CIRCLE, 0.6f, -0.5f);
		ui.edition = id - ID_EDITION;
		read_rules();
		return CMD_SAVE;
	case ID_SCREEN:
	case ID_SCREEN + 1:
		sound_play(SOUND_CIRCLE, 0.6f, -0.5f);
		ui.set[SET_FULL] = id == ID_SCREEN;
		return CMD_SAVE;
	case ID_SIZE:
	case ID_SIZE + 1:
	case ID_SIZE + 2:
		sound_play(SOUND_CIRCLE, 0.6f, -0.5f);
		ui.set[SET_SIZE] = id - ID_SIZE;
		return CMD_SAVE;
	case ID_MISSING:
	case ID_ADD:
		sound_play(SOUND_PRESS, 0.6f, -0.5f);
		return CMD_ADD;
	case ID_SEARCH:
		sound_play(SOUND_PRESS, 0.6f, -0.3f);
		return CMD_SEARCH;
	case ID_RECOMMENDED:
	case ID_ALL:
	case ID_NO_FIX:
		sound_play(SOUND_PRESS, 0.6f, -0.5f);
		for (i = 0; i < fix_count; i++) {
			int was = ui.fix_on[i];

			ui.fix_on[i] = (unsigned char) (id == ID_ALL || (id == ID_RECOMMENDED && fix_table[i].on));
			if (!was && ui.fix_on[i]) {
				u.grown[i] = -0.12f * (float) i - 0.02f;
			}
		}
		read_rules();
		return CMD_SAVE;
	case ID_INTRO:
		ui.set[SET_INTRO] = !ui.set[SET_INTRO];
		tick(ui.set[SET_INTRO]);
		return CMD_SAVE;
	case ID_TOOLTIPS:
		ui.set[SET_TOOLTIPS] = !ui.set[SET_TOOLTIPS];
		tick(ui.set[SET_TOOLTIPS]);
		return CMD_SAVE;
	case ID_INVERT:
		ui.set[SET_INVERT] = !ui.set[SET_INVERT];
		tick(ui.set[SET_INVERT]);
		return CMD_SAVE;
	case ID_JOIN:
		ui.join = !ui.join;
		tick(ui.join);
		return CMD_SAVE;
	case ID_SOUND:
		ui.sound = !ui.sound;
		sound_on(ui.sound);
		tick(ui.sound);
		return CMD_SAVE;
	case ID_MOTION:
		ui.motion = !ui.motion;
		tick(ui.motion);
		return CMD_SAVE;
	default:
		return CMD_NONE;
	}
}

Command ui_press(void)
{
	int was = u.edit;

	if (land()) {
		return CMD_NONE;
	}

	u.keys = 0;
	u.hover = find(u.mouse.x, u.mouse.y);
	u.down = u.hover;
	u.focus = u.hover;
	if (was >= 0 && u.hover != ID_FIELD + was) {
		u.edit = -1;
		u.sheet_old = 1;
	}
	if (u.hover >= ID_FIELD && u.hover < ID_FIELD + FIELDS_) {
		edit(u.hover - ID_FIELD);
		place_caret();
		u.down = 0;
		return CMD_NONE;
	}
	if (u.hover >= ID_SLIDER && u.hover < ID_SLIDER + 4) {
		return set_slider();
	}
	if (u.hover == ID_SCROLL) {
		float low = SCROLL_LOW;
		float h = (low - LIST_TOP) * (low - LIST_TOP) / (low - LIST_TOP + u.scroll_max);
		float y = LIST_TOP + (low - LIST_TOP - h) * u.scroll / (u.scroll_max > 0 ? u.scroll_max : 1);

		u.grab = u.mouse.y >= y && u.mouse.y < y + h ? u.mouse.y - y : h / 2;
		set_scroll();
		return CMD_NONE;
	}
	if (!u.hover) {
		int what = scene_at(u.mouse.x, u.mouse.y);

		if (what == ON_LIGHT) {
			if (scene_ink() > 0.9f && ui.motion) {
				scene_hole();
				return CMD_NONE;
			}
			sound_play(SOUND_CHIME, 0.4f, sound_pan(u.mouse.x));
			u.shift_to += 3;
			return CMD_NONE;
		}
		if (what != ON_NOTHING && ui.motion) {
			scene_click(what, u.mouse.x, u.mouse.y, &u.arms);
			return CMD_NONE;
		}
		return CMD_DRAG;
	}
	return CMD_NONE;
}

Command ui_release(void)
{
	int id = u.down;

	u.down = 0;
	if (id >= ID_SLIDER && id < ID_SLIDER + 4) {
		u.hover = find(u.mouse.x, u.mouse.y);
		return CMD_SAVE;
	}
	if (id == ID_SCROLL) {
		u.hover = find(u.mouse.x, u.mouse.y);
		return CMD_NONE;
	}
	if (id && id == find(u.mouse.x, u.mouse.y)) {
		return activate(id);
	}
	return CMD_NONE;
}

void ui_wheel(float notches)
{
	u.scroll_to = clampf(u.scroll_to - notches * 72, 0, u.scroll_max);
}

int ui_editing(void)
{
	return u.edit >= 0;
}

static void show_focus(void)
{
	/* Bring a row that is partly out of the list into view. */
	int i;

	if (ui.page != PAGE_FIXES || u.focus < ID_FIX || u.focus >= ID_GAME) {
		return;
	}
	for (i = 0; i < u.spots; i++) {
		const Spot* s = u.spot + i;

		if (s->id == u.focus) {
			if (s->y < LIST_TOP + 20) {
				u.scroll_to = u.scroll - 90;
			}
			else if (s->y + s->h > LIST_LOW - 40) {
				u.scroll_to = u.scroll + 90;
			}
		}
	}
	u.scroll_to = clampf(u.scroll_to, 0, u.scroll_max);
}

static void step_focus(int by)
{
	/* The sheet comes first, the buttons of the window last. */
	int n = u.spots;
	int at = -1;
	int i;

	if (n <= TOP_SPOTS) {
		return;
	}
	for (i = 0; i < n; i++) {
		if (u.spot[i].id == u.focus) {
			at = i;
		}
	}
	if (at < 0) {
		at = by > 0 ? TOP_SPOTS - 1 : TOP_SPOTS;
	}
	do {
		at = (at + by + n) % n;
	} while (u.spot[at].id == ID_SCROLL);
	u.focus = u.spot[at].id;
	u.keys = 1;
	u.sheet_old = 1;
	show_focus();
	if (u.focus >= ID_FIELD && u.focus < ID_FIELD + FIELDS_) {
		edit(u.focus - ID_FIELD);
	}
	else {
		u.edit = -1;
	}
}

static Command edit_key(Key key)
{
	char* s = ui.field[u.edit];
	int n = (int) strlen(s);
	int from = u.caret;
	int to = u.caret;

	u.blink = 0;
	u.sheet_old = 1;
	switch (key) {
	case KEY_LEFT:
		while (u.caret > 0 && (s[--u.caret] & 0xc0) == 0x80) {
		}
		return CMD_NONE;
	case KEY_RIGHT:
		while (u.caret < n && (s[++u.caret] & 0xc0) == 0x80) {
		}
		return CMD_NONE;
	case KEY_HOME:
		u.caret = 0;
		return CMD_NONE;
	case KEY_END:
		u.caret = n;
		return CMD_NONE;
	case KEY_BACKSPACE:
		while (from > 0 && (s[--from] & 0xc0) == 0x80) {
		}
		break;
	case KEY_DELETE:
		while (to < n && (s[++to] & 0xc0) == 0x80) {
		}
		break;
	default:
		return CMD_NONE;
	}
	memmove(s + from, s + to, (size_t) (n - to + 1));
	u.caret = from;
	return from == to ? CMD_NONE : CMD_SAVE;
}

Command ui_type(const char* utf8)
{
	static const int most[FIELDS_] = {20, 20, 63, 5};
	char* s;
	int n;
	int letters = 0;
	int i;
	Command done = CMD_NONE;

	if (u.edit < 0) {
		return CMD_NONE;
	}
	s = ui.field[u.edit];
	for (i = 0; s[i]; i++) {
		letters += (s[i] & 0xc0) != 0x80;
	}
	while (*utf8) {
		const char* from = utf8;
		u32 c = utf8_next(&utf8);
		int bytes = (int) (utf8 - from);
		int ok;

		if (u.edit == FIELD_PORT) {
			ok = c >= '0' && c <= '9';
		}
		else if (u.edit == FIELD_ADDRESS) {
			ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '.' || c == '-';
		}
		else {
			/* The game draws the letters of code page 1252. */
			ok = c >= ' ' && c != '"' && c != ';' && c != 127 && c < 256 && !(c > 127 && c < 160);
		}
		n = (int) strlen(s);
		if (!ok || letters >= most[u.edit] || n + bytes >= FIELD_MAX) {
			continue;
		}
		memmove(s + u.caret + bytes, s + u.caret, (size_t) (n - u.caret + 1));
		memcpy(s + u.caret, from, (size_t) bytes);
		u.caret += bytes;
		letters++;
		sound_play(SOUND_TYPE, 0.5f, -0.4f);
		done = CMD_SAVE;
	}
	u.blink = 0;
	u.sheet_old = 1;
	return done;
}

Command ui_key(Key key)
{
	if (land()) {
		return CMD_NONE;
	}
	switch (key) {
	case KEY_TAB:
		step_focus(1);
		return CMD_NONE;
	case KEY_BACKTAB:
		step_focus(-1);
		return CMD_NONE;
	case KEY_NEXT_PAGE:
		go((ui.page + 1) % PAGES);
		return CMD_NONE;
	case KEY_LAST_PAGE:
		go((ui.page + PAGES - 1) % PAGES);
		return CMD_NONE;
	case KEY_ESCAPE:
		if (u.edit >= 0) {
			u.edit = -1;
		}
		u.keys = 0;
		u.focus = 0;
		u.sheet_old = 1;
		return CMD_NONE;
	case KEY_ENTER:
		if (u.edit >= 0) {
			u.edit = -1;
			u.sheet_old = 1;
			return CMD_NONE;
		}
		return activate(u.keys && u.focus ? u.focus : ID_PLAY);
	default:
		break;
	}
	if (u.edit >= 0) {
		return edit_key(key);
	}
	if (u.focus >= ID_SLIDER && u.focus < ID_SLIDER + 4 && (key == KEY_LEFT || key == KEY_RIGHT)) {
		int* v = ui.set + SET_MASTER + u.focus - ID_SLIDER;

		*v = (int) clampf((float) (*v + (key == KEY_LEFT ? -6 : 6)), 0, 127);
		u.sheet_old = 1;
		return CMD_SAVE;
	}
	switch (key) {
	case KEY_SPACE:
		return u.keys && u.focus ? activate(u.focus) : CMD_NONE;
	case KEY_LEFT:
	case KEY_UP:
		step_focus(-1);
		break;
	case KEY_RIGHT:
	case KEY_DOWN:
		step_focus(1);
		break;
	case KEY_PAGE_UP:
		u.scroll_to = clampf(u.scroll_to - 380, 0, u.scroll_max);
		break;
	case KEY_PAGE_DOWN:
		u.scroll_to = clampf(u.scroll_to + 380, 0, u.scroll_max);
		break;
	case KEY_HOME:
		u.scroll_to = 0;
		break;
	case KEY_END:
		u.scroll_to = u.scroll_max;
		break;
	default:
		break;
	}
	return CMD_NONE;
}

/* ---- Start and end ---- */

void ui_init(void)
{
	int i;

	gfx_prepare();
	memset(&ui, 0, sizeof(ui));
	memset(&u, 0, sizeof(u));
	ui.motion = 1;
	ui.sound = 1;
	ui.chosen[0] = -1;
	ui.chosen[1] = -1;
	ui.notice = -1;
	ui.hour = 12;
	ui.season = SUMMER;
	ui.set[SET_MASTER] = 127;
	ui.set[SET_MUSIC] = 40;
	ui.set[SET_EFFECTS] = 64;
	ui.set[SET_SPEECH] = 68;
	ui.set[SET_FULL] = 1;
	ui.set[SET_SIZE] = 1;
	ui.set[SET_TOOLTIPS] = 1;
	strcpy(ui.field[FIELD_ADDRESS], "127.0.0.1");
	strcpy(ui.field[FIELD_PORT], "7531");
	for (i = 0; i < fix_count && i < FIXES_MAX; i++) {
		ui.fix_on[i] = fix_table[i].on;
	}
	u.edit = -1;
	u.card_hour = 17.3f;
	u.melt = 1;
	u.shown_hour = -1;
	u.light.x = -210;
	u.light.y = -250;
	for (i = 0; i < fix_count; i++) {
		/* The leaves turn gold one by one once the seal is on. */
		u.grown[i] = -4.4f - 0.09f * (float) i;
	}
}

int ui_zoom(float zoom)
{
	image_free(&u.vine);
	image_free(&u.initial);
	u.zoom = zoom;
	u.still_old = 1;
	u.sheet_old = 1;
	u.code[0] = 0;
	if (!charter_paint(&u.paper, zoom) || !image_new(&u.sheet, u.paper.w, u.paper.h) ||
		!image_new(&u.stage, (int) (SCENE_W * zoom + 0.5f), (int) (SCENE_H * zoom + 0.5f))) {
		u.zoom = 0;
		return 0;
	}
	read_rules();
	u.melt = 1;
	return 1;
}

void ui_free(void)
{
	int i;

	for (i = 0; i < PLAY_ORNAMENTS; i++) {
		gfx_end(u.ornaments + i);
	}
	arms_end(&u.badge);
	gfx_end(&u.controls);
	gfx_end(&u.overlay);
	image_free(&u.vine);
	image_free(&u.initial);
	image_free(&u.stage);
	scene_free();
	image_free(&u.paper);
	image_free(&u.sheet);
	image_free(u.title);
	image_free(u.title + 1);
	seal_free();
	text_unload();
}

int ui_stale(void)
{
	return u.sheet_old || u.still_old || u.all_old;
}

int ui_lively(void)
{
	return u.fall >= 0 || u.intro >= 0 || u.melt < 1 || ui.state == STATE_STARTING || scene_lively();
}
