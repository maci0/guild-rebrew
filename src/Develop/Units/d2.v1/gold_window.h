#ifndef GOLD_WINDOW_H
#define GOLD_WINDOW_H

typedef struct GOLD_GUI_WINDOW {
	int index; /* 0x000 */
	short x;
	short y;
	short width;
	short height;
	int window_flags;
	short text_margin[4]; /* 0x010: left, right, top, bottom */
	int* list;
	short count;
	char pad_01e[2];        /* 0x01e: alignment pad */
	int background_surface; /* 0x020 */
	int overlay_surface;    /* 0x024 */
	int surface;
	char* text_buffer;
	char unk_030[0x214];
	int limit;
	int scroll;
	char scroll_state[0x18];
	int step;
	char unk_268[4];
	int id;
	int unk_270;            /* 0x270: redraw countdown */
	int unk_274;            /* 0x274 */
	int border_resource_id; /* 0x278 */
	short font;
	char unk_27e[2];
	int active;
	char unk_284[0x108];
	int map_preview_enabled;
	void* background_texture;
	float alpha; /* 0x394 */
	int margin[4];
	int child[3];
	int button_count; /* 0x3b4 */
	int control[3];
} GOLD_GUI_WINDOW;
/* SIZE 0x3c4 */
typedef char GOLD_GUI_WINDOW_size_check[(sizeof(GOLD_GUI_WINDOW) == 0x3c4) ? 1 : -1];

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif

#endif
