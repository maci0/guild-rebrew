#include "cards.h"
#include "river.h"
#include "sound.h"
#include "sparks.h"
#include "view.h"

#include <math.h>

/* What a step has changed. */
enum {
	MOVED = 1,
	SHEET = 2 /* the text on the charter, too */
};

static int approach(float* v, float to, float step)
{
	if (*v == to) {
		return 0;
	}
	*v = *v < to ? (*v + step > to ? to : *v + step) : (*v - step < to ? to : *v - step);
	return 1;
}

/* ---- The start ---- */

/* The view falls from the stars to the river. */
static void fall(float seconds)
{
	if (view.fall == 0) {
		sound_play(SOUND_STAR, 0.7f, 0);
	}
	view.fall += seconds;
	if (view.fall >= fall_time()) {
		view.fall = -1;
		view.all_old = 1;
		scene_fall_close();
	}
}

/* The charter unrolls, wax drops on it, and the seal comes down. */
static void opening(float seconds)
{
	view.shake = clampf(view.shake - seconds * 3.2f, 0, 1);
	if (view.intro < 0) {
		return;
	}
	if (view.intro == 0) {
		sound_play(SOUND_UNROLL, 0.7f, -0.4f);
	}
	if (view.intro < POUR && view.intro + seconds >= POUR) {
		sound_play(SOUND_POUR, 0.7f, 0);
	}
	view.intro += seconds;
	if (!view.stamped && view.intro > POUR) {
		seal_pour(clampf((view.intro - POUR) / (STAMP - POUR - 0.12f), 0, 1));
		if (view.intro > STAMP) {
			view.stamped = 1;
			view.code[0] = 0;
			read_rules();
			view.melt = 0.45f;
			view.shake = 1;
			sound_play(SOUND_STAMP, 0.9f, 0);
			sparks_gold(SEAL_X, SEAL_Y, 130, 330);
			river_splash(700, WATER_Y + 34);
			scene_bells();
		}
	}
	if (view.intro > STAMP + 1) {
		view.intro = -1;
	}
}

/* A new gold leaf glitters, and hot wax throws embers. */
static void sparkle(float seconds)
{
	view.embers += seconds * (view.melt < 1 ? 90 : ui.state == STATE_STARTING ? 60 : view.heat[ID_PLAY] * 16);
	if (view.intro >= 0 && !view.stamped) {
		view.embers = 0;
	}
	while (view.embers > 1) {
		float a = noise1(view.seconds * 31 + view.embers * 7, 5) * 12.6f;

		view.embers -= 1;
		sparks_ember(SEAL_X + SEAL_R * 0.86f * (float) cos(a), SEAL_Y + SEAL_R * 0.86f * (float) sin(a));
	}
}

/* ---- Everything else ---- */

static int step_controls(float seconds)
{
	int changed = 0;
	int i;

	for (i = 1; i < IDS; i++) {
		int on = i == view.hover || (view.keys && i == view.focus);
		int m = approach(view.heat + i, on ? 1.0f : 0.0f, seconds * (on ? 9 : 5));

		m |= approach(view.pick + i, view.picked[i] ? 1.0f : 0.0f, seconds * (view.picked[i] ? 4 : 8));
		if (m) {
			/* The buttons of the window are not on the sheet. */
			changed |= i >= ID_LAUNCHER && i <= ID_CLOSE ? MOVED : MOVED | SHEET;
		}
	}
	return changed;
}

/* The leaves of the vine turn gold with their fixes. */
static int step_leaves(float seconds)
{
	int changed = 0;
	int i;

	for (i = 0; i < fix_count; i++) {
		float was = view.grown[i];

		if (approach(view.grown + i, ui_fix_active(i) ? 1.0f : 0.0f, seconds * 3)) {
			changed = SHEET;
		}
		if (was < 0 && view.grown[i] >= 0 && ui.motion && ui_fix_active(i)) {
			Point p = charter_leaf(i, fix_count);

			sparks_gold(p.x, p.y, 12, 46);
			sound_play(SOUND_LEAF, 0.16f, sound_pan(p.x));
		}
	}
	return changed;
}

static int step_seal(float seconds)
{
	int pressed = view.down == ID_PLAY && view.hover == ID_PLAY;
	int changed = 0;

	if (approach(&view.melt, 1, seconds * (view.intro >= 0 ? 4 : 1.4f))) {
		changed = MOVED;
	}
	if (approach(&view.press, pressed ? 1.0f : 0.0f, seconds * 9)) {
		changed = MOVED;
	}
	return changed;
}

