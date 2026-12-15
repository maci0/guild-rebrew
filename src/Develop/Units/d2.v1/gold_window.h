#ifndef GOLD_WINDOW_H
#define GOLD_WINDOW_H

typedef struct {
	char unk_000[4];
	short x;
	short y;
	short width;
	short height;
	int window_flags;
	char unk_010[0x08];
	int* list;
	short count;
	char unk_01e[0x0a];
	int surface;
	char* text_buffer;
	char unk_030[0x214];
	int limit;
	int scroll;
	char scroll_state[0x18];
	int step;
	char unk_268[4];
	int id;
	char unk_270[0x0c];
	short font;
	char unk_27e[2];
	int active;
	char unk_284[0x108];
	int map_preview_enabled;
	void* background_texture;
	char unk_394[4];
	int margin[4];
	int child[3];
	char unk_3b4[4];
	int control[3];
} GOLD_GUI_WINDOW;
/* SIZE 0x3c4 */

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif

#endif
