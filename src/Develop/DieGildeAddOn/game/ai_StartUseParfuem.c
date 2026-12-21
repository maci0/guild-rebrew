/* ADDRESS: GOLD 0x0049c160 */
/* ADDRESS: GOLDTL 0x0049bba0 */
/* ADDRESS: GOLDDETL 0x0048a5e0 */
/* ADDRESS: GOLDDE 0x0049c170 */
int ai_StartUseParfuem(int a1, int a2, int a3, unsigned char* a4)
{
	if (*a4 == 1 && a3 == 3) {
		return 35;
	}
	return 0;
}
