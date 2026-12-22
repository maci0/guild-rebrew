#if defined(REBREW_GOLD)
typedef struct List {
	char pad0[0x18];
	int* ids;
	short count;
} List;
typedef struct Item {
	int pad0;
	int x;
	int y;
	char padc[0xc];
	int f18;
	int f1c;
	char pad20[8];
	unsigned char flags;
	char pad29[3];
	char text[0x100];
	int f12c;
	char pad130[4];
	int slot;
	int font;
} Item;
typedef struct Slot {
	char pad0[0xc];
	Item* item;
	char pad10[0x1c];
	int active;
	List* parent;
	char pad34[0x2b8];
} Slot;
typedef struct Pair {
	int count;
	Item* item;
} Pair;

extern Slot* d2_Controls;
extern Item* tp_d2_SelectedControl;
extern int d2_ComboCycleIndex;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;
extern int d2_TextCaretElementId;
extern int d2_TextCursorOffsetY;
extern int d2_HeadlineGoldBigResourceId;

Pair CountDisplayCounters(void);
int d2_MeasureTextWidth(char* text, int font);
int d2_CreateElement(int x, int y, int type);
void d2_PositionControl(int x, int y, int id);
void d2_DestroyElement(int index);
/* ADDRESS: GOLD 0x00478310 */
/* ADDRESS: GOLDDE 0x00478320 */
void d2_SelectControl(int slot)
{
	Item* it;
	Item* cur;
	List* list;
	Pair pair;
	int i;

	it = d2_Controls[slot].item;
	if (tp_d2_SelectedControl == it) {
		return;
	}
	if (tp_d2_SelectedControl != 0) {
		d2_Controls[tp_d2_SelectedControl->slot].active = 0;
	}
	tp_d2_SelectedControl = it;
	d2_Controls[it->slot].active = 1;
	cur = tp_d2_SelectedControl;
	list = d2_Controls[cur->slot].parent;
	i = 0;
	if (list != 0) {
		while (1) {
			if (i >= list->count) {
				break;
			}
			if (list->ids[i] == it->slot) {
				d2_ComboCycleIndex = i;
			}
			i++;
		}
	}
	if ((cur->flags & 0x40) && cur->f18 == 0 && cur->f1c == 0) {
		pair = CountDisplayCounters();
		cur = pair.item;
		if (pair.count == 0 && cur->f12c == 0) {
			cur->f12c = -1;
			cur = tp_d2_SelectedControl;
		}
	}
	if ((cur->flags & 2) && cur->f18 != 0) {
		cur->f12c = 1;
		cur = tp_d2_SelectedControl;
	}
	if (cur->flags & 1) {
		d2_EditCursorPosX = d2_MeasureTextWidth(cur->text, cur->font) + tp_d2_SelectedControl->x;
		d2_EditCursorPosY = tp_d2_SelectedControl->y;
		if (d2_TextCaretElementId == -1) {
			d2_TextCaretElementId = d2_CreateElement(
				d2_EditCursorPosX,
				d2_EditCursorPosY - d2_TextCursorOffsetY,
				d2_HeadlineGoldBigResourceId
			);
			return;
		}
		d2_PositionControl(d2_EditCursorPosX, d2_EditCursorPosY - d2_TextCursorOffsetY, d2_TextCaretElementId);
		return;
	}
	if (d2_TextCaretElementId != -1) {
		d2_DestroyElement(d2_TextCaretElementId);
		d2_TextCaretElementId = -1;
	}
}
#else
typedef struct List0474cf0 {
#if defined(REBREW_GOLD)
	char pad0[0x18];
	int* ids;
	short count;
#else
	char pad0[0x28];
	int* ids;
	int count;
#endif
} List0474cf0;
typedef struct Item0474cf0 {
	int pad0;
	int x;
	int y;
	char padc[0xc];
	int x18;
	int x1c;
	char pad20[8];
	unsigned char flags;
	char pad29[3];
	char text[0x100];
	int x12c;
	char pad130[4];
	int slot;
	int font;
} Item0474cf0;
typedef struct Pair0474cf0 {
	int count;
	Item0474cf0* item;
} Pair0474cf0;

Pair0474cf0 CountDisplayCounters(void);

extern int tp_d2_SelectedControl;
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"

typedef D2_CONTROL_GOLD Slot0474cf0;
int d2_MeasureTextWidth(const char*, int);
void d2_DestroyElement(int);
int d2_CreateElement(short, short, int);
void d2_PositionControl(short, short, int);

