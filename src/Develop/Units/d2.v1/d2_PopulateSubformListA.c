enum {
	d2_NAME_PAIR_FIRST_CARD_Y = 82,
	d2_NAME_PAIR_CARD_X = 75,
	d2_NAME_PAIR_ROW_SPACING = 112,
	d2_NAME_PAIR_LABEL_X = 330,
	d2_NAME_PAIR_LABEL_Y_OFFSET = 30,
	d2_NAME_PAIR_LABEL_WIDTH = 200
};

extern int d2_CurrentWindowId;
extern char* d2_SubformNamePairSeparatorText;
extern int d2_SubformNamePairRightText[];
extern short g_f8f128[];
extern char g_f8f368[];
extern int g_f8f384[];

int d2_ClearAndScrollSubform(int, int, int);
void d2_EnableDialogItems(unsigned int, int*);
void io_FormatTextBuffer(char*, const char*, ...);
void d2_ShowCenteredText(char*, int, int, int, int);
int d2_DrawPersonCard(int, int, int, int, int*, int);
void d2_CreateRightAlignedText(int, int, int, int, int);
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
	d2_ShowCenteredText(d2_SubformNamePairSeparatorText, halfWidth, 0x20, labelWidth, 0x55);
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
				d2_SubformNamePairRightText[itemPosition[6]],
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
