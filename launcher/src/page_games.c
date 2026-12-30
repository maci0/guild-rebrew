#include "cards.h"
#include "view.h"

#include <stdio.h>
#include <string.h>

#define COLUMN (TEXT_LEFT + 56) /* of the texts in a row */
#define COLUMN_W (TEXT_RIGHT - TEXT_LEFT - 62)

/* A folder on one line. If it is too long, folders in the middle give way. */
static void draw_path(Gfx* g, float x, float y, float width, u32 color, const char* folder)
{
	char text[280];
	const char* rest = folder;

	if (text_width(g, FACE_BODY, 15, folder) <= width || strlen(folder) < 4) {
		text_draw(g, FACE_BODY, 15, x, y, ALIGN_LEFT, color, folder);
		return;
	}
	for (rest = strchr(folder + 3, '\\'); rest; rest = strchr(rest + 1, '\\')) {
		sprintf(text, "%.3s…%s", folder, rest);
		if (text_width(g, FACE_BODY, 15, text) <= width) {
			text_draw(g, FACE_BODY, 15, x, y, ALIGN_LEFT, color, text);
			return;
		}
	}
	text_draw_fit(g, FACE_BODY, 15, x, y, width, color, folder);
}

static void no_games(Gfx* g)
{
	const char* title = tr(ui.searching ? S_SEARCHING : S_GAMES_EMPTY);

	charter_frame(g, TEXT_LEFT + 92, 176, 1.32f * CARD_W, 1.32f * CARD_H, 1, 0.5f);
	card(g, TEXT_LEFT + 92, 176, 1.32f, 0);
	text_draw(g, FACE_LABEL, 26, (TEXT_LEFT + TEXT_RIGHT) / 2, 350, ALIGN_CENTER, CHARTER_INK, title);
	text_block(g, FACE_BODY, 17, TEXT_LEFT + 40, 380, TEXT_RIGHT - TEXT_LEFT - 80, 21, CHARTER_INK, tr(S_GAMES_HOW), 1);
}

/* The language as a small initial, gilded on the copy that starts. */
static void language_initial(Gfx* g, float y, int language, float gilded)
{
	float x = TEXT_LEFT + 4;

	charter_frame(g, x, y - 14, 34, 34, gilded, 0.5f);
	gfx_rect(g, x, y - 14, 34, 34);
	gfx_fill_linear(g, TEXT_LEFT, y - 14, HEX(0x2b659a), TEXT_LEFT + 34, y + 20, HEX(0x173a60));
	text_draw(g, FACE_TITLE, 24, x + 17, y + 11.5f, ALIGN_CENTER, PARCHMENT, language == GERMAN ? "DE" : "EN");
}

/* A tick at `x`, with words if they end before `limit`. */
static void in_use(Gfx* g, float x, float y, float limit, float t)
{
	u32 c = color_alpha(RUBRIC, clampf(t, 0, 1));

	if (x + 25 + text_width(g, FACE_ITALIC, 15.5f, tr(S_IN_USE)) < limit) {
		text_draw(g, FACE_ITALIC, 15.5f, x + 15, y, ALIGN_LEFT, c, tr(S_IN_USE));
	}
	gfx_move(g, x, y - 6);
	gfx_quad(g, x + 2.4f, y - 3.4f, x + 3.8f, y - 0.6f);
	gfx_quad(g, x + 6, y - 7.6f, x + 11.4f, y - 13.4f);
	gfx_pen(g, 1.2f, 2.8f, 0.8f, c);
}

