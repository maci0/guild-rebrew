#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
#if defined(REBREW_GOLD)
int d2_SetForm(int k, int i);
int io_AppendText(char* format_selector, ...);
int d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3);
void* gv_FindSlotEntryFiltered(
	void* predicate_context,
	void* building_record,
	void* slot_cursor,
	int (*predicate)(void*, void*),
	int kind
);
int gm_GetEntitySlotIndex(int owner, void* item);
int d2_AddElementToWindow(short x, short y, int image, int window);
int he_HasActiveGrabpflege(char* p, int a, int b);
void d2_UpdateWindowScroll(int win);

extern int d2_GraveSlotIconIds[];
extern int g_5eecc0[];

typedef struct SlotItem {
	int id;
	int flag;
} SlotItem;

typedef struct DialogEntry {
	int btn;
	SlotItem* item;
	int id;
	unsigned char kind;
	char pad_0d[3];
} DialogEntry;

typedef struct DialogState {
	int handle;
	int field_04;
	int slot;
	char pad_0c[8];
	int owner;
	char pad_18[24];
	int type;
	DialogEntry entries[16];
	int selected;
} DialogState;

typedef struct Control {
	char pad_00[40];
	int field_28;
	int field_2c;
	char pad_30[28];
	int field_4c;
	char pad_50[368];
	int field_1c0;
	char pad_1c4[296];
} Control;

typedef struct SpinWindow {
	int field_00;
	char pad_04[24];
	int field_1c;
	char pad_20[932];
} SpinWindow;

extern Control* d2_Controls;
extern SpinWindow g_f8f368[];
/* ADDRESS: GOLD 0x00582b80 */
/* ADDRESS: GOLDDE 0x005828c0 */
void d2_PopulateBuildingSlotList(char* building, DialogState* st, int type)
{
	int saved;
	int id1;
	int id2;
	int count;
	SlotItem* item;
	DialogEntry* de;

	saved = 0;
	if (type == st->type) {
		saved = g_f8f368[st->slot].field_00;
	}
	d2_SetForm(st->handle, 2);
	io_AppendText("$C");
	d2_SetForm(st->handle, 4);
	io_AppendText("$C");
	d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &id2, &id1, &type);
	item = (SlotItem*) gv_FindSlotEntryFiltered(0, building, 0, 0, st->type);
	count = 0;
	if (item != 0) {
		de = st->entries;
		do {
			de->item = item;
			de->id = item->id;
			de->kind = gm_GetEntitySlotIndex(*(int*) (building + 0x65), item);
			if (item->flag == -1) {
				de->btn = d2_AddElementToWindow(1, count * 0x35 + 2, d2_GraveSlotIconIds[st->type], st->slot);
			}
			else {
				de->btn = d2_AddElementToWindow(1, count * 0x35 + 2, g_5eecc0[st->type], st->slot);
			}
			if (he_HasActiveGrabpflege(building, item->id, de->kind)) {
				d2_AddElementToWindow(0xf, count * 0x35 + 9, 0x7de, st->slot);
			}
			d2_Controls[de->btn].field_4c = 1;
			d2_Controls[de->btn].field_1c0 = 3;
			item = (SlotItem*) gv_FindSlotEntryFiltered(0, building, item, 0, st->type);
			count++;
			de++;
		} while (item != 0);
	}
	if (st->selected >= count) {
		st->selected = 0;
	}
	d2_Controls[st->selected].field_2c = 1;
	d2_Controls[st->entries[st->selected].btn].field_28 = 1;
	if (count < 16) {
		int* clear_p;
		int clear_n;
		clear_p = &st->entries[count].id;
		clear_n = 16 - count;
		do {
			clear_p[-1] = 0;
			*clear_p = 0xff;
			*(unsigned char*) (clear_p + 1) = 0xff;
			clear_p[-2] = -1;
			clear_p += 4;
			clear_n--;
		} while (clear_n != 0);
	}
	g_f8f368[st->slot].field_00 = saved;
	g_f8f368[st->slot].field_1c = 0x35;
	d2_UpdateWindowScroll(st->slot);
}
#else
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void* gv_FindSlotEntryFiltered(int, char*, void*, void*, int);
char gm_GetEntitySlotIndex(int, int*);
int d2_AddElementToWindow(int, int, int, int);
int he_HasActiveGrabpflege(char*, int, int);
void d2_UpdateWindowScroll(int);

