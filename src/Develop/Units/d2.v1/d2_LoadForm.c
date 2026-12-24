#include <stdio.h>
#include <string.h>
#pragma intrinsic(memset)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
extern char d2_FormRecordsV1[96][3796];
extern char d2_FormRecordsV2[96][4124];
extern char* d3_FlaggedObjects[];
extern GOLD_GUI_WINDOW d2_Windows[];
extern char d2_Forms[];
extern char* txt_TextEntries[];

extern char str_empty[];
extern int d2_LoadFormDirectFlag;
extern int d2_MaxAllocatedElementId;
extern int d2_WinBorderResourceId;
extern int vfs_RootDir;

void* vfs_Tfopen(const char* name, const char* mode, void* root);
unsigned int vfs_ReadData(void* buf, unsigned int size, unsigned int count, void* stream);
int vfs_fseek(void* f, int off, int whence);
void CloseVfsStream(void* f);
int d2_CreateWindow(int a, int b, int c, int d, int e);
#if defined(REBREW_GOLD)
int d2_CreateChildWindow(short, short, short, short, unsigned int, int);
#else
int d2_CreateChildWindow(int x, int y, int width, int height, int flags, int parent);
#endif
void d2_SetBackgroundTexture(char* name, int win);
int d2_FindResourceByName(const char* name);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int txt_FindEntryIndex(const char*);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#if defined(REBREW_GOLD)
void d2_PositionControl(short, short, int);
#else
void d2_PositionControl(int x, int y, int slot);
#endif

extern char d2_FormsPath[];
#if defined(REBREW_GOLD)
extern int d2_CurrentFormIndex;
extern short d2_ViewportWidth;
#define FORM_COORD short
#else
#define FORM_COORD int
#endif

/* One window of a form file. Both file versions start with the same members. */
typedef struct FORM_FILE_WINDOW {
	short x;
	short y;
	short width;
	short height;
	int flags;
	short control_x[48];
	short control_y[48];
	short control_count;
	int control_kind[48];
	char control_name[48][64];
	int control_param[48];
	char caption[64];
	char font[64];   /* 0xe90 */
	int parent;      /* 0xed0, one based */
	char image[64];  /* 0xed4 */
	short margin[4]; /* 0xf14 */
	unsigned char gauge_length[48];
	char texture[64]; /* 0xf4c */
	float alpha;      /* 0xf8c */
	char border[64];  /* 0xf90 */
	char unk_fd0[0x4c];
} FORM_FILE_WINDOW; /* 0x101c */

/* One window of a form file without a version number. */
typedef struct FORM_FILE_WINDOW_V0 {
	short x;
	short y;
	short width;
	short height;
	int flags;
	char unk_00c[0xe84];
	short font;      /* 0xe90 */
	int parent;      /* 0xe94, one based */
	int image;       /* 0xe98 */
	short margin[4]; /* 0xe9c */
	char unk_ea4[0x30];
} FORM_FILE_WINDOW_V0; /* 0xed4 */

#if defined(REBREW_GOLD)
typedef struct FORM_SLOT {
	int index;
	int windows[96];
	int window_count; /* 0x184 */
	char unk_188[8];
	int used;         /* 0x190 */
	int last_control; /* 0x194 */
	int unk_198;
	int unk_19c;
	int unk_1a0;
	char unk_1a4[0x88];
	char name[0x80]; /* 0x22c */
} FORM_SLOT;         /* 0x2ac */

typedef struct FORM_WINDOW {
	int index;
	short x;
	short y;
	short width;
	short height;
	int flags; /* 0x0c */
	short margin[4];
	int* controls;
	int control_count;
	char unk_020[0xc];
	char* caption; /* 0x2c */
	char unk_030[0x210];
	int caption_id; /* 0x240 */
	char unk_244[0x28];
	int frame; /* 0x26c */
	char unk_270[8];
	int border; /* 0x278 */
	short font; /* 0x27c */
	char unk_27e[0x10a];
	int image; /* 0x388 */
	char unk_38c[8];
	float alpha; /* 0x394 */
	char unk_398[0x2c];
} FORM_WINDOW; /* 0x3c4 */

