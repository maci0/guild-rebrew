#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/client_types.h"

typedef struct {
	short breite;
	char pad_02[0x23e];
	int scroll_limit;
	char pad_244[0x18];
	int zeilenabstand;
	char pad_260[0x164];
} D2_SUBFORM_WINDOW_VIEW;
typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	char pad30[4];
	int x34;
} Item;

extern char* txt_TextEntries[];
extern int d2_CurrentWindowId;
extern short g_f8f128[];
extern char g_f8f368[];
extern int g_f8f384[];

enum {
	d2_NAME_PAIR_FIRST_CARD_Y = 82,
	d2_NAME_PAIR_CARD_X = 75,
	d2_NAME_PAIR_ROW_SPACING = 112,
	d2_NAME_PAIR_LABEL_X = 330,
	d2_NAME_PAIR_LABEL_Y_OFFSET = 30,
	d2_NAME_PAIR_LABEL_WIDTH = 200
};

enum {
	d2_PERSON_SUBFORM_FIRST_CARD_Y = 40,
	d2_PERSON_SUBFORM_CARD_X = 75,
	d2_PERSON_SUBFORM_ROW_SPACING = 112,
	d2_PERSON_SUBFORM_LABEL_X = 330,
	d2_PERSON_SUBFORM_LABEL_Y_OFFSET = 30,
	d2_PERSON_SUBFORM_LABEL_WIDTH = 200
};

/* ADDRESS: GOLD 0x005c0420 */
/* ADDRESS: GOLDDE 0x005c02d0 */
int d2_LayoutAlternatePersonCandidates(int dialog, int selectedForm, int alternateForm, unsigned int n, Item* items)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = d2_Windows[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText((int) txt_TextEntries[5789], half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = (d2_Windows[d2_CurrentWindowId].width - *(short*) (d2_FileObjTable + 0x1ebd8)) / 2;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].x10, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, &items[i], 1);
	}
	d2_EnableDialogItems(n, items);
	d2_Windows[d2_CurrentWindowId].scroll = y;
	d2_Windows[d2_CurrentWindowId].step = 0x70;
	return 1;
}

/* ADDRESS: GOLD 0x005c0530 */
/* ADDRESS: GOLDDE 0x005c03e0 */
int d2_PopulateSubformListA(int dialog, int selectedForm, int textForm, unsigned int itemCount, int* items)
{
	char personName[256];
	int savedScrollLimit;
	int halfWidth;
	int labelWidth;
	int cardY;
	int* itemPosition;
	unsigned int remaining;

	if (itemCount == 0) {
		return 0;
	}
	savedScrollLimit = d2_ClearAndScrollSubform(dialog, selectedForm, textForm);
	halfWidth = *(short*) ((char*) g_f8f128 + d2_CurrentWindowId * 0x3c4) / 2;
	io_FormatTextBuffer(personName, "%1N3", (int) *(unsigned short*) *items);
	labelWidth = halfWidth + halfWidth;
	d2_ShowCenteredText(personName, halfWidth, 8, labelWidth, 0x55);
	d2_ShowCenteredText(txt_TextEntries[TXT_SUBFORM_NAME_PAIR_SEPARATOR], halfWidth, 0x20, labelWidth, 0x55);
	io_FormatTextBuffer(personName, "%1N3", (int) *(unsigned short*) items[14]);
	d2_ShowCenteredText(personName, halfWidth, 0x38, labelWidth, 0x55);
	if (itemCount > 0) {
		cardY = d2_NAME_PAIR_FIRST_CARD_Y;
		itemPosition = items + 5;
		remaining = itemCount;
		do {
			itemPosition[-1] = d2_NAME_PAIR_CARD_X;
			*itemPosition = cardY;
			d2_DrawPersonCard(d2_NAME_PAIR_CARD_X, cardY, d2_CurrentWindowId, 0x56, itemPosition - 5, 1);
			d2_CreateRightAlignedText(
				(int) txt_TextEntries[TXT_SUBFORM_NAME_PAIR_RIGHT + itemPosition[6]],
				d2_NAME_PAIR_LABEL_X,
				cardY + d2_NAME_PAIR_LABEL_Y_OFFSET,
				d2_NAME_PAIR_LABEL_WIDTH,
				0x55
			);
			cardY += d2_NAME_PAIR_ROW_SPACING;
			itemPosition += 14;
		} while (--remaining);
	}
	d2_EnableDialogItems(itemCount, items);
	*(int*) (g_f8f368 + d2_CurrentWindowId * 0x3c4) = savedScrollLimit;
	*(int*) ((char*) g_f8f384 + d2_CurrentWindowId * 0x3c4) = d2_NAME_PAIR_ROW_SPACING;
	return 1;
}

/* ADDRESS: GOLD 0x005c06a0 */
/* ADDRESS: GOLDDE 0x005c0550 */
int d2_PopulateSubformListB(int dialog, int selectedForm, int textForm, unsigned int itemCount, int items)
{
	int savedScrollLimit;
	int y;
	int* itemPosition;
	unsigned int remaining;

	if (itemCount == 0) {
		return 0;
	}

	savedScrollLimit = d2_ClearAndScrollSubform(dialog, selectedForm, textForm);

	d2_ShowCenteredText(
		(int) txt_TextEntries[TXT_PERSON_SUBFORM_TITLE],
		(int) ((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].breite / 2,
		8,
		((int) ((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].breite / 2) * 2,
		0x55
	);

	if (itemCount > 0) {
		y = d2_PERSON_SUBFORM_FIRST_CARD_Y;
		itemPosition = (int*) (items + 0x14);
		remaining = itemCount;

		do {
			itemPosition[-1] = d2_PERSON_SUBFORM_CARD_X;
			*itemPosition = y;
			d2_DrawPersonCard(d2_PERSON_SUBFORM_CARD_X, y, d2_CurrentWindowId, 0x56, itemPosition - 5, 1);
			d2_CreateRightAlignedText(
				(int) txt_TextEntries[TXT_PERSON_SUBFORM_RIGHT + itemPosition[6]],
				d2_PERSON_SUBFORM_LABEL_X,
				y + d2_PERSON_SUBFORM_LABEL_Y_OFFSET,
				d2_PERSON_SUBFORM_LABEL_WIDTH,
				0x55
			);
			y += d2_PERSON_SUBFORM_ROW_SPACING;
			itemPosition += 0xe;
		} while (--remaining);
	}

	d2_EnableDialogItems(itemCount, items);

	((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].scroll_limit = savedScrollLimit;
	((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].zeilenabstand = d2_PERSON_SUBFORM_ROW_SPACING;

	return 1;
}

/* ADDRESS: GOLDDE 0x005c0650 */
/* ADDRESS: GOLD 0x005c07a0 */
int d2_LayoutScrolledItemDialog(int dialogId, int formId, int altFormId, unsigned int n, Item* items)
{
	int y;
	char buf[0x200];
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialogId, formId, altFormId);
	half = d2_Windows[d2_CurrentWindowId].width / 2;
	io_FormatTextBuffer(buf, 0x16a7, items[0].x34 + 0x253);
	d2_ShowCenteredText((int) buf, half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = 0x4b;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, &items[i], 1);
		d2_CreateRightAlignedText((int) txt_TextEntries[5800 + items[i].x2c], 0x14a, i * 0x70 + 0x28 + 0x1e, 200, 0x55);
	}
	d2_EnableDialogItems(n, items);
	d2_Windows[d2_CurrentWindowId].scroll = y;
	d2_Windows[d2_CurrentWindowId].step = 0x70;
	return 1;
}
