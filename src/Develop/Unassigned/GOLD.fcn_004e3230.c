int __cdecl ch_CreateAtPosition(void);

extern int cut_SkipMode;
/* ADDRESS: GOLD 0x004e3230 */
int __cdecl cut_CreateCharacterIfActive(void)
{
	if (cut_SkipMode != 0)
		return 0;
	return ch_CreateAtPosition();
}
