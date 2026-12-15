typedef struct {
	short breite;
	char pad_02[0x23e];
	int scroll_limit;
	char pad_244[0x18];
	int zeilenabstand;
	char pad_260[0x164];
} D2_SUBFORM_WINDOW_VIEW;

extern short g_f8f128[];
extern int d2_CurrentWindowId;
extern int d2_PersonSubformTitleText;
extern int d2_PersonSubformRightText[];

int d2_ClearAndScrollSubform(int, int, int);
int d2_ShowCenteredTxt(int, int, int, int, int);
int d2_DrawPersonCard(int, int, int, int, int*, int);
int d2_ShowRightAlignedTxt(int, int, int, int, int);
void d2_EnableDialogItems(unsigned int, int);
/* ADDRESS: GOLD 0x005c06a0 */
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

	d2_ShowCenteredTxt(
		d2_PersonSubformTitleText,
		(int) ((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].breite / 2,
		8,
		((int) ((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].breite / 2) * 2,
		0x55
	);

	if (itemCount > 0) {
		y = 0x28;
		itemPosition = (int*) (items + 0x14);
		remaining = itemCount;

		do {
			itemPosition[-1] = 0x4b;
			*itemPosition = y;
			d2_DrawPersonCard(0x4b, y, d2_CurrentWindowId, 0x56, itemPosition - 5, 1);
			d2_ShowRightAlignedTxt(d2_PersonSubformRightText[itemPosition[6]], 0x14a, y + 0x1e, 0xc8, 0x55);
			y += 0x70;
			itemPosition += 0xe;
		} while (--remaining);
	}

	d2_EnableDialogItems(itemCount, items);

	((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].scroll_limit = savedScrollLimit;
	((D2_SUBFORM_WINDOW_VIEW*) g_f8f128)[d2_CurrentWindowId].zeilenabstand = 0x70;

	return 1;
}
