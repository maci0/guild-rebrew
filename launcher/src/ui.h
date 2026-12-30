/* The window of the launcher, without any system calls: state, layout, drawing and input. */
#ifndef LAUNCHER_UI_H
#define LAUNCHER_UI_H

#include "fix_table.h"
#include "gfx.h"
#include "strings.h"

enum {
	PAGE_PLAY,
	PAGE_FIXES,
	PAGE_SETTINGS,
	PAGE_GAMES,
	PAGES
};
enum {
	ENGLISH,
	GERMAN
};
enum {
	EDITION_TL,
	EDITION_CLASSIC
};
enum {
	SHOP_FOLDER,
	SHOP_GOG,
	SHOP_STEAM
};
enum {
	SET_MASTER,
	SET_MUSIC,
	SET_EFFECTS,
	SET_SPEECH,
	SET_FULL,
	SET_SIZE,
	SET_INTRO,
	SET_TOOLTIPS,
	SET_INVERT,
	SETS
};
enum {
	FIELD_NAME,
	FIELD_FAMILY,
	FIELD_ADDRESS,
	FIELD_PORT,
	FIELD_COUNT
};
enum {
	STATE_IDLE,
	STATE_STARTING,
	STATE_RUNNING
};

#define GAMES_MAX 7 /* as many as the page has room for */
#define FIXES_MAX 64
#define FIELD_MAX 72

typedef struct {
	char folder[260]; /* UTF-8, without a final backslash */
	char exe[2][32];  /* for each edition, empty if there is none */
	int module[2];    /* FIX_GOLD and so on, -1 for an unknown version */
	int language;
	int shop;
	int by_hand;
	int broken_paths;
	int wrapped; /* encrypted by Steam: the bytes are unknown until it runs */
} Game;

/* What the player asked for, returned by the input functions. */
typedef enum {
	CMD_NONE,
	CMD_PLAY,
	CMD_ADD,
	CMD_SEARCH,
	CMD_OPEN,   /* folder of ui.game[ui.target] */
	CMD_FORGET, /* ui.game[ui.target] */
	CMD_SAVE,   /* ui.set, ui.field or a preference changed */
	CMD_SELECT, /* another game became active: read its game.ini into ui.set and ui.field */
	CMD_DRAG,
	CMD_MINIMIZE,
	CMD_CLOSE,
	CMD_COPY_CODE
} Command;

typedef enum {
	KEY_TAB,
	KEY_BACKTAB,
	KEY_ENTER,
	KEY_SPACE,
	KEY_ESCAPE,
	KEY_LEFT,
	KEY_RIGHT,
	KEY_UP,
	KEY_DOWN,
	KEY_PAGE_UP,
	KEY_PAGE_DOWN,
	KEY_HOME,
	KEY_END,
	KEY_BACKSPACE,
	KEY_DELETE,
	KEY_NEXT_PAGE,
	KEY_LAST_PAGE
} Key;

typedef struct {
	/* Preferences, kept by the platform. */
	int german;   /* language of the launcher */
	int language; /* of the game */
	int edition;
	int motion;
	int sound;
	int met; /* not the first start: the opening is shorter */
	int join;
	unsigned char fix_on[FIXES_MAX];
	int chosen[2]; /* the game that stands for each language, -1 for none */
	/* From game.ini of the active game. */
	int set[SETS];
	char field[FIELD_COUNT][FIELD_MAX];
	/* Reported by the platform. */
	Game game[GAMES_MAX];
	int games;
	int searching;
	int state;
	float hour;
	int season;
	int minute;
	int notice; /* a StringId, or -1 */
	int notice_bad;
	/* Set by the interface. */
	int page;
	int target;
} Ui;

extern Ui ui;

void ui_init(void);
/* Builds the pictures for this scale. Returns 0 without memory. */
int ui_zoom(float zoom);
void ui_free(void);
/* Moves the animations. Returns 1 while anything but the town moves. */
int ui_tick(float seconds);
/* Whether the last frame no longer shows the state. */
int ui_stale(void);
/* Whether something moves so fast that half the pictures would show it. */
int ui_lively(void);
/* Call after a change of `ui` from outside. */
void ui_changed(void);
/* Rectangles that kept their previous pixels. Empty on a full redraw. */
typedef struct {
	Box paper;
	Box above_seal;
} Retained;

/* Draws the next frame over the last one. */
Retained ui_paint(Image* frame);

void ui_mouse(float x, float y);
void ui_mouse_leave(void);
Command ui_press(void);
Command ui_release(void);
void ui_wheel(float notches);
Command ui_key(Key key);
/* Text typed or pasted into a field. */
Command ui_type(const char* utf8);
int ui_editing(void);
/* Whether the pointer is on something that takes a click. */
int ui_hot(void);

/* The active game, or 0. */
const Game* ui_game(void);
/* FIX_GOLD and so on for the game that would start, or -1. */
int ui_module(void);
int ui_fix_active(int fix);
void ui_notice(int string, int bad);
const char* ui_rules_code(void);
void ui_copy_result(int success);

#endif
