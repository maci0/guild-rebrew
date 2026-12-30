#include "sound.h"
#include "sparks.h"
#include "view.h"

#include <math.h>
#include <string.h>

/* Whether an ID is one of `count` from `first`. */
static int within(int id, int first, int count)
{
	return id >= first && id < first + count;
}

/* ---- What the controls do ---- */

static void go(int page)
{
	int i;

	if (page == ui.page) {
		return;
	}
	sound_play(SOUND_PAGE, 0.5f, -0.4f);
	ui.page = page;
	view.turn = 0;
	view.scroll = 0;
	view.scroll_to = 0;
	view.scroll_max = 0;
	view.edit = -1;
	/* The quill fills in the new page from the top. */
	for (i = ID_LANGUAGE; i < IDS; i++) {
		view.pick[i] = i >= ID_FIX && i < ID_GAME ? -0.07f * (float) (i - ID_FIX) : -0.3f;
	}
	view.sheet_old = 1;
}

static Command set_slider(void)
{
	int i = view.down - ID_SLIDER;
	int v = (int) (clampf((view.mouse.x - CONTROL_X) / 210, 0, 1) * 127 + 0.5f);

	if (ui.set[SET_MASTER + i] != v) {
		if (ui.set[SET_MASTER + i] / 6 != v / 6) {
			/* The bead clicks louder as the volume grows. */
			sound_play(SOUND_SLIDE, 0.15f + 0.5f * (float) v / 127, sound_pan(view.mouse.x));
		}
		ui.set[SET_MASTER + i] = v;
		view.sheet_old = 1;
	}
	return CMD_NONE;
}

static void set_scroll(void)
{
	float low = SCROLL_LOW;
	float share = (low - LIST_TOP) / (low - LIST_TOP + view.scroll_max);
	float h = (low - LIST_TOP) * share;

	view.scroll_to = clampf((view.mouse.y - view.grab - LIST_TOP) / (low - LIST_TOP - h), 0, 1) * view.scroll_max;
}

static void edit(int which)
{
	if (view.edit != which) {
		view.slide = 0;
	}
	view.edit = which;
	view.caret = (int) strlen(ui.field[which]);
	view.blink = 0;
	view.sheet_old = 1;
}

/* The caret goes to the letter under the mouse. */
static void place_caret(void)
{
	Gfx g;
	int i;
	const char* s = ui.field[view.edit];
	int n = (int) strlen(s);
	float best = 1e6f;
	float x = spot_of(ID_FIELD + view.edit)->x + 4 - view.slide;

	gfx_begin(&g, &view.sheet, view.zoom);
	for (i = 0; i <= n; i++) {
		char head[FIELD_MAX];
		float d;

		if ((s[i] & 0xc0) == 0x80) {
			continue;
		}
		memcpy(head, s, (size_t) i);
		head[i] = 0;
		d = (float) fabs(x + text_width(&g, FACE_ITALIC, 18, head) - view.mouse.x);
		if (d < best) {
			best = d;
			view.caret = i;
		}
	}
	gfx_end(&g);
}

static Command toggle(int* value)
{
	*value = !*value;
	sound_play(*value ? SOUND_TICK : SOUND_UNTICK, 0.6f, -0.5f);
	return CMD_SAVE;
}

/* Rings one of several words. */
static void choose(int* value, int to)
{
	sound_play(SOUND_CIRCLE, 0.6f, -0.5f);
	*value = to;
}

static Command toggle_fix(int fix)
{
	Point leaf = charter_leaf(fix, fix_count);
	const Spot* s = spot_of(ID_FIX + fix);

	ui.fix_on[fix] ^= 1;
	sound_play(ui.fix_on[fix] ? SOUND_TICK : SOUND_UNTICK, 0.6f, -0.5f);
	if (ui.motion && ui.fix_on[fix]) {
		/* Gold flies from the tick to its leaf. */
		if (s) {
			sparks_stream(TEXT_LEFT + 8, s->y + 12, leaf.x, leaf.y, HEX(0xffc84a));
		}
		view.grown[fix] = -1.7f;
	}
	else if (ui.motion) {
		sparks_gold(leaf.x, leaf.y, 6, 20);
	}
	read_rules();
	return CMD_SAVE;
}

/* All fixes, the recommended ones, or none. */
static Command switch_fixes(int id)
{
	int i;

	sound_play(SOUND_PRESS, 0.6f, -0.5f);
	for (i = 0; i < fix_count; i++) {
		int was = ui.fix_on[i];

		ui.fix_on[i] = (unsigned char) (id == ID_ALL || (id == ID_RECOMMENDED && fix_table[i].on));
		if (!was && ui.fix_on[i]) {
			view.grown[i] = -0.12f * (float) i - 0.02f;
		}
	}
	read_rules();
	return CMD_SAVE;
}

