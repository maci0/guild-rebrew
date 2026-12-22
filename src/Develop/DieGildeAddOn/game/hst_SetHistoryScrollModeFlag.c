extern char hst_HistoryTextActive;
/* ADDRESS: GOLDTL 0x004b20d0 */
/* ADDRESS: GOLDDETL 0x004a03f0 */
/* ADDRESS: GOLD 0x004b1f90 */
/* ADDRESS: GOLDDE 0x004b1f90 */
void hst_SetHistoryScrollModeFlag(unsigned char v)
{
	*(unsigned char*) &hst_HistoryTextActive = v;
}
