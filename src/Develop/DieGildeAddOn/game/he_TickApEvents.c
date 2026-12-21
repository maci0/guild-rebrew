extern char he_ApEvents[];

/* ADDRESS: GOLD 0x0053f1b0 */
/* ADDRESS: GOLDTL 0x00546f80 */
/* ADDRESS: GOLDDETL 0x0052d570 */
/* ADDRESS: GOLDDE 0x0053ef50 */
void he_TickApEvents(void)
{
	int a;
	signed char* p;

	for (a = (int) he_ApEvents; a < (int) he_ApEvents + 0x5000; a += 0x50) {
		p = (signed char*) a;
		*p = (*p - 1);
		if (*p <= 0) {
			*(int*) (a + 8) = 0;
			*(int*) (a + 0xc) = 0;
			*(char*) (a + 0x10) = 0;
		}
	}
}
