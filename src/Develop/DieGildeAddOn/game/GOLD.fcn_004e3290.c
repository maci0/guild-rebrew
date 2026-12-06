int sb_UnloadSampleBank(void);

extern int cut_SkipMode;
/* ADDRESS: GOLD 0x004e3290 */
int fcn_004e3290(void)
{
	if (cut_SkipMode != 0)
		return 0;
	return sb_UnloadSampleBank();
}
