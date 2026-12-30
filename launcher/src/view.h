/* The state of the window and what its parts share. Only the ui and page files include this. */
#ifndef LAUNCHER_VIEW_H
#define LAUNCHER_VIEW_H

#include "charter.h"
#include "scene.h"
#include "seal.h"
#include "text.h"
#include "ui.h"

/* Columns of the text on the charter. */
#define TEXT_LEFT 130.0f
#define TEXT_RIGHT 596.0f
#define CONTROL_X 252.0f
#define SEAL_X 604.0f
#define SEAL_Y 602.0f
#define LIST_TOP 158.0f
#define LIST_LOW 684.0f
#define SCROLL_X 514.0f
#define SCROLL_LOW 668.0f
#define TOP_SPOTS 4

/* When the parts of the opening begin, in seconds. */
#define UNROLL 0.95f /* the charter has unrolled */
#define POUR 0.78f
#define STAMP 1.3f

/* The controls. Those with several values take one number for each. */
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

/* The first page paints these at the same time, each with its own canvas. */
enum {
	PLAY_INITIAL,
	PLAY_BADGE,
	PLAY_CARDS,
	PLAY_ORNAMENTS
};

/* Where a control takes a click. */
typedef struct {
	int id;
	float x;
	float y;
	float w;
	float h;
} Spot;

typedef struct {
	float zoom;
	/* Pictures, and what they were painted for. */
	Image stage; /* the town alone, which the river mirrors */
	Image paper; /* the empty charter */
	Image sheet; /* the charter with its text */
	Image vine;
	Image initial;
	Image title[2]; /* in dark and in light ink */
	Gfx controls;
	Gfx overlay;
	Gfx ornaments[PLAY_ORNAMENTS];
	ArmsPaint badge;
	float painted_growth[FIXES_MAX];
	float sheen;
	int card_season;
	float card_hour; /* of the light on the card */
	Box paper_cover; /* where the charter hides the town */
	float shown_hour;
	int shown_season;
	/* What has to be painted again. */
	int cover_old;
	int sheet_old;
	int still_old;
	int all_old;
	int sparkled;
	/* The seal shows which rules are changed. */
	Arms arms;
	u32 rules;
	char code[6];
	float copy_time; /* seconds that the result of copying the code still shows */
	int copied;
	/* Controls. Heat and choice move toward their targets. */
	Spot spot[TOP_SPOTS + 96];
	int spots;
	float heat[IDS];
	float pick[IDS];
	unsigned char picked[IDS];
	float grown[FIXES_MAX]; /* leaves of the vine. A negative one waits. */
	float turn;             /* how far a new page has appeared, 0 to 1 */
	float scroll;
	float scroll_to;
	float scroll_max;
	/* Input. */
	Point mouse;
	int inside;
	int hover;
	int down;
	int focus;
	int keys;     /* the focus shows only after a key */
	float grab;   /* where the mouse holds the scroll bar */
	double heard; /* when the last hover sounded */
	int edit;     /* the field that takes letters, or -1 */
	int caret;
	float blink;
	float slide; /* how far a long text has moved to the left */
	/* Time. */
	double elapsed;
	float seconds;
	float shift; /* hours the player pushed the sun ahead */
	float shift_to;
	float fall; /* seconds since the first star, or -1 */
	int falling;
	float intro; /* seconds since the start, or -1 when all is in place */
	int stamped;
	float shake;
	float melt; /* how far the wax has set, 0 to 1 */
	float press;
	float embers;
	Point light; /* the lamp, from the middle of the seal */
} View;

extern View view;

/* ui.c */
const char* tr(int s);
int fix_offered(int fix);
int active_fixes(void);
/* Draws the arms for the changed rules anew if they differ. */
void read_rules(void);
/* The fall from the stars is long once and short at every other start. */
float fall_time(void);

/* ui_controls.c. Each draws a control and marks its spot. Those that return a number say where the next may start. */
void spot(int id, float x, float y, float w, float h);
/* The spot of a control on the present page, or 0. */
const Spot* spot_of(int id);
/* The topmost control at a point. */
int spot_at(float x, float y);
/* Notes whether a control is chosen. Returns how far its mark has been drawn, 0 to 1. */
float pick(int id, int on);
void heading(Gfx* g, float y, int s);
float option(Gfx* g, int id, float x, float y, const char* s, int chosen, int faint);
float action_link(Gfx* g, int id, int face, float size, float x, float y, const char* s);
void check(Gfx* g, int id, float x, float y, const char* s, int on);
void slider(Gfx* g, int id, float y, int label, int value);
void field(Gfx* g, int which, float x, float y, float w, int used);
/* The light behind a row under the mouse. */
void row_glow(Gfx* g, float y, float w, float h, float heat);
/* A small picture of the town for one of the editions. */
void card(Gfx* g, float x, float y, float size, int classic);
/* The code of the rules with a link that copies it, below or beside the arms. */
void rule_seal(Gfx* g, int compact);
void badge(Gfx* g, float cx, float y, float w);
void focus_ring(Gfx* g);

/* page_*.c */
void page_play(Gfx* g);
void page_fixes(Gfx* g);
void page_settings(Gfx* g);
void page_games(Gfx* g);
/* How far the mouse has moved the shine on the gold, 0 to 1. */
float play_sheen(void);

/* ui_sheet.c */
void draw_sheet(void);

#endif