/* The shop, the editions and whether the fixes know the version, or a warning. */
static void game_facts(Gfx* g, const Game* game, float y)
{
	static const char* const shops[3] = {"", "GOG · ", "Steam · "};
	int known = game->module[0] >= 0 || game->module[1] >= 0;
	int both = game->exe[0][0] && game->exe[1][0];
	int editions = both ? S_BOTH : game->exe[EDITION_TL][0] ? S_TL : S_CLASSIC;
	int version = known ? S_KNOWN : game->wrapped ? S_STEAM : S_STRANGE;
	char line[200];

	if (game->broken_paths) {
		text_draw_fit(g, FACE_ITALIC, 15, COLUMN, y, COLUMN_W, RUBRIC, tr(S_REPAIR));
		return;
	}
	sprintf(line, "%s%s · %s", shops[game->shop], tr(editions), tr(version));
	text_draw_fit(g, FACE_BODY, 15, COLUMN, y, COLUMN_W, FADED, line);
}

static void game_row(Gfx* g, int i, float y, float pitch)
{
	const Game* game = ui.game + i;
	const char* title = game->language == GERMAN ? "Die Gilde · Gold-Edition" : "The Guild · Gold Edition";
	/* One copy starts: the chosen one of the chosen language. */
	int used = ui.language == game->language && ui.chosen[game->language] == i;
	float t = pick(ID_GAME + i, used);
	float heat = view.heat[ID_GAME + i];
	float open_x = TEXT_RIGHT - 6 - text_width(g, FACE_BODY, 15, tr(S_OPEN));
	float links_x = game->by_hand ? open_x - text_width(g, FACE_BODY, 15, tr(S_FORGET)) - 20 : open_x;

	spot(ID_GAME + i, TEXT_LEFT - 6, y - 18, TEXT_RIGHT - TEXT_LEFT + 4, pitch - 6);
	if (i) {
		gfx_move(g, COLUMN, y - 24);
		gfx_line(g, TEXT_RIGHT - 4, y - 24);
		gfx_stroke(g, 0.7f, color_alpha(HEX(0x856d4f), 0.34f));
	}
	row_glow(g, y - 20, TEXT_RIGHT - TEXT_LEFT + 8, pitch - 7, heat);
	language_initial(g, y, game->language, t);
	text_draw(g, FACE_BOLD, 18, COLUMN, y, ALIGN_LEFT, color_mix(CHARTER_INK, RUBRIC, heat * 0.8f), title);
	if (used) {
		in_use(g, COLUMN + text_width(g, FACE_BOLD, 18, title) + 13, y, links_x, t);
	}
	draw_path(g, COLUMN, y + 19, COLUMN_W, color_mix(FADED, CHARTER_INK, 0.5f), game->folder);
	if (pitch > 60) {
		game_facts(g, game, y + 37);
	}
	action_link(g, ID_OPEN + i, FACE_BODY, 15, open_x, y, tr(S_OPEN));
	if (game->by_hand) {
		action_link(g, ID_FORGET + i, FACE_BODY, 15, links_x, y, tr(S_FORGET));
	}
}

void page_games(Gfx* g)
{
	/* Many games share the room above the seal: their rows lose the third line. */
	float pitch = ui.games > 5 ? 340.0f / (float) ui.games : 74;
	float x;
	float y = 176;
	int i;

	text_draw(g, FACE_ITALIC, 16, TEXT_LEFT, 134, ALIGN_LEFT, FADED, tr(S_GAMES_TEXT));
	if (!ui.games) {
		no_games(g);
		y = 470;
	}
	for (i = 0; i < ui.games; i++) {
		game_row(g, i, y, pitch);
		y += pitch;
	}
	charter_rule(g, TEXT_LEFT, y - 14, TEXT_RIGHT - TEXT_LEFT);
	x = action_link(g, ID_ADD, FACE_LABEL, 20, TEXT_LEFT, y + 20, tr(S_ADD));
	if (ui.searching) {
		text_draw(g, FACE_LABEL, 20, x, y + 20, ALIGN_LEFT, FADED, tr(S_SEARCHING));
	}
	else {
		action_link(g, ID_SEARCH, FACE_LABEL, 20, x, y + 20, tr(S_SEARCH));
	}
}