/* Gold view of a control record; the member names follow the T&L record. */
typedef struct D2_CONTROL_TL {
	char unk_000[8];
	int value_008;
	char unk_00c[0x34];
	int value_050; /* 0x040 */
	char unk_044[4];
	int value_058; /* 0x048 */
	int value_05c; /* 0x04c */
	char unk_050[0x29c];
} D2_CONTROL_TL; /* 0x2ec */
#else
typedef struct FORM_SLOT {
	int index;
	int windows[96];
	int window_count; /* 0x184 */
	char unk_188[8];
	int used;         /* 0x190 */
	int last_control; /* 0x194 */
	int unk_198;
	int unk_19c;
	int unk_1a0;
	char unk_1a4[0x90];
	char name[0x88]; /* 0x234 */
} FORM_SLOT;         /* 0x2bc */

typedef struct FORM_WINDOW {
	int index;
	int x;
	int y;
	int width;
	int height;
	int flags; /* 0x14 */
	int margin[4];
	int* controls;
	int control_count;
	char unk_030[0xc];
	char* caption; /* 0x3c */
	char unk_040[0x210];
	int caption_id; /* 0x250 */
	char unk_254[0x28];
	int frame; /* 0x27c */
	char unk_280[8];
	int border; /* 0x288 */
	int font;   /* 0x28c */
	char unk_290[0x108];
	int image; /* 0x398 */
	char unk_39c[8];
	float alpha; /* 0x3a4 */
	char unk_3a8[0x24];
} FORM_WINDOW; /* 0x3cc */
#endif

#define FORM_COUNT 48
#define FORMS ((FORM_SLOT*) d2_Forms)
/* A form starts with its index, so the word at the one based window number is that window's id. */
#define FORM_WORDS ((int*) d2_Forms)
#define WINDOWS ((FORM_WINDOW*) d2_Windows)
#define CONTROLS ((D2_CONTROL_TL*) d2_Controls)
#define FORM_FILE ((FORM_FILE_WINDOW*) d2_FormRecordsV2)
#define FORM_FILE_V0 ((FORM_FILE_WINDOW_V0*) d2_FormRecordsV1)

