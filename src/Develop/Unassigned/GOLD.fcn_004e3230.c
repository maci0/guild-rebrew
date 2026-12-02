int __cdecl ch_CreateAtPosition(void);

/* ADDRESS: GOLD 0x004e3230 */
int __cdecl cut_CreateCharacterIfActive(void)
{
	if (*(int*) 0x6f0d8c != 0)
		return 0;
	return ch_CreateAtPosition();
}
