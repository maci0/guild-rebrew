

int sb_LoadSampleBank(void);

extern int cut_SkipMode;
int sb_LoadSampleBankIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadSampleBank();
}
