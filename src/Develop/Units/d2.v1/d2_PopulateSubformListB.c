typedef struct {
	short breite;
	char pad_02[0x23e];
	int scroll_limit;
	char pad_244[0x18];
	int zeilenabstand;
	char pad_260[0x164];
} D2_SUBFORM_WINDOW_VIEW;

enum {
	d2_PERSON_SUBFORM_FIRST_CARD_Y = 40,
	d2_PERSON_SUBFORM_CARD_X = 75,
	d2_PERSON_SUBFORM_ROW_SPACING = 112,
	d2_PERSON_SUBFORM_LABEL_X = 330,
	d2_PERSON_SUBFORM_LABEL_Y_OFFSET = 30,
	d2_PERSON_SUBFORM_LABEL_WIDTH = 200
};

extern short g_f8f128[];
extern int d2_CurrentWindowId;
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_ClearAndScrollSubform(int, int, int);
int d2_ShowCenteredText(int, int, int, int, int);
int d2_DrawPersonCard(int, int, int, int, int*, int);
int d2_CreateRightAlignedText(int, int, int, int, int);
void d2_EnableDialogItems(unsigned int, int);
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
