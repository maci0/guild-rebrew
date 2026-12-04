


extern int cut_SkipMode;
int ch_DestroyCharacter(void);

/* ADDRESS: GOLDDE 0x004d1440 */
int cut_DestroyActiveCharacter(void)
{
	if (cut_SkipMode != 0) {
		return 1;
	}
	return ch_DestroyCharacter();
}