/* ADDRESS: GOLDTL 0x00470820 */
/* ADDRESS: GOLD 0x004741e0 */
/* ADDRESS: GOLDDE 0x004741f0 */
/* ADDRESS: GOLDDETL 0x00463d60 */
int d2_LoadForm(FORM_COORD x, FORM_COORD y, char* name)
{
	char message[256];
	char path[256] = "";
	char header[5];
	void* file;
	int version;
	int count;
	int slot;
	int i;
	int j;
	int parent_id;
	int number;
	unsigned int form_word;
	FORM_WINDOW* parent;
	FORM_FILE_WINDOW* record;
	FORM_FILE_WINDOW* current;
	FORM_WINDOW* window;
	int window_id;
	int control;
	int text_control;
	int text;
#if defined(REBREW_GOLD)
	int resource;
#endif
	unsigned char param;
	int wide;
	int high;

	strcpy(path, name);
	if (!d2_LoadFormDirectFlag) {
		strcpy(path, d2_FormsPath);
		strcat(path, name);
		strcat(path, ".form");
	}
	file = vfs_Tfopen(path, "rb", (void*) vfs_RootDir);
	if (!file) {
		sprintf(message, "Konnte die Form\n %s\nnicht laden...", name);
		return -1;
	}
	vfs_ReadData(header, 1, 4, file);
	header[4] = 0;
	version = (signed char) header[3] - '0';
	if (version == 2) {
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData(d2_FormRecordsV2, sizeof(FORM_FILE_WINDOW), count, file);
	}
	else {
		version = 0;
		vfs_fseek(file, 0, 0);
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData(d2_FormRecordsV1, sizeof(FORM_FILE_WINDOW_V0), count, file);
	}
	CloseVfsStream(file);
	i = 1;
	while (FORMS[i].window_count) {
		if (i >= FORM_COUNT) {
			return -1;
		}
		i++;
	}
	if (i >= FORM_COUNT) {
		return -1;
	}
	slot = i;
	FORMS[slot].last_control = d2_MaxAllocatedElementId - 1;
	for (i = 0; i < count; i++) {
		form_word = slot * (sizeof(FORM_SLOT) / sizeof(int));
		current = &FORM_FILE[i];
		record = current;
		if (version == 0) {
			record = (FORM_FILE_WINDOW*) &FORM_FILE_V0[i];
			current = record;
			number = ((FORM_FILE_WINDOW_V0*) record)->parent;
			if (((FORM_FILE_WINDOW_V0*) record)->parent) {
				parent_id = FORM_WORDS[form_word + number];
				parent = &WINDOWS[parent_id];
			}
		}
		if (version == 2) {
			if (record->parent) {
				parent_id = FORM_WORDS[form_word + record->parent];
				parent = &WINDOWS[parent_id];
			}
			if (record->parent) {
				FORMS[slot].windows[i] = d2_CreateChildWindow(
					(short) (record->x - parent->x),
					(short) (record->y - parent->y),
					record->width,
					record->height,
					record->flags,
					parent_id
				);
			}
			else {
				FORMS[slot].windows[i] =
					d2_CreateWindow(record->x, record->y, record->width, record->height, record->flags);
			}
			if (record->texture[0]) {
				d2_SetBackgroundTexture(record->texture, d2_CurrentWindowId);
			}
			if ((WINDOWS[d2_CurrentWindowId].flags & 1) && record->alpha == 0.0f) {
				WINDOWS[d2_CurrentWindowId].alpha = 0.65f;
			}
			else {
				WINDOWS[d2_CurrentWindowId].alpha = record->alpha;
			}
		}
		if (version == 0) {
			if (number) {
				FORMS[slot].windows[i] = d2_CreateChildWindow(
					(short) (record->x - parent->x),
					(short) (record->y - parent->y),
					record->width,
					record->height,
					record->flags,
					parent_id
				);
			}
			else {
				FORMS[slot].windows[i] =
					d2_CreateWindow(record->x, record->y, record->width, record->height, record->flags);
			}
		}
		window = &WINDOWS[FORMS[slot].windows[i]];
		if (version == 2) {
			if (current->font[0]) {
				window->font = d2_FindResourceByName(current->font);
			}
			else {
				window->font = d2_FindResourceByName("_FONT");
			}
			if (current->image[0]) {
				window->image = d2_FindResourceByName(current->image);
				d2_AddRefcount(window->image);
			}
			window->margin[0] = current->margin[0];
			window->margin[1] = current->margin[1];
			window->margin[2] = current->margin[2];
			window->margin[3] = current->margin[3];
			if (window->flags & 4) {
				window->border = d2_FindResourceByName(current->border);
				if (window->border == -1) {
					window->border = d2_WinBorderResourceId;
				}
			}
		}
		CONTROLS[WINDOWS[FORMS[slot].windows[i]].frame].value_050 = (int) &FORMS[slot];
		window_id = FORMS[slot].windows[i];
		FORMS[slot].window_count++;
		for (j = 0; j < current->control_count; j++) {
			if (current->control_kind[j] < 0x40) {
#if defined(REBREW_GOLD)
				resource = d2_FindResourceByName(current->control_name[j]);
				if (resource != -1) {
					control = d2_AddElementToWindow(current->control_x[j], current->control_y[j], resource, window_id);
					if (current->control_param[j] == 0x12) {
						CONTROLS[control].value_058 = 1;
						CONTROLS[control].value_05c = 0;
					}
					if (current->control_param[j] == 8) {
						CONTROLS[control].value_058 = 0;
						CONTROLS[control].value_05c = 1;
					}
					CONTROLS[control].value_050 = (int) &FORMS[slot];
				}
#else
				control = d2_AddElementToWindow(
					current->control_x[j],
					current->control_y[j],
					d2_FindResourceByName(current->control_name[j]),
					window_id
				);
				if (current->control_param[j] == 0x12) {
					CONTROLS[control].value_058 = 1;
					CONTROLS[control].value_05c = 0;
				}
				if (current->control_param[j] == 8) {
					CONTROLS[control].value_058 = 0;
					CONTROLS[control].value_05c = 1;
				}
				CONTROLS[control].value_050 = (int) &FORMS[slot];
#endif
			}
			if (current->control_kind[j] == 'C' && strcmp(current->control_name[j], str_empty) != 0) {
				text = txt_FindEntryIndex(current->control_name[j]);
				if (text != -1) {
					text_control =
						d2_ShowTxt(current->control_x[j], current->control_y[j], txt_TextEntries[text], window_id);
					CONTROLS[text_control].value_008 = txt_FindEntryIndex(current->control_name[j]);
					CONTROLS[text_control].value_050 = (int) &FORMS[slot];
				}
			}
			else if (current->control_kind[j] == 'A') {
				param = (unsigned char) current->control_param[j];
				wide = (current->control_param[j] >> 8) & 0xff;
				high = (current->control_param[j] >> 16) & 0xff;
				control = ((
					int (*)(int, int, int, int, unsigned char, int)
				) d2_AddWindowInputIcon)(current->control_x[j], current->control_y[j], wide, high, param, window_id);
				CONTROLS[control].value_050 = (int) &FORMS[slot];
			}
			else if (current->control_kind[j] == 'E') {
				param = (unsigned char) current->control_param[j];
				control = d2_AddWindowValueGauge(
					current->control_x[j],
					current->control_y[j],
					current->gauge_length[j],
					0,
					100,
					d2_FindResourceByName(current->control_name[j]),
					param,
					window_id
				);
				CONTROLS[control].value_050 = (int) &FORMS[slot];
			}
		}
		if (current->caption[0]) {
			text = txt_FindEntryIndex(current->caption);
			if (text != -1) {
				strcpy(window->caption, txt_TextEntries[text]);
			}
			window->caption_id = text;
		}
		else {
			window->caption_id = -1;
		}
		if (version == 0) {
			window->margin[0] = ((FORM_FILE_WINDOW_V0*) current)->margin[0];
			window->margin[1] = ((FORM_FILE_WINDOW_V0*) current)->margin[1];
			window->margin[2] = ((FORM_FILE_WINDOW_V0*) current)->margin[2];
			window->margin[3] = ((FORM_FILE_WINDOW_V0*) current)->margin[3];
			if (((FORM_FILE_WINDOW_V0*) current)->font) {
				window->font = ((FORM_FILE_WINDOW_V0*) current)->font;
			}
			else {
				window->font = d2_FindResourceByName("_FONT");
			}
			if (((FORM_FILE_WINDOW_V0*) current)->image > 0) {
				window->image = ((FORM_FILE_WINDOW_V0*) current)->image;
			}
		}
	}
	FORMS[slot].used = 1;
	FORMS[slot].unk_19c = 1;
	FORMS[slot].unk_1a0 = 1;
	FORMS[slot].index = slot;
	d2_CurrentFormIndex = slot;
	d2_LoadFormDirectFlag = 0;
	strcpy(FORMS[slot].name, name);
	window = &WINDOWS[FORMS[slot].windows[0]];
#if defined(REBREW_GOLD)
	if (x && y) {
#else
	if (x || y) {
#endif
		d2_PositionControl(x, y, window->frame);
	}
	if (window->x + window->width > d2_ViewportWidth) {
		d2_PositionControl(d2_ViewportWidth - window->width, window->y, window->frame);
	}
	return slot;
}
