/* d2_CheckTutorialStep0x1a -- *a==0x1a && *(a+4) ? 1 : 0. */

/* ADDRESS: GOLDTL 0x0057ee40 */
/* ADDRESS: GOLDDETL 0x00564c10 */
/* ADDRESS: GOLDDE 0x005765e0 */
int d2_CheckTutorialStep0x1a(int* step)
{
	if (*step == 0x1a && *(step + 1) != 0) {
		return 1;
	}
	return 0;
}
