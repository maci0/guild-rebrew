/* gm_GetSeasonFromDate -- (short)a[1] % 4. */

/* ADDRESS: GOLDTL 0x00500e00 */
/* ADDRESS: GOLDDETL 0x004ec510 */
/* ADDRESS: GOLDDE 0x004fe330 */
int gm_GetSeasonFromDate(char* date)
{
	return *(short*) (date + 2) % 4;
}
