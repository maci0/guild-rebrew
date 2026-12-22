int gm_GetSeason(int* clock);

/* ADDRESS: GOLDTL 0x0052a310 */
/* ADDRESS: GOLD 0x005254c0 */
/* ADDRESS: GOLDDE 0x00525480 */
/* ADDRESS: GOLDDETL 0x00513520 */
int gm_QuerySeason(int* clock)
{
	return gm_GetSeason(clock);
}
