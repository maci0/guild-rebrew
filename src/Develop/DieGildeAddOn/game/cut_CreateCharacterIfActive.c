int ch_CreateAtPosition(void);

extern int cut_SkipMode;
/* ADDRESS: GOLD 0x004e3230 */
/* ADDRESS: GOLDDE 0x004e3230 */
int cut_CreateCharacterIfActive(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return ch_CreateAtPosition();
}
