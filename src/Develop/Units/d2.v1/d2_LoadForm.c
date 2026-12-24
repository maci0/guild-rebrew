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
#if defined(REBREW_GOLD)
int d2_CreateWindow(short, short, short, int, unsigned int);
#else
int d2_CreateWindow(int a, int b, int c, int d, int e);
#endif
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
#if defined(REBREW_GOLD)
int d2_AddWindowValueGauge(
	int x,
	int y,
	unsigned char barLength,
	int value,
	int maxValue,
	int resourceId,
	unsigned char flags,
	int windowId
);
#else
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#endif
#if defined(REBREW_GOLD)
void d2_PositionControl(short, short, int);
#else
void d2_PositionControl(int x, int y, int slot);
#endif

#define I32(p) (*(int*) (p))
#define S16(p) (*(short*) (p))
#define U8(p) (*(unsigned char*) (p))
#define F32(p) (*(float*) (p))

#if defined(REBREW_GOLD)
extern char* txt_TextEntries[18432];
extern char d2_Forms[];
extern int d2_CurrentFormIndex;
extern char d2_FormsPath[];
extern short d2_ViewportWidth;
/* ADDRESS: GOLD 0x004741e0 */
/* ADDRESS: GOLDDE 0x004741f0 */
int d2_LoadForm(short x, short y, char* name)
{
	int window_height;
	char message[256];
	char path[256] = "";
	char header[5];
	char* file;
	int version;
	int count;
	int slot;
	int dialogOff;
	int dialogWords;
	int* winSlot;
	int p;
	int* q;
	int i;
	int j;
	char* record;
	char* legacy_form_record;
	char* form_v2_parent_slot;
	char* window;
	char* current;
	int windowID;
	int resource;
	int element;
	char* coords;
	char* imageName;
	unsigned char* aux;
	unsigned char aux0;

	strcpy(path, name);
	if (!I32(((int) &d2_LoadFormDirectFlag))) {
		strcpy(path, (char*) d2_FormsPath);
		strcat(path, name);
		strcat(path, ".form");
	}
	file = vfs_Tfopen(path, "rb", (void*) vfs_RootDir);
	if (!file) {
		sprintf(message, "Konnte die Form\n %s\nnicht laden...", name);
		return -1;
	}
	vfs_ReadData(header, 1, 4, file);
	version = (signed char) header[3] - '0';
	header[4] = 0;
	if (version == 2) {
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData((void*) d2_FormRecordsV2, 0x101c, count, file);
	}
	else {
		version = 0;
		vfs_fseek(file, 0, 0);
		vfs_ReadData(&count, 4, 1, file);
		vfs_ReadData((void*) d2_FormRecordsV1, 0xed4, count, file);
	}
	slot = 1;
	CloseVfsStream(file);
	if (I32(((int) d2_Forms + 0x430))) {
		p = ((int) d2_Forms + 0x430);
		do {
			if (p >= ((int) d3_FlaggedObjects + 0x4)) {
				return -1;
			}
			q = (int*) (p + 0x2ac);
			p += 0x2ac;
			slot++;
		} while (*q);
		if (slot >= 0x30) {
			return -1;
		}
	}
	dialogOff = slot * 0x2ac;
	I32(dialogOff + ((int) d2_Forms + 0x194)) = I32(((int) &d2_MaxAllocatedElementId)) - 1;
	if (count > 0) {
		legacy_form_record = (char*) d2_FormRecordsV1;
		form_v2_parent_slot = (char*) ((char*) d2_FormRecordsV2 + 0xed0);
		dialogWords = slot * 0xab;
		winSlot = (int*) (dialogWords * 4 + ((int) d2_Forms + 0x4));
		i = 0;
		do {
			int ver = version;
			record = form_v2_parent_slot - 0xed0;
			switch (ver) {
			case 2: {
				if (I32(form_v2_parent_slot)) {
					p = I32((dialogWords + I32(form_v2_parent_slot)) * 4 + d2_Forms);
					file = (char*) &d2_Windows[p];
					windowID = d2_CreateChildWindow(
						(S16(record) - S16(file + 4)),
						(S16(form_v2_parent_slot - 0xece) - S16(file + 6)),
						S16(form_v2_parent_slot - 0xecc),
						S16(form_v2_parent_slot - 0xeca),
						I32(form_v2_parent_slot - 0xec8),
						p
					);
					*winSlot = windowID;
				}
				else {
					window_height = S16(form_v2_parent_slot - 0xeca);
					windowID = d2_CreateWindow(
						S16(record),
						S16(form_v2_parent_slot - 0xece),
						S16(form_v2_parent_slot - 0xecc),
						window_height,
						I32(form_v2_parent_slot - 0xec8)
					);
					*winSlot = windowID;
				}
				if (form_v2_parent_slot[0x7c]) {
					d2_SetBackgroundTexture(form_v2_parent_slot + 0x7c, d2_CurrentWindowId);
				}
				current = (char*) &d2_Windows[d2_CurrentWindowId];
				if ((U8(current + 0xc) & 1) && F32(form_v2_parent_slot + 0xbc) == flt_0_0) {
					I32(current + 0x394) = 0x3f266666;
				}
				else {
					I32(current + 0x394) = I32(form_v2_parent_slot + 0xbc);
				}
				break;
			}
			case 0: {
				record = legacy_form_record;
				p = I32(record + 0xe94);
				if (p) {
					int pWin = I32((dialogWords + p) * 4 + d2_Forms);
					file = (char*) &d2_Windows[pWin];
					p = pWin;
				}
				if (I32(record + 0xe94)) {
					*winSlot = d2_CreateChildWindow(
						(S16(record) - S16(file + 4)),
						(S16(record + 2) - S16(file + 6)),
						S16(record + 4),
						S16(record + 6),
						I32(record + 8),
						p
					);
				}
				else {
					*winSlot = d2_CreateWindow(
						S16(record),
						S16(record + 2),
						S16(record + 4),
						S16(record + 6),
						I32(record + 8)
					);
				}
			}
			}
			window = (char*) &d2_Windows[*winSlot];
			if (ver == 2) {
				S16(window + 0x27c) = d2_FindResourceByName(record[0xe90] ? record + 0xe90 : "_FONT");
				if (record[0xed4]) {
					resource = d2_FindResourceByName(record + 0xed4);
					I32(window + 0x388) = resource;
					d2_AddRefcount(resource);
				}
				S16(window + 0x10) = S16(record + 0xf14);
				S16(window + 0x12) = S16(record + 0xf16);
				S16(window + 0x14) = S16(record + 0xf18);
				S16(window + 0x16) = S16(record + 0xf1a);
				if (U8(window + 0xc) & 4) {
					resource = d2_FindResourceByName(record + 0xf90);
					I32(window + 0x278) = resource;
					if (resource == -1) {
						I32(window + 0x278) = I32(((int) &d2_WinBorderResourceId));
					}
				}
			}
			d2_Controls[I32(window + 0x26c)].f40 = dialogOff + (int) d2_Forms;
			windowID = *winSlot;
			I32(dialogOff + ((int) d2_Forms + 0x184))++;
			j = 0;
			if (S16(record + 0xcc) > 0) {
				coords = record + 0xc;
				imageName = record + 0x190;
				q = (int*) (record + 0xd90);
				do {
					if (q[-0x330] < 0x40) {
						resource = d2_FindResourceByName(imageName);
						if (resource != -1) {
							element = d2_AddElementToWindow(S16(coords), S16(coords + 0x60), resource, windowID);
							if (*q == 0x12) {
								d2_Controls[element].dirty = 1;
								d2_Controls[element].f4c = 0;
							}
							if (*q == 8) {
								d2_Controls[element].dirty = 0;
								d2_Controls[element].f4c = 1;
							}
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
					}
					if (q[-0x330] != 'C' || strcmp(imageName, str_empty) == 0) {
						if (q[-0x330] == 'A') {
							aux = (unsigned char*) q;
							aux0 = aux[0];
							element = d2_AddWindowInputIcon(
								S16(coords),
								S16(coords + 0x60),
								aux[1],
								aux[2],
								(unsigned char) aux0,
								windowID
							);
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
						else if (q[-0x330] == 'E') {
							aux = (unsigned char*) q;
							aux0 = aux[0];
							resource = d2_FindResourceByName(imageName);
							element = d2_AddWindowValueGauge(
								S16(coords),
								S16(coords + 0x60),
								U8(record + 0xf1c + j),
								0,
								100,
								resource,
								aux0,
								windowID
							);
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
					}
					else {
						resource = txt_FindEntryIndex(imageName);
						if (resource != -1) {
							element = d2_ShowTxt(S16(coords), S16(coords + 0x60), txt_TextEntries[resource], windowID);
							d2_Controls[element].f08 = txt_FindEntryIndex(imageName);
							d2_Controls[element].f40 = dialogOff + (int) d2_Forms;
						}
					}
					j++;
					q++;
					coords += 2;
					imageName += 0x40;
				} while (j < S16(record + 0xcc));
			}
			if (record[0xe50]) {
				resource = txt_FindEntryIndex(record + 0xe50);
				if (resource != -1) {
					strcpy(*(char**) (window + 0x2c), txt_TextEntries[resource]);
				}
				I32(window + 0x240) = resource;
			}
			else {
				I32(window + 0x240) = -1;
			}
			if (version == 0) {
				S16(window + 0x10) = S16(record + 0xe9c);
				S16(window + 0x12) = S16(record + 0xe9e);
				S16(window + 0x14) = S16(record + 0xea0);
				S16(window + 0x16) = S16(record + 0xea2);
				resource = S16(record + 0xe90);
				if (resource == 0) {
					resource = d2_FindResourceByName("_FONT");
				}
				S16(window + 0x27c) = resource;
				if (I32(record + 0xe98) >= 1) {
					I32(window + 0x388) = I32(record + 0xe98);
				}
			}
			i++;
			winSlot++;
			form_v2_parent_slot += 0x101c;
			legacy_form_record += 0xed4;
		} while (i < count);
	}
	I32(dialogOff + ((int) d2_Forms + 0x190)) = 1;
	I32(dialogOff + ((int) d2_Forms + 0x19c)) = 1;
	I32(dialogOff + ((int) d2_Forms + 0x1a0)) = 1;
	I32(dialogOff + d2_Forms) = slot;
	I32(((int) &d2_CurrentFormIndex)) = slot;
	I32(((int) &d2_LoadFormDirectFlag)) = 0;
	strcpy((char*) (dialogOff + ((int) d2_Forms + 0x22c)), name);
	window = (char*) &d2_Windows[I32(dialogOff + ((int) d2_Forms + 0x4))];
	if (x != 0 && y != 0) {
		d2_PositionControl(x, y, I32(window + 0x26c));
	}
	if ((int) S16(window + 4) + S16(window + 8) > (int) S16(((int) &d2_ViewportWidth))) {
		d2_PositionControl((S16(((int) &d2_ViewportWidth)) - S16(window + 8)), S16(window + 6), I32(window + 0x26c));
	}
	return slot;
}
#else
extern char d2_FormsPath[];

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

#define FORM_COUNT 48
#define FORMS ((FORM_SLOT*) d2_Forms)
/* A form starts with its index, so the word at the one based window number is that window's id. */
#define FORM_WORDS ((int*) d2_Forms)
#define WINDOWS ((FORM_WINDOW*) d2_Windows)
#define CONTROLS ((D2_CONTROL_TL*) d2_Controls)
#define FORM_FILE ((FORM_FILE_WINDOW*) d2_FormRecordsV2)
#define FORM_FILE_V0 ((FORM_FILE_WINDOW_V0*) d2_FormRecordsV1)

/* ADDRESS: GOLDTL 0x00470820 */
/* ADDRESS: GOLDDETL 0x00463d60 */
int d2_LoadForm(int x, int y, char* name)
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
			window->font = ((FORM_FILE_WINDOW_V0*) current)->font ? ((FORM_FILE_WINDOW_V0*) current)->font
																  : d2_FindResourceByName("_FONT");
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
	if (x || y) {
		d2_PositionControl(x, y, window->frame);
	}
	if (window->x + window->width > d2_ViewportWidth) {
		d2_PositionControl(d2_ViewportWidth - window->width, window->y, window->frame);
	}
	return slot;
}
#endif
