extern int cut_SkipMode;
int sb_LoadLocalizedSampleBank(void);

/* ADDRESS: GOLD 0x004e3270 */
/* ADDRESS: GOLDTL 0x004e4ae0 */
/* ADDRESS: GOLDDETL 0x004d1460 */
/* ADDRESS: GOLDDE 0x004e3270 */
int sb_LoadLocalizedSampleBankIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadLocalizedSampleBank();
}
