int sprintf(char*, char*, ...);
int d2_BlitShape(int x, int y, int surface, char* sprite);

extern char str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank[53];
#if defined(REBREW_GOLD)
#define WITH_MODE_CHECK_INDEX(index) ((unsigned short) (unsigned char) (index))
#else
#define WITH_MODE_CHECK_INDEX(index) (index)
#endif
/* ADDRESS: GOLDTL 0x00479e40 */
/* ADDRESS: GOLDDE 0x0047ca40 */
int shp_ShowShapeFromBankWithMode(void* x, void* y, int surface, char* record, int entryIndex)
{
	char buf[0x80];
	char* entry;
	unsigned char saved;

	if (record == 0) {
		return 0;
	}
	if (WITH_MODE_CHECK_INDEX(entryIndex) > *(unsigned short*) (record + 0x2a)) {
		sprintf(buf, str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank, record + 0xa);
		return 0;
	}
#if defined(REBREW_GOLD)
	{
		int* slot = (int*) (record + (entryIndex & 0xff) * 4 + 0x45);
		entry = record + *slot;
		saved = entry[0xd];
		entry[0xd] = 5;
		d2_BlitShape((int) x, (int) y, surface, record + *slot);
	}
#else
	entry = record + *(int*) (record + entryIndex * 4 + 0x45);
	saved = entry[0xd];
	entry[0xd] = 5;
	d2_BlitShape((int) x, (int) y, surface, record + *(int*) (record + entryIndex * 4 + 0x45));
#endif
	entry[0xd] = saved;
	return 1;
}
