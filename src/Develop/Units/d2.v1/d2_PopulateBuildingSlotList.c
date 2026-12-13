int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void* FindSlotEntryFiltered(int, char*, void*, void*, int);
char gm_GetEntitySlotIndex(int, int*);
int d2_AddElementToWindow(int, int, int, int);
int he_HasActiveGrabpflege(char*, int, int);
void d2_UpdateWindowScroll(int);

extern char* d2_Controls;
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
void d2_PopulateBuildingSlotList(char* building, DialogState* st, unsigned int type)
{
	int saved;
	int id1;
	int count;
	int i;
	register int y;
	SlotItem* item;
	DialogEntry* de;
	register int slotTmp;
	register int n;

	saved = 0;
	if (type == (unsigned int) st->type) {
		saved = *(int*) (0x1016198 + st->slot * 0x3cc);
	}
	d2_SetForm(st->handle, 2);
	io_AppendText((char*) ((int) str_dollar_C));
	d2_SetForm(st->handle, 4);
	io_AppendText((char*) ((int) str_dollar_C));
	d2_CreateWindowScrollbar(0, 0, st->owner, st->slot, 0x35, &count, &id1, (int*) &type);

	item = FindSlotEntryFiltered(0, building, 0, 0, st->type);
	count = 0;
	if (item != 0) {
		y = 2;
		de = st->entries;
		do {
			de->item = item;
			de->id = item->id;
			de->kind = gm_GetEntitySlotIndex(*(int*) (*(char* volatile*) &building + 0x65), (int*) item);
			slotTmp = st->slot;
			de->btn = d2_AddElementToWindow(
				1,
				y,
				(item->flag == -1) ? d2_GraveSlotIconIds[st->type] : d2_GraveyardActiveSlotIcons[st->type],
				slotTmp
			);
			if (he_HasActiveGrabpflege(*(char* volatile*) &building, item->id, de->kind)) {
				d2_AddElementToWindow(0xf, y + 7, 0x7de, st->slot);
			}
			*(int*) ((char*) d2_Controls + 0x5c + de->btn * 0x2f4) = 1;
			*(int*) ((char*) d2_Controls + 0x1d0 + de->btn * 0x2f4) = 3;
			item = FindSlotEntryFiltered(0, *(char* volatile*) &building, item, 0, st->type);
			count++;
			y += 0x35;
			de++;
		} while (item != 0);
	}
	n = count;
	if (st->selected >= n) {
		st->selected = 0;
	}
	*(int*) ((char*) d2_Controls + 0x3c + st->selected * 0x2f4) = 1;
	*(int*) ((char*) d2_Controls + 0x38 + st->entries[st->selected].btn * 0x2f4) = 1;
	if (n < 0x10) {
		for (i = n; i < 0x10; i++) {
			de = &st->entries[i];
			de->item = 0;
			de->id = 0xff;
			de->kind = 0xff;
			de->btn = -1;
		}
	}
	*(int*) (0x1016198 + st->slot * 0x3cc) = saved;
	*(int*) (0x1016198 + st->slot * 0x3cc + 0x1c) = 0x35;
	d2_UpdateWindowScroll(st->slot);
}
