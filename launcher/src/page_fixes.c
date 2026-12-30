#include "view.h"

#include <stdio.h>

#define COLUMN (TEXT_LEFT + 28) /* of the titles and texts */
#define COLUMN_W 348
#define LINE 17.5f

/* The list sinks into the parchment from y0, where it shows, to y1, where it is gone. */
static void fade_edge(float y0, float y1)
{
	int a = (int) (((y0 < y1 ? y0 : y1) - SHEET_Y) * view.zoom);
	int b = (int) (((y0 < y1 ? y1 : y0) - SHEET_Y) * view.zoom);
	int from = (int) ((117 - SHEET_X) * view.zoom);
	int to = (int) ((606 - SHEET_X) * view.zoom);
	int y;
	int x;

	for (y = a; y < b && y < view.sheet.h; y++) {
		float t = (float) (y - a) / (float) (b - a);
		u32* o = view.sheet.px + y * view.sheet.w;
		const u32* p = view.paper.px + y * view.sheet.w;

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
	float share = (low - top) / (low - top + view.scroll_max);
	float h = (low - top) * share;
	float y = top + (low - top - h) * (view.scroll_max > 0 ? view.scroll / view.scroll_max : 0);

	if (view.scroll_max < 1) {
		return;
	}
	spot(ID_SCROLL, SCROLL_X - 7, top, 14, low - top);
	gfx_rect(g, SCROLL_X - 0.4f, top, 0.8f, low - top);
	gfx_fill(g, color_alpha(CHARTER_INK, 0.35f));
	gfx_move(g, SCROLL_X, y);
	gfx_quad(g, SCROLL_X + 0.5f, y + h / 2, SCROLL_X - 0.2f, y + h);
	gfx_pen(g, 1.6f, 4.7f + 1.4f * view.heat[ID_SCROLL], 1.6f, RUBRIC);
}

/* The spot ends where the list does. */
static void fix_spot(int id, float y, float h)
{
	float top = y - 17 < LIST_TOP - 8 ? LIST_TOP - 8 : y - 17;
	float end = y - 17 + h > LIST_LOW ? LIST_LOW : y - 17 + h;

	if (end > top + 6) {
		spot(id, TEXT_LEFT - 6, top, COLUMN_W + 40, end - top);
	}
}

static void fix_row(Gfx* g, int i, float y, float h)
{
	const char* title = fix_table[i].title[ui.german];
	int id = ID_FIX + i;
	int can = fix_offered(i);
	float heat = view.heat[id];
	u32 title_ink = color_mix(can ? CHARTER_INK : FADED, RUBRIC, heat * 0.8f);
	u32 text_ink = color_mix(FADED, CHARTER_INK, can ? 0.35f + 0.5f * heat : 0);

	if (can) {
		fix_spot(id, y, h);
	}
	row_glow(g, y - 18, COLUMN_W + 44, h + 1, heat);
	charter_tick(g, TEXT_LEFT, y - 13, 15, can ? pick(id, ui.fix_on[i]) : 0, heat);
	text_draw(g, FACE_BOLD, 17, COLUMN, y, ALIGN_LEFT, title_ink, title);
	if (!can) {
		float x = COLUMN + text_width(g, FACE_BOLD, 17, title) + 10;

		text_draw(g, FACE_ITALIC, 14, x, y, ALIGN_LEFT, FADED, tr(S_NOT_HERE));
	}
	text_block(g, FACE_BODY, 15, COLUMN, y + 18.5f, COLUMN_W, LINE, text_ink, fix_table[i].text[ui.german], 1);
}

/* The fixes that change a rule of the game, or those that do not. Returns where the next list starts. */
static float fix_list(Gfx* g, float y, int rule)
{
	int i;

	heading(g, y, rule ? S_RULE : S_COMFORT);
	text_draw(g, FACE_ITALIC, 15.5f, TEXT_LEFT, y + 19, ALIGN_LEFT, FADED, tr(rule ? S_RULE_TEXT : S_COMFORT_TEXT));
	y += 46;
	for (i = 0; i < fix_count; i++) {
		if (fix_table[i].rule == rule) {
			const char* text = fix_table[i].text[ui.german];
			int lines = text_block(g, FACE_BODY, 15, COLUMN, y, COLUMN_W, LINE, 0, text, 0);
			float h = 22 + (float) lines * LINE;

			if (y > LIST_TOP - 40 - h && y < LIST_LOW + 30) {
				fix_row(g, i, y, h);
			}
			y += h + 10;
		}
	}
	return y + 16;
}

void page_fixes(Gfx* g)
{
	Box keep = g->clip;
	char text[80];
	float x;
	float y;

	sprintf(text, tr(S_FIXES_ON), active_fixes(), fix_count);
	text_draw(g, FACE_BODY, 17, TEXT_LEFT, 134, ALIGN_LEFT, CHARTER_INK, text);
	x = TEXT_RIGHT - 4 - text_width(g, FACE_BODY, 16, tr(S_RECOMMENDED)) - text_width(g, FACE_BODY, 16, tr(S_ALL)) -
		text_width(g, FACE_BODY, 16, tr(S_NONE)) - 48;
	x = action_link(g, ID_RECOMMENDED, FACE_BODY, 16, x, 134, tr(S_RECOMMENDED));
	x = action_link(g, ID_ALL, FACE_BODY, 16, x, 134, tr(S_ALL));
	action_link(g, ID_NO_FIX, FACE_BODY, 16, x, 134, tr(S_NONE));
	rule_seal(g, 1);

	gfx_clip(g, 118, LIST_TOP - 10, 490, LIST_LOW - LIST_TOP + 10);
	y = LIST_TOP + 14 - view.scroll;
	y = fix_list(g, y, 0);
	y = fix_list(g, y, 1);
	view.scroll_max = y + view.scroll - LIST_LOW - 6;
	if (view.scroll_max < 0) {
		view.scroll_max = 0;
	}
	g->clip = keep;
	fade_edge(LIST_TOP + 4, LIST_TOP - 10);
	fade_edge(LIST_LOW - 20, LIST_LOW);
	scroll_bar(g, LIST_TOP, SCROLL_LOW);
}