static Command choose_game(int i)
{
	sound_play(SOUND_CIRCLE, 0.6f, -0.4f);
	ui.chosen[ui.game[i].language] = i;
	ui.language = ui.game[i].language;
	read_rules();
	return CMD_SELECT;
}

static Command switch_language(int german)
{
	if (ui.german != german) {
		sound_play(SOUND_PAGE, 0.4f, 0.6f);
		ui.german = german;
		view.turn = 0.2f;
		view.still_old = 1;
	}
	return CMD_SAVE;
}

/* Starts the game, or shows the page where the player can put right what is missing. */
static Command play(void)
{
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
		view.shake = 0.8f;
		sparks_gold(SEAL_X, SEAL_Y, 120, 300);
		scene_celebrate(&view.arms, 9);
	}
	return CMD_PLAY;
}

static Command activate(int id)
{
	view.sheet_old = 1;
	if (view.intro >= 0) {
		view.intro = view.stamped ? -1 : STAMP;
	}
	if (id != ID_PLAY && !within(id, ID_TAB, PAGES)) {
		ui.notice = -1;
	}
	if (within(id, ID_FIX, fix_count)) {
		return toggle_fix(id - ID_FIX);
	}
	if (within(id, ID_GAME, ui.games)) {
		return choose_game(id - ID_GAME);
	}
	if (within(id, ID_OPEN, ui.games)) {
		ui.target = id - ID_OPEN;
		return CMD_OPEN;
	}
	if (within(id, ID_FORGET, ui.games)) {
		ui.target = id - ID_FORGET;
		return CMD_FORGET;
	}
	if (within(id, ID_FIELD, FIELD_COUNT)) {
		edit(id - ID_FIELD);
		return CMD_NONE;
	}
	if (within(id, ID_TAB, PAGES)) {
		go(id - ID_TAB);
		return CMD_NONE;
	}
	switch (id) {
	case ID_LAUNCHER:
	case ID_LAUNCHER + 1:
		return switch_language(id - ID_LAUNCHER);
	case ID_MINIMIZE:
		return CMD_MINIMIZE;
	case ID_CLOSE:
		return CMD_CLOSE;
	case ID_COPY:
		return CMD_COPY_CODE;
	case ID_PLAY:
		return play();
	case ID_LANGUAGE:
	case ID_LANGUAGE + 1:
		choose(&ui.language, id - ID_LANGUAGE);
		read_rules();
		return CMD_SELECT;
	case ID_EDITION:
	case ID_EDITION + 1:
		choose(&ui.edition, id - ID_EDITION);
		read_rules();
		return CMD_SAVE;
	case ID_SCREEN:
	case ID_SCREEN + 1:
		choose(ui.set + SET_FULL, id == ID_SCREEN);
		return CMD_SAVE;
	case ID_SIZE:
	case ID_SIZE + 1:
	case ID_SIZE + 2:
		choose(ui.set + SET_SIZE, id - ID_SIZE);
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
		return switch_fixes(id);
	case ID_INTRO:
		return toggle(ui.set + SET_INTRO);
	case ID_TOOLTIPS:
		return toggle(ui.set + SET_TOOLTIPS);
	case ID_INVERT:
		return toggle(ui.set + SET_INVERT);
	case ID_JOIN:
		return toggle(&ui.join);
	case ID_MOTION:
		return toggle(&ui.motion);
	case ID_SOUND:
		/* First, so that the player hears the tick. */
		sound_on(!ui.sound);
		return toggle(&ui.sound);
	default:
		return CMD_NONE;
	}
}

/* ---- The mouse ---- */

void ui_mouse(float x, float y)
{
	int i;

	view.mouse.x = x;
	view.mouse.y = y;
	view.inside = 1;
	if (within(view.down, ID_SLIDER, 4)) {
		set_slider();
		return;
	}
	if (view.down == ID_SCROLL) {
		set_scroll();
		return;
	}
	i = spot_at(x, y);
	if (i != view.hover && i && view.elapsed - view.heard > 0.05) {
		sound_play(SOUND_HOVER, i == ID_PLAY ? 0.9f : 0.55f, sound_pan(x));
		view.heard = view.elapsed;
	}
	view.hover = i;
}

void ui_mouse_leave(void)
{
	view.inside = 0;
	if (!view.down) {
		view.hover = 0;
	}
}