extern char* d2_Controls;
extern int d2_GraveyardActiveSlotIcons[4];
extern int d2_GraveSlotIconIds[4];
extern char str_dollar_C[];

typedef struct SlotItem {
	int id;   /* 0x00 */
	int flag; /* 0x04 */
} SlotItem;

typedef struct DialogEntry {
	int btn;            /* 0x00 */
	SlotItem* item;     /* 0x04 */
	int id;             /* 0x08 */
	unsigned char kind; /* 0x0c */
	char pad_0d[3];
} DialogEntry;

typedef struct DialogState {
	int handle; /* 0x00 */
	int filter; /* 0x04 */
	int slot;   /* 0x08 */
	char pad_0c[0x08];
	int owner; /* 0x14 */
	char pad_18[0x18];
	int type;                /* 0x30 */
	DialogEntry entries[16]; /* 0x34 */
	int selected;            /* 0x134 */
} DialogState;

/* Block fill: zero (or, for the value variant, fill with the low byte of eax)
 * the ebx bytes at edi: bytewise up to a 4-byte boundary, then dwords, then
 * the tail. Inputs: edi destination, ebx byte count. Clobbers eax, ebx, ecx
 * and edi; the compiler saves the ebx and edi it sees used. Asm because the
 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
 * emits this sequence (docs/handwritten-asm.md). */

/* ADDRESS: GOLDTL 0x0058b1f0 */
/* ADDRESS: GOLDDETL 0x00570eb0 */
void d2_PopulateBuildingSlotList(char* building, DialogState* st, unsigned int type)
{
	int saved;
	int id1;
	int count;
	int i;
	int y;
	int icon;
	SlotItem* item;
	DialogEntry* de;

	saved = 0;
	if (type == (unsigned int) st->type) {
		saved = *(int*) (((int) d2_Windows + 0x258) + st->slot * 0x3cc);
	}
	d2_SetForm(st->handle, 2);
	io_AppendText((char*) ((int) str_dollar_C));
	d2_SetForm(st->handle, 4);
	io_AppendText((char*) ((int) str_dollar_C));
	d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &count, &id1, (int*) &type);

	item = gv_FindSlotEntryFiltered(0, building, 0, 0, st->type);
	count = 0;
	if (item != 0) {
		y = 2;
		de = st->entries;
		do {
			de->item = item;
			de->id = item->id;
			de->kind = gm_GetEntitySlotIndex(*(int*) (*(char* volatile*) &building + 0x65), (int*) item);
			if (item->flag == -1) {
				icon = d2_GraveSlotIconIds[st->type];
			}
			else {
				icon = d2_GraveyardActiveSlotIcons[st->type];
			}
			de->btn = d2_AddElementToWindow(1, y, icon, st->slot);
			if (he_HasActiveGrabpflege(*(char* volatile*) &building, item->id, de->kind)) {
				d2_AddElementToWindow(0xf, y + 7, 0x7de, st->slot);
			}
			*(int*) ((char*) d2_Controls + 0x5c + de->btn * 0x2f4) = 1;
			*(int*) ((char*) d2_Controls + 0x1d0 + de->btn * 0x2f4) = 3;
			item = gv_FindSlotEntryFiltered(0, *(char* volatile*) &building, item, 0, st->type);
			count++;
			y += 0x35;
			de++;
		} while (item != 0);
	}
	if (st->selected >= count) {
		st->selected = 0;
	}
	*(int*) ((char*) d2_Controls + 0x3c + st->selected * 0x2f4) = 1;
	*(int*) ((char*) d2_Controls + 0x38 + st->entries[st->selected].btn * 0x2f4) = 1;
	if (count < 0x10) {
		for (i = count; i < 0x10; i++) {
			de = &st->entries[i];
			de->item = 0;
			de->id = 0xff;
			de->kind = 0xff;
			de->btn = -1;
		}
	}
	*(int*) (((int) d2_Windows + 0x258) + st->slot * 0x3cc) = saved;
	*(int*) (((int) d2_Windows + 0x258) + st->slot * 0x3cc + 0x1c) = 0x35;
	d2_UpdateWindowScroll(st->slot);
}
#endif
