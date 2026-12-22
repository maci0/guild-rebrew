int sb_LoadLocalizedSampleBank(void);

extern int cut_SkipMode;
/* ADDRESS: GOLD 0x004e3270 */
/* ADDRESS: GOLDDE 0x004e3270 */
int sb_LoadLocalizedSampleBankIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadLocalizedSampleBank();
}
