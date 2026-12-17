int gm_GetSeason(int* clock);

/* ADDRESS: GOLDTL 0x0052a310 */
/* ADDRESS: GOLDDETL 0x00513520 */
int gm_QuerySeason(int* clock)
{
	return gm_GetSeason(clock);
}