int ui_hot(void)
{
	int what = view.hover ? ON_NOTHING : scene_at(view.mouse.x, view.mouse.y);

	return view.hover != 0 || what == ON_LIGHT || (ui.motion && what != ON_NOTHING);
}

/* Any key or click ends the fall. */
static int land(void)
{
	if (view.fall < 0) {
		return 0;
	}
	view.fall = fall_time();
	return 1;
}

/* A click beside the charter reaches the town, or drags the window. */
static Command press_town(void)
{
	int what = scene_at(view.mouse.x, view.mouse.y);

	if (what == ON_LIGHT) {
		if (scene_ink() > 0.9f && ui.motion) {
			scene_hole();
			return CMD_NONE;
		}
		sound_play(SOUND_CHIME, 0.4f, sound_pan(view.mouse.x));
		view.shift_to += 3;
		return CMD_NONE;
	}
	if (what != ON_NOTHING && ui.motion) {
		scene_click(what, view.mouse.x, view.mouse.y, &view.arms);
		return CMD_NONE;
	}
	return CMD_DRAG;
}

/* Takes hold of the bar, or brings its middle to the mouse. */
static void grab_scroll(void)
{
	float low = SCROLL_LOW;
	float h = (low - LIST_TOP) * (low - LIST_TOP) / (low - LIST_TOP + view.scroll_max);
	float y = LIST_TOP + (low - LIST_TOP - h) * view.scroll / (view.scroll_max > 0 ? view.scroll_max : 1);

	view.grab = view.mouse.y >= y && view.mouse.y < y + h ? view.mouse.y - y : h / 2;
	set_scroll();
}

Command ui_press(void)
{
	int was = view.edit;

	if (land()) {
		return CMD_NONE;
	}
	view.keys = 0;
	view.hover = spot_at(view.mouse.x, view.mouse.y);
	view.down = view.hover;
	view.focus = view.hover;
	if (was >= 0 && view.hover != ID_FIELD + was) {
		view.edit = -1;
		view.sheet_old = 1;
	}
	if (within(view.hover, ID_FIELD, FIELD_COUNT)) {
		edit(view.hover - ID_FIELD);
		place_caret();
		view.down = 0;
		return CMD_NONE;
	}
	if (within(view.hover, ID_SLIDER, 4)) {
		return set_slider();
	}
	if (view.hover == ID_SCROLL) {
		grab_scroll();
		return CMD_NONE;
	}
	return view.hover ? CMD_NONE : press_town();
}

Command ui_release(void)
{
	int id = view.down;

	view.down = 0;
	if (within(id, ID_SLIDER, 4)) {
		view.hover = spot_at(view.mouse.x, view.mouse.y);
		return CMD_SAVE;
	}
	if (id == ID_SCROLL) {
		view.hover = spot_at(view.mouse.x, view.mouse.y);
		return CMD_NONE;
	}
	if (id && id == spot_at(view.mouse.x, view.mouse.y)) {
		return activate(id);
	}
	return CMD_NONE;
}

void ui_wheel(float notches)
{
	view.scroll_to = clampf(view.scroll_to - notches * 72, 0, view.scroll_max);
}

/* ---- The keys ---- */

int ui_editing(void)
{
	return view.edit >= 0;
}

/* Brings a row that is partly out of the list into view. */
static void show_focus(void)
{
	const Spot* s = spot_of(view.focus);

	if (ui.page != PAGE_FIXES || !s || !within(s->id, ID_FIX, ID_GAME - ID_FIX)) {
		return;
	}
	if (s->y < LIST_TOP + 20) {
		view.scroll_to = view.scroll - 90;
	}
	else if (s->y + s->h > LIST_LOW - 40) {
		view.scroll_to = view.scroll + 90;
	}
	view.scroll_to = clampf(view.scroll_to, 0, view.scroll_max);
}

/* Moves the focus to the next control or the one before. The sheet comes first, the buttons of the window last. */
static void step_focus(int by)
{
	const Spot* s = spot_of(view.focus);
	int n = view.spots;
	int at = s ? (int) (s - view.spot) : by > 0 ? TOP_SPOTS - 1 : TOP_SPOTS;

	if (n <= TOP_SPOTS) {
		return;
	}
	do {
		at = (at + by + n) % n;
	} while (view.spot[at].id == ID_SCROLL);
	view.focus = view.spot[at].id;
	view.keys = 1;
	view.sheet_old = 1;
	show_focus();
	if (within(view.focus, ID_FIELD, FIELD_COUNT)) {
		edit(view.focus - ID_FIELD);
	}
	else {
		view.edit = -1;
	}
}

