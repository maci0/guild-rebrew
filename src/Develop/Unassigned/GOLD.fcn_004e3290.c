int __cdecl sb_UnloadSampleBank(void);

/* ADDRESS: GOLD 0x004e3290 */
int __cdecl fcn_004e3290(void)
{
	if (*(int*) 0x6f0d8c != 0)
		return 0;
	return sb_UnloadSampleBank();
}
