#include "sound.h"
#include "sparks.h"
#include "view.h"

#include <stdio.h>
#include <string.h>

Ui ui;
View view;

const char* tr(int s)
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

int fix_offered(int fix)
{
	int m = shown_module();

	return m >= 0 && fix_table[fix].spans[m] != 0;
}

int ui_fix_active(int fix)
{
	return ui.fix_on[fix] && fix_offered(fix);
}

int active_fixes(void)
{
	int i;
	int n = 0;

	for (i = 0; i < fix_count; i++) {
		n += ui_fix_active(i);
	}
	return n;
}

void read_rules(void)
{
	u32 rules = 0;
	int i;
	char legend[80];

	for (i = 0; i < fix_count; i++) {
		if (fix_table[i].rule && ui_fix_active(i)) {
			rules |= 1u << fix_table[i].bit;
		}
	}
	if (rules == view.rules && view.code[0]) {
		return;
	}
	view.rules = rules;
	view.copy_time = 0;
	arms_make(&view.arms, rules);
	arms_code(rules, view.code);
	sprintf(legend, "SIGILLVM · GILDAE · %s · ANNO · MCD · ", view.code);
	seal_shape(view.zoom, &view.arms, legend);
	view.melt = 0;
	if (view.intro >= 0 && !view.stamped) {
		seal_pour(0);
	}
}

void ui_changed(void)
{
	view.sheet_old = 1;
	if (view.zoom > 0) {
		read_rules();
	}
}

void ui_notice(int string, int bad)
{
	ui.notice = string;
	ui.notice_bad = bad;
	view.sheet_old = 1;
}

const char* ui_rules_code(void)
{
	return view.code;
}

void ui_copy_result(int success)
{
	view.copied = success;
	view.copy_time = 2;
	view.sheet_old = 1;
	if (success) {
		sound_play(SOUND_TICK, 0.45f, -0.3f);
		if (ui.motion) {
			sparks_gold(ui.page == PAGE_PLAY ? 180.0f : 559.0f, ui.page == PAGE_PLAY ? 524.0f : 204.0f, 12, 38);
		}
	}
}

float fall_time(void)
{
	return ui.met ? 2.4f : 5.0f;
}

/* ---- Start and end ---- */

void ui_init(void)
{
	int i;

	gfx_prepare();
	memset(&ui, 0, sizeof(ui));
	memset(&view, 0, sizeof(view));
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
	view.edit = -1;
	view.card_hour = 17.3f;
	view.melt = 1;
	view.shown_hour = -1;
	view.light.x = -210;
	view.light.y = -250;
	for (i = 0; i < fix_count; i++) {
		/* The leaves turn gold one by one once the seal is on. */
		view.grown[i] = -4.4f - 0.09f * (float) i;
	}
}

int ui_zoom(float zoom)
{
	image_free(&view.vine);
	image_free(&view.initial);
	view.zoom = zoom;
	view.still_old = 1;
	view.sheet_old = 1;
	view.code[0] = 0;
	if (!charter_paint(&view.paper, zoom) || !image_new(&view.sheet, view.paper.w, view.paper.h) ||
		!image_new(&view.stage, (int) (SCENE_W * zoom + 0.5f), (int) (SCENE_H * zoom + 0.5f))) {
		view.zoom = 0;
		return 0;
	}
	read_rules();
	view.melt = 1;
	return 1;
}

void ui_free(void)
{
	int i;

	for (i = 0; i < PLAY_ORNAMENTS; i++) {
		gfx_end(view.ornaments + i);
	}
	arms_end(&view.badge);
	gfx_end(&view.controls);
	gfx_end(&view.overlay);
	image_free(&view.vine);
	image_free(&view.initial);
	image_free(&view.stage);
	scene_free();
	image_free(&view.paper);
	image_free(&view.sheet);
	image_free(view.title);
	image_free(view.title + 1);
	seal_free();
	text_unload();
}

int ui_stale(void)
{
	return view.sheet_old || view.still_old || view.all_old;
}

int ui_lively(void)
{
	return view.fall >= 0 || view.intro >= 0 || view.melt < 1 || ui.state == STATE_STARTING || scene_lively();
}
