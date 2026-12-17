extern char hst_HistoryTextActive;
/* ADDRESS: GOLDTL 0x004b20d0 */
/* ADDRESS: GOLDDETL 0x004a03f0 */
void hst_SetHistoryScrollModeFlag(unsigned char v)
{
	*(unsigned char*) &hst_HistoryTextActive = v;
}
