#include "view.h"

#include <math.h>

float play_sheen(void)
{
	return view.inside ? clampf((view.mouse.x - 60) / 900, 0, 1) : 0.35f + 0.2f * (float) sin(view.seconds * 0.4f);
}

static float card_x(int i)
{
	return TEXT_LEFT + 5 + (float) i * 240;
}

/* The three ornaments occupy separate rows. Keep the two miniatures
 * together because scene_card uses the same canvas for both. */
static void play_art(void* data, int part)
{
	const Gfx* page = (const Gfx*) data;
	Gfx* g = view.ornaments + part;
	const Game* game = ui_game();
	int i;

	gfx_reuse(g, page->im, page->zoom);
	g->m = page->m;
	g->alpha = page->alpha;
	if (part == PLAY_INITIAL) {
		charter_initial(g, TEXT_LEFT, 122, 76, tr(S_INITIAL), view.sheen, &view.initial);
		return;
	}
	if (part == PLAY_BADGE) {
		badge(g, 180, 508, 48);
		return;
	}
	for (i = 0; i < 2; i++) {
		float cx = card_x(i);
		float t = clampf(view.pick[ID_EDITION + i], 0, 1);
		float lift = view.heat[ID_EDITION + i];
		int gone = game && !game->exe[i][0];

		charter_frame(g, cx, 256, SCENE_CARD_W, SCENE_CARD_H, t, view.sheen);
		card(g, cx, 256, 1, i == EDITION_CLASSIC);
		if (t < 0.99f || gone) {
			gfx_rect(g, cx, 256, SCENE_CARD_W, SCENE_CARD_H);
			gfx_fill(g, color_alpha(HEX(0xe9d8b2), gone ? 0.72f : 0.42f * (1 - t) * (1 - lift * 0.8f)));
		}
	}
}

static void edition_choice(Gfx* g, int i)
{
	const Game* game = ui_game();
	float x = card_x(i);
	float t = pick(ID_EDITION + i, ui.edition == i);
	int gone = game && !game->exe[i][0];
	int text = gone ? S_NO_EDITION : i == EDITION_TL ? S_TL_TEXT : S_CLASSIC_TEXT;
	u32 c = color_mix(CHARTER_INK, RUBRIC, t);

	spot(ID_EDITION + i, x - 6, 247, SCENE_CARD_W + 12, 150);
	text_draw(g, FACE_BOLD, 18, x, 366, ALIGN_LEFT, c, tr(i == EDITION_TL ? S_TL : S_CLASSIC));
	text_block(g, FACE_BODY, 14.5f, x, 384, SCENE_CARD_W, 16.5f, color_mix(FADED, CHARTER_INK, t), tr(text), 1);
}

/* The arms in words, and what they stand for. */
static void blazon(Gfx* g)
{
	const char* meaning = tr(view.rules ? S_RULES_TEXT : S_RULES_NONE);
	char text[200];
	int lines;

	arms_blazon(&view.arms, ui.german, text);
	lines = text_block(g, FACE_ITALIC, 16, CONTROL_X, 539, 250, 18, CHARTER_INK, text, 1);
	text_block(g, FACE_BODY, 14.5f, CONTROL_X, 541 + (float) lines * 18, 250, 16.5f, FADED, meaning, 1);
}

void page_play(Gfx* g)
{
	static const char* const sizes[3] = {"800 × 600", "1024 × 768", "1152 × 864"};
	float x = TEXT_LEFT + 86; /* beside the initial */
	int i;

	view.sheen = play_sheen();
	view.card_season = ui.season;
	gfx_each(play_art, g, PLAY_ORNAMENTS);
	text_block(g, FACE_ITALIC, 18, x, 137, TEXT_RIGHT - TEXT_LEFT - 86, 21.5f, CHARTER_INK, tr(S_PREAMBLE), 1);

	heading(g, 230, S_LANGUAGE);
	x = option(g, ID_LANGUAGE, CONTROL_X, 230, "English", ui.language == ENGLISH, ui.chosen[ENGLISH] < 0);
	option(g, ID_LANGUAGE + 1, x, 230, "Deutsch", ui.language == GERMAN, ui.chosen[GERMAN] < 0);

	for (i = 0; i < 2; i++) {
		edition_choice(g, i);
	}

	heading(g, 438, S_SCREEN);
	x = option(g, ID_SCREEN, CONTROL_X, 438, tr(S_FULL), ui.set[SET_FULL], 0);
	option(g, ID_SCREEN + 1, x, 438, tr(S_WINDOW), !ui.set[SET_FULL], 0);
	heading(g, 474, S_SIZE);
	for (x = CONTROL_X, i = 0; i < 3; i++) {
		x = option(g, ID_SIZE + i, x, 474, sizes[i], ui.set[SET_SIZE] == i, 0) - 4;
	}

	rule_seal(g, 0);
	blazon(g);
}