#define SELECT_SLOTS ((Slot0474cf0*) d2_Controls)
#define SELECT_CURRENT (*(Item0474cf0**) &tp_d2_SelectedControl)
#define SELECT_ITEM(s) ((Item0474cf0*) (s).data)
#define SELECT_ACTIVE(s) ((s).value_02c)
#define SELECT_LIST(s) ((List0474cf0*) (s).parent)
extern int d2_ComboCycleIndex;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;
extern int d2_TextCaretElementId;
extern int d2_HeadlineGoldBigResourceId;
extern int d2_TextCursorOffsetY;
#define SELECT_CHILD_INDEX d2_ComboCycleIndex
#define SELECT_TEXT_X d2_EditCursorPosX
#define SELECT_TEXT_Y d2_EditCursorPosY
#define SELECT_CURSOR_SLOT d2_TextCaretElementId
#define SELECT_CURSOR_OFFSET d2_TextCursorOffsetY
#define SELECT_CURSOR_IMAGE d2_HeadlineGoldBigResourceId
#define SELECT_MEASURE d2_MeasureTextWidth
#define SELECT_DESTROY d2_DestroyElement
#define SELECT_CREATE d2_CreateElement
#define SELECT_MOVE d2_PositionControl
#else
int d2_MeasureTextWidth(char*, int);
void d2_DestroyElement(int);
int d2_CreateElement(int, int, int);
void d2_PositionControl(int, int, int);
typedef struct Slot0474cf0 {
	char pad0[0xc];
	Item0474cf0* item;
	char pad10[0x2c];
	int active;
	List0474cf0* list;
	char pad44[0x2b0];
} Slot0474cf0;

extern char* d2_Controls;
extern int d2_ComboCycleIndex;
extern int d2_EditCursorPosX;
extern int d2_EditCursorPosY;
extern int d2_TextCaretElementId;
extern int d2_ExtraSymbolsResourceId;

#define SELECT_SLOTS (*(Slot0474cf0**) &d2_Controls)
#define SELECT_CURRENT (*(Item0474cf0**) &tp_d2_SelectedControl)
#define SELECT_ITEM(s) ((s).item)
#define SELECT_ACTIVE(s) ((s).active)
#define SELECT_LIST(s) ((s).list)
#define SELECT_CHILD_INDEX d2_ComboCycleIndex
#define SELECT_TEXT_X d2_EditCursorPosX
#define SELECT_TEXT_Y d2_EditCursorPosY
#define SELECT_CURSOR_SLOT d2_TextCaretElementId
#define SELECT_CURSOR_OFFSET 7
#define SELECT_CURSOR_IMAGE (d2_ExtraSymbolsResourceId + 8)
#define SELECT_MEASURE d2_MeasureTextWidth
#define SELECT_DESTROY d2_DestroyElement
#define SELECT_CREATE d2_CreateElement
#define SELECT_MOVE d2_PositionControl
#endif

/* Selects one GUI pool record */
/* ADDRESS: GOLDTL 0x00474cf0 */
/* ADDRESS: GOLDDETL 0x004679f0 */
void d2_SelectControl(int slot)
{
	Item0474cf0* it;
	Item0474cf0* p;
	List0474cf0* list;
	int i;
	Pair0474cf0 pair;

	it = SELECT_ITEM(SELECT_SLOTS[slot]);
	if (SELECT_CURRENT == it) {
		return;
	}
	if (SELECT_CURRENT != 0) {
		SELECT_ACTIVE(SELECT_SLOTS[SELECT_CURRENT->slot]) = 0;
	}
	SELECT_CURRENT = it;
	SELECT_ACTIVE(SELECT_SLOTS[it->slot]) = 1;
	p = SELECT_CURRENT;
	list = SELECT_LIST(SELECT_SLOTS[p->slot]);
	i = 0;
	while (list != 0 && i < list->count) {
		if (list->ids[i] == it->slot) {
			SELECT_CHILD_INDEX = i;
		}
		i++;
	}
	if ((p->flags & 0x40) != 0 && p->x18 == 0 && p->x1c == 0) {
		pair = CountDisplayCounters();
		p = pair.item;
		if (pair.count == 0 && p->x12c == 0) {
			p->x12c = -1;
			p = SELECT_CURRENT;
		}
	}
	if ((p->flags & 2) != 0 && p->x18 != 0) {
		p->x12c = 1;
		p = SELECT_CURRENT;
	}
	if ((p->flags & 1) != 0) {
		SELECT_TEXT_X = SELECT_MEASURE(p->text, p->font) + SELECT_CURRENT->x;
		SELECT_TEXT_Y = SELECT_CURRENT->y;
		if (SELECT_CURSOR_SLOT == -1) {
			SELECT_CURSOR_SLOT = SELECT_CREATE(
				(short) SELECT_TEXT_X,
				(short) (SELECT_TEXT_Y - SELECT_CURSOR_OFFSET),
				SELECT_CURSOR_IMAGE
			);
			return;
		}
		SELECT_MOVE(SELECT_TEXT_X, SELECT_TEXT_Y - SELECT_CURSOR_OFFSET, SELECT_CURSOR_SLOT);
		return;
	}
	if (SELECT_CURSOR_SLOT != -1) {
		SELECT_DESTROY(SELECT_CURSOR_SLOT);
		SELECT_CURSOR_SLOT = -1;
	}
}
#endif
