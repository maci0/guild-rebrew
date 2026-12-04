int __cdecl sprintf(char*, char*, ...);
int __cdecl d2_BlitShape(int a1, int a2, int a3, char* a4);

extern char str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank[53];
#if defined(REBREW_GOLD)
#define WITH_MODE_CHECK_INDEX(index) ((unsigned short)(unsigned char)(index))
#else
#define WITH_MODE_CHECK_INDEX(index) (index)
#endif
/* ADDRESS: GOLDTL 0x00479e40 */
int __cdecl shp_ShowShapeFromBankWithMode(void* a1, void* a2, int a3, char* record, int entryIndex)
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
		d2_BlitShape((int) a1, (int) a2, a3, record + *slot);
	}
#else
	entry = record + *(int*) (record + entryIndex * 4 + 0x45);
	saved = entry[0xd];
	entry[0xd] = 5;
	d2_BlitShape((int) a1, (int) a2, a3, record + *(int*) (record + entryIndex * 4 + 0x45));
#endif
	entry[0xd] = saved;
	return 1;
}
