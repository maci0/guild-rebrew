int __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void* __cdecl FindSlotEntryFiltered(int, char*, void*, void*, int);
char __cdecl gm_GetEntitySlotIndex(int, int*);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl he_HasActiveGrabpflege(char*, int, int);
void __cdecl d2_UpdateWindowScroll(int);

extern void* d2_Controls;
extern char g_1016198[];
extern int d2_GraveyardActiveSlotIcons[4];
extern int d2_GraveSlotIconIds[4];
extern char str_dollar_C[];

typedef struct SlotItem {
	int id;                     /* 0x00 */
	int flag;                   /* 0x04 */
} SlotItem;

typedef struct DialogEntry {
	int btn;                    /* 0x00 */
	SlotItem* item;             /* 0x04 */
	int id;                     /* 0x08 */
	unsigned char kind;         /* 0x0c */
	char pad_0d[3];
} DialogEntry;

typedef struct DialogState {
	int handle;                 /* 0x00 */
	int filter;                 /* 0x04 */
	int slot;                   /* 0x08 */
	char pad_0c[0x08];
	int owner;                  /* 0x14 */
	char pad_18[0x18];
	int type;                   /* 0x30 */
	DialogEntry entries[16];    /* 0x34 */
	int selected;               /* 0x134 */
} DialogState;

/* Fills the slot-detail dialog: one row per occupied slot of the requested
 * type, marks the selected row and clears the unused rows. */

/* ADDRESS: GOLDTL 0x0058b1f0 */
/* ADDRESS: GOLDDE 0x00570eb0 */
void __cdecl d2_PopulateBuildingSlotList(char* building, DialogState* st, unsigned int type)
{
	SlotItem* item;
	DialogEntry* de;
	int saved;
	int count;
	int i;
	int id1;

	count = 0;
	saved = 0;
	if (type == (unsigned int) st->type) {
		saved = *(int*) (g_1016198 + st->slot * 0x3cc);
	}
	d2_SetForm(st->handle, 2);
	io_AppendText((char*) ((int) str_dollar_C));
	d2_SetForm(st->handle, 4);
	io_AppendText((char*) ((int) str_dollar_C));
	{
		int id2;
		d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &id2, &id1, (int*) &type);
	}

	item = FindSlotEntryFiltered(0, building, 0, 0, st->type);
	if (item != 0) {
		register int y = 2;
		de = st->entries;
		do {
			de->item = item;
			de->id = item->id;
			de->kind = gm_GetEntitySlotIndex(*(int*) (building + 0x65), (int*) item);
			de->btn = d2_AddElementToWindow(1, y, (item->flag == -1) ? d2_GraveSlotIconIds[st->type] : d2_GraveyardActiveSlotIcons[st->type], st->slot);
			if (he_HasActiveGrabpflege(building, item->id, de->kind)) {
				d2_AddElementToWindow(0xf, y + 7, 0x7de, st->slot);
			}
			*(int*) ((char*) d2_Controls + 0x5c + de->btn * 0x2f4) = 1;
			*(int*) ((char*) d2_Controls + 0x1d0 + de->btn * 0x2f4) = 3;
			item = FindSlotEntryFiltered(0, building, item, 0, st->type);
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
	*(int*) (g_1016198 + st->slot * 0x3cc) = saved;
	*(int*) (g_1016198 + st->slot * 0x3cc + 0x1c) = 0x35;
	d2_UpdateWindowScroll(st->slot);
}
