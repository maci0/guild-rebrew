#include "view.h"

#include <stdio.h>
#include <string.h>

static void tabs(Gfx* g)
{
	float size = 26;
	float w[PAGES];
	float sum = 0;
	float gap;
	float x = TEXT_LEFT;
	int i;

	for (i = 0; i < PAGES; i++) {
		w[i] = text_width(g, FACE_TITLE, size, tr(S_TAB_PLAY + i));
		sum += w[i];
	}
	gap = clampf((TEXT_RIGHT - 40 - TEXT_LEFT - sum) / 3, 12, 40);
	for (i = 0; i < PAGES; i++) {
		float t = pick(ID_TAB + i, ui.page == i);
		float heat = view.heat[ID_TAB + i];

		spot(ID_TAB + i, x - gap / 2, 56, w[i] + gap, 44);
		text_draw(
			g,
			FACE_TITLE,
			size,
			x,
			84,
			ALIGN_LEFT,
			color_mix(color_mix(FADED, CHARTER_INK, heat), RUBRIC, t),
			tr(S_TAB_PLAY + i)
		);
		charter_flourish(g, x - 2, 93, w[i] + 4, ui.page == i ? t : 0, RUBRIC);
		x += w[i] + gap;
	}
}

static void draw_vine(Gfx* g)
{
	int redraw = !view.vine.px;
	int i;

	/* A negative growth value delays a leaf. It still looks like growth zero. */
	for (i = 0; i < fix_count; i++) {
		float growth = clampf(view.grown[i], 0, 1);

		if (growth != view.painted_growth[i]) {
			view.painted_growth[i] = growth;
			redraw = 1;
		}
	}
	if (redraw) {
		charter_vine(g, view.painted_growth, fix_count);
		if (!view.vine.px) {
			image_new(&view.vine, (int) ((TEXT_LEFT - SHEET_X) * view.zoom), view.sheet.h);
		}
		image_copy(&view.vine, &view.sheet, 0);
	}
	else {
		image_copy(&view.sheet, &view.vine, 0);
	}
}

/* Says in `text` whether the game can start. Returns the color, and sets `missing` if a game has to be found. */
static u32 readiness(char* text, int* missing)
{
	static const char* const names[2][2] = {{"English", "Englisch"}, {"German", "Deutsch"}};
	const Game* game = ui_game();
	int fixes = active_fixes();

	if (ui.state != STATE_IDLE) {
		strcpy(text, tr(ui.state == STATE_STARTING ? S_STARTING : S_RUNNING));
		return CHARTER_INK;
	}
	if (ui.notice >= 0) {
		strcpy(text, tr(ui.notice));
		return ui.notice_bad ? RUBRIC : CHARTER_INK;
	}
	if (!game && ui.searching) {
		strcpy(text, tr(S_SEARCHING));
		return RUBRIC;
	}
	if (!game) {
		sprintf(text, tr(S_MISSING), names[ui.language][ui.german]);
		*missing = 1;
		return RUBRIC;
	}
	if (!game->exe[ui.edition][0]) {
		strcpy(text, tr(S_NO_EDITION));
		return RUBRIC;
	}
	if (ui_module() < 0) {
		strcpy(text, tr(game->wrapped ? S_WRAPPED : S_UNKNOWN));
		return CHARTER_INK;
	}
	sprintf(text, tr(fixes == 0 ? S_READY_NONE : fixes == 1 ? S_READY_ONE : S_READY), fixes);
	return CHARTER_INK;
}

/* The word that starts the game, and beside it what stands in the way. */
static void play_line(Gfx* g)
{
	const char* word = tr(S_PLAY);
	float x = 508 - text_width(g, FACE_TITLE, 52, word);
	float room = x - TEXT_LEFT - 24;
	float hot = view.heat[ID_PLAY];
	char text[160];
	int missing = 0;
	u32 c = readiness(text, &missing);
	int lines = text_block(g, FACE_BODY, 15.5f, TEXT_LEFT, 0, room, 18, c, text, 0);
	float y = 658 - (float) (lines - 1 + missing) * 18;

	spot(ID_PLAY, x - 12, 610, 700 - x, 74);
	text_block(g, FACE_BODY, 15.5f, TEXT_LEFT, y, room, 18, c, text, 1);
	if (missing) {
		action_link(g, ID_MISSING, FACE_BODY, 15.5f, TEXT_LEFT, 660, tr(S_MISSING_LINK));
	}
	c = color_mix(ui_game() ? CHARTER_INK : FADED, RUBRIC, hot);
	text_draw(g, FACE_TITLE, 52, x, 660, ALIGN_LEFT, c, word);
	charter_flourish(g, x, 670, 508 - x, 1, color_alpha(RUBRIC, 0.35f + 0.65f * hot));
}

void draw_sheet(void)
{
	Gfx g;

	view.cover_old = 1;
	memset(view.picked, 0, sizeof(view.picked));
	view.spots = TOP_SPOTS;
	image_copy(&view.sheet, &view.paper, 0);
	gfx_begin(&g, &view.sheet, view.zoom);
	gfx_translate(&g, -SHEET_X, -SHEET_Y);
	draw_vine(&g);
	tabs(&g);
	charter_rule(&g, TEXT_LEFT, 106, TEXT_RIGHT - TEXT_LEFT);
	g.alpha = smooth(clampf(view.turn, 0, 1));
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
	if (!spot_of(view.focus)) {
		view.focus = 0;
	}
}
