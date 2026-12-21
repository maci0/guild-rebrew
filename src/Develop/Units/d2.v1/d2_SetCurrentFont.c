int d2_GetResourceData(int index);

extern char* d2_FileObjTable;
extern char* d2_CurrentFontBank;
extern int g_5fe718;
extern int g_5fe73c;
extern int d2_DefaultFontSpaceWidth;
extern int d2_DefaultFontSpacing;
extern int g_f8f084;
/* ADDRESS: GOLD 0x00476020 */
/* ADDRESS: GOLDDE 0x00476030 */
int d2_SetCurrentFont(int index)
{
	int rec;
	int slot;

	if (*(int*) (d2_FileObjTable + index * 0x54 + 0x3c) != 7) {
		return 0;
	}

	rec = d2_GetResourceData(index);
	slot = g_5fe73c;
	d2_CurrentFontBank = (char*) rec;
	g_5fe718 = index;
	g_f8f084 = (unsigned short) *(unsigned short*) ((char*) rec + 0x2e);

	if (index != slot) {
		slot += 2;
		d2_DefaultFontSpaceWidth = 4;
	}
	if (index == slot) {
		d2_DefaultFontSpaceWidth = 8;
	}
	d2_DefaultFontSpacing = 2;

	return rec;
}
