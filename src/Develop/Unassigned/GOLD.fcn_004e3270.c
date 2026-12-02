int __cdecl sb_LoadLocalizedSampleBank(void);

/* ADDRESS: GOLD 0x004e3270 */
int __cdecl cut_LoadLocalizedSampleBank(void)
{
	if (*(int*) 0x6f0d8c != 0)
		return 0;
	return sb_LoadLocalizedSampleBank();
}