/* The next letter of a text, or the one before. A letter can have several bytes. */
static int letter_after(const char* s, int at)
{
	while (s[at] && (s[++at] & 0xc0) == 0x80) {
	}
	return at;
}

static int letter_before(const char* s, int at)
{
	while (at > 0 && (s[--at] & 0xc0) == 0x80) {
	}
	return at;
}

static Command edit_key(Key key)
{
	char* s = ui.field[view.edit];
	int from = view.caret;
	int to = view.caret;

	view.blink = 0;
	view.sheet_old = 1;
	switch (key) {
	case KEY_LEFT:
		view.caret = letter_before(s, view.caret);
		return CMD_NONE;
	case KEY_RIGHT:
		view.caret = letter_after(s, view.caret);
		return CMD_NONE;
	case KEY_HOME:
		view.caret = 0;
		return CMD_NONE;
	case KEY_END:
		view.caret = (int) strlen(s);
		return CMD_NONE;
	case KEY_BACKSPACE:
		from = letter_before(s, view.caret);
		break;
	case KEY_DELETE:
		to = letter_after(s, view.caret);
		break;
	default:
		return CMD_NONE;
	}
	memmove(s + from, s + to, strlen(s + to) + 1);
	view.caret = from;
	return from == to ? CMD_NONE : CMD_SAVE;
}

static int allowed(int which, u32 c)
{
	int digit = c >= '0' && c <= '9';
	int letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');

	switch (which) {
	case FIELD_PORT:
		return digit;
	case FIELD_ADDRESS:
		return digit || letter || c == '.' || c == '-';
	default:
		/* The game draws the letters of code page 1252. */
		return c >= ' ' && c != '"' && c != ';' && c != 127 && c < 256 && !(c > 127 && c < 160);
	}
}

Command ui_type(const char* utf8)
{
	static const int most[FIELD_COUNT] = {20, 20, 63, 5};
	char* s;
	int n;
	int letters = 0;
	int i;
	Command done = CMD_NONE;

	if (view.edit < 0) {
		return CMD_NONE;
	}
	s = ui.field[view.edit];
	for (i = 0; s[i]; i++) {
		letters += (s[i] & 0xc0) != 0x80;
	}
	while (*utf8) {
		const char* from = utf8;
		u32 c = utf8_next(&utf8);
		int bytes = (int) (utf8 - from);

		n = (int) strlen(s);
		if (!allowed(view.edit, c) || letters >= most[view.edit] || n + bytes >= FIELD_MAX) {
			continue;
		}
		memmove(s + view.caret + bytes, s + view.caret, (size_t) (n - view.caret + 1));
		memcpy(s + view.caret, from, (size_t) bytes);
		view.caret += bytes;
		letters++;
		sound_play(SOUND_TYPE, 0.5f, -0.4f);
		done = CMD_SAVE;
	}
	view.blink = 0;
	view.sheet_old = 1;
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
		if (view.edit >= 0) {
			view.edit = -1;
		}
		view.keys = 0;
		view.focus = 0;
		view.sheet_old = 1;
		return CMD_NONE;
	case KEY_ENTER:
		if (view.edit >= 0) {
			view.edit = -1;
			view.sheet_old = 1;
			return CMD_NONE;
		}
		return activate(view.keys && view.focus ? view.focus : ID_PLAY);
	default:
		break;
	}
	if (view.edit >= 0) {
		return edit_key(key);
	}
	if (within(view.focus, ID_SLIDER, 4) && (key == KEY_LEFT || key == KEY_RIGHT)) {
		int* v = ui.set + SET_MASTER + view.focus - ID_SLIDER;

		*v = (int) clampf((float) (*v + (key == KEY_LEFT ? -6 : 6)), 0, 127);
		view.sheet_old = 1;
		return CMD_SAVE;
	}
	switch (key) {
	case KEY_SPACE:
		return view.keys && view.focus ? activate(view.focus) : CMD_NONE;
	case KEY_LEFT:
	case KEY_UP:
		step_focus(-1);
		break;
	case KEY_RIGHT:
	case KEY_DOWN:
		step_focus(1);
		break;
	case KEY_PAGE_UP:
		view.scroll_to = clampf(view.scroll_to - 380, 0, view.scroll_max);
		break;
	case KEY_PAGE_DOWN:
		view.scroll_to = clampf(view.scroll_to + 380, 0, view.scroll_max);
		break;
	case KEY_HOME:
		view.scroll_to = 0;
		break;
	case KEY_END:
		view.scroll_to = view.scroll_max;
		break;
	default:
		break;
	}
	return CMD_NONE;
}