/* The sun runs to where the player pushed it. */
static int step_sun(float seconds)
{
	int changed = approach(&view.shift, view.shift_to, seconds * 2.4f) ? MOVED : 0;

	if (scene_hole_closed()) {
		/* Time ran slower near the hole: outside, the night is over. */
		view.shift_to = view.shift + (float) fmod(31.5f - (float) fmod(ui.hour + view.shift, 24), 24);
		ui_notice(S_HOLE, 0);
	}
	if (view.shift >= 24) {
		view.shift -= 24;
		view.shift_to -= 24;
	}
	return changed;
}

static int step_scroll(float seconds)
{
	view.scroll_to = clampf(view.scroll_to, 0, view.scroll_max);
	if (view.scroll == view.scroll_to) {
		return 0;
	}
	if ((float) fabs(view.scroll_to - view.scroll) > 0.3f) {
		view.scroll += (view.scroll_to - view.scroll) * clampf(seconds * 16, 0, 1);
	}
	else {
		view.scroll = view.scroll_to;
	}
	return SHEET;
}

static int step_caret(float seconds)
{
	int shown = view.blink < 0.55f;

	if (view.edit < 0) {
		return 0;
	}
	view.blink = (float) fmod(view.blink + seconds, 1.1f);
	return shown != (view.blink < 0.55f) ? SHEET : 0;
}

/* The sun crosses the card with the mouse and rests in the late afternoon. */
static int step_card(float seconds)
{
	float hour = 17.3f;

	if (ui.page != PAGE_PLAY && ui.games) {
		return 0;
	}
	if (view.inside && view.hover == ID_EDITION + EDITION_TL) {
		hour = 5.9f + 15 * clampf((view.mouse.x - TEXT_LEFT - 5) / CARD_W, 0, 1);
	}
	if ((float) fabs(hour - view.card_hour) <= 0.03f) {
		return 0;
	}
	view.card_hour += (hour - view.card_hour) * clampf(seconds * 7, 0, 1);
	return SHEET;
}

/* The lamp follows the mouse, or stands at the upper left. */
static int step_lamp(float seconds)
{
	float k = clampf(seconds * 10, 0, 1);
	Point to;

	to.x = view.inside ? view.mouse.x - SEAL_X : -210;
	to.y = view.inside ? view.mouse.y - SEAL_Y : -250;
	if ((float) fabs(to.x - view.light.x) + (float) fabs(to.y - view.light.y) <= 1) {
		return 0;
	}
	view.light.x += (to.x - view.light.x) * k;
	view.light.y += (to.y - view.light.y) * k;
	return MOVED;
}

int ui_tick(float seconds)
{
	int changed = 0;

	seconds = clampf(seconds, 0, 0.1f);
	if (view.copy_time > 0) {
		view.copy_time -= seconds;
		changed = view.copy_time <= 0 ? SHEET : 0;
	}
	/* The page may have moved under a mouse that stands still. */
	if (view.inside && !view.down) {
		view.hover = spot_at(view.mouse.x, view.mouse.y);
	}
	if (ui.motion) {
		view.elapsed += seconds;
		view.seconds = (float) view.elapsed;
		scene_step(seconds, view.inside ? &view.mouse : 0);
		scene_sound(ui.state == STATE_IDLE ? 1.0f : 0.5f);
		if (view.fall >= 0) {
			fall(seconds);
			return 1;
		}
		opening(seconds);
		sparkle(seconds);
	}
	else if (view.intro >= 0) {
		view.fall = -1;
		view.intro = -1;
		view.stamped = 1;
	}
	else {
		scene_sound(0);
	}
	changed |= step_controls(seconds);
	changed |= step_leaves(seconds);
	changed |= approach(&view.turn, 1, seconds * 5) ? SHEET : 0;
	changed |= step_seal(seconds);
	changed |= step_sun(seconds);
	changed |= step_scroll(seconds);
	changed |= step_caret(seconds);
	changed |= step_card(seconds);
	changed |= step_lamp(seconds);
	if (changed & SHEET) {
		view.sheet_old = 1;
	}
	/* Vertical motion still moves the light across the town and wax.
	 * Only the horizontal position moves the gold on the sheet. */
	if (ui.page == PAGE_PLAY && view.inside && changed & MOVED) {
		if (view.sheen != play_sheen() || view.card_season != ui.season) {
			view.sheet_old = 1;
		}
		view.all_old = 1;
	}
	return changed || ui.state == STATE_STARTING;
}
