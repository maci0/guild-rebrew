int CountDisplayCounters(void);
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
	int max;
	int min;
	char pad20[8];
	unsigned char flags;
	char pad29[3];
	char text[0x100];
	int value;
	char pad130[4];
	int slot;
	int font;
} Item0474cf0;

extern int tp_d2_SelectedControl;
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"

typedef D2_CONTROL_GOLD Slot0474cf0;
int d2_CalcTextWidth(const char*, int);
void d2_DestroyGuiElement(int);
int d2_CreateElementAt(short, short, int);
void d2_MoveElement(short, short, int);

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
#define SELECT_CHILD_INDEX d2_ComboCycleIndex
#define SELECT_TEXT_X d2_EditCursorPosX
#define SELECT_TEXT_Y d2_EditCursorPosY
#define SELECT_CURSOR_SLOT d2_TextCaretElementId
#define SELECT_CURSOR_OFFSET (*(int*) 0x5febac)
#define EXTRA_SYMBOL_CARET_INDEX 8
#define SELECT_CURSOR_IMAGE d2_HeadlineGoldBigResourceId
#define SELECT_MEASURE d2_CalcTextWidth
#define SELECT_DESTROY d2_DestroyGuiElement
#define SELECT_CREATE d2_CreateElementAt
#define SELECT_MOVE d2_MoveElement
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

extern int tp_d2_SelectedControl;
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
#define EXTRA_SYMBOL_CARET_INDEX 8
#define SELECT_CURSOR_IMAGE (d2_ExtraSymbolsResourceId + EXTRA_SYMBOL_CARET_INDEX)
#define SELECT_MEASURE d2_MeasureTextWidth
#define SELECT_DESTROY d2_DestroyElement
#define SELECT_CREATE d2_CreateElement
#define SELECT_MOVE d2_PositionControl
#endif

/* Selects one GUI pool record */
/* ADDRESS: GOLDTL 0x00474cf0 */
/* ADDRESS: GOLDDE 0x004679f0 */
void d2_SelectControl(int slot)
{
	Item0474cf0* it;
	Slot0474cf0* slots;
	List0474cf0* list;
	int i;
	int y;

	slots = SELECT_SLOTS;
	it = SELECT_ITEM(slots[slot]);
	if (SELECT_CURRENT == it) {
		return;
	}
	if (SELECT_CURRENT != 0) {
		SELECT_ACTIVE(slots[SELECT_CURRENT->slot]) = 0;
		slots = SELECT_SLOTS;
	}
	SELECT_CURRENT = it;
	SELECT_ACTIVE(slots[it->slot]) = 1;
	list = SELECT_LIST(SELECT_SLOTS[SELECT_CURRENT->slot]);
	i = 0;
	while (list != 0 && i < list->count) {
		if (list->ids[i] == it->slot) {
			SELECT_CHILD_INDEX = i;
		}
		i++;
	}
	if ((SELECT_CURRENT->flags & 0x40) && SELECT_CURRENT->max == 0 && SELECT_CURRENT->min == 0 &&
		CountDisplayCounters() == 0 && SELECT_CURRENT->value == 0) {
		SELECT_CURRENT->value = -1;
	}
	if ((SELECT_CURRENT->flags & 2) && SELECT_CURRENT->max != 0) {
		SELECT_CURRENT->value = 1;
	}
	if ((SELECT_CURRENT->flags & 1) != 0) {
#ifdef REBREW_GOLD
		SELECT_TEXT_X = SELECT_MEASURE(SELECT_CURRENT->text, SELECT_CURRENT->font) + SELECT_CURRENT->x;
#else
		SELECT_TEXT_X = SELECT_MEASURE(it->text, it->font) + SELECT_CURRENT->x;
#endif
		SELECT_TEXT_Y = SELECT_CURRENT->y;
		y = SELECT_TEXT_Y - SELECT_CURSOR_OFFSET;
		if (SELECT_CURSOR_SLOT == -1) {
			SELECT_CURSOR_SLOT = SELECT_CREATE((short) SELECT_TEXT_X, (short) y, SELECT_CURSOR_IMAGE);
			return;
		}
		SELECT_MOVE(SELECT_TEXT_X, y, SELECT_CURSOR_SLOT);
		return;
	}
	if (SELECT_CURSOR_SLOT != -1) {
		SELECT_DESTROY(SELECT_CURSOR_SLOT);
		SELECT_CURSOR_SLOT = -1;
	}
}
