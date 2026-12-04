char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_FindNextFilteredEntity(void);

/* Sums the four group scores of city row a0, column a1, and scales by
 * rate/base unless the rate compares equal or unordered. */
extern float flt_0_0;
extern char gm_MarketStockTable[];
/* ADDRESS: GOLD 0x004ff950 */
int __cdecl gm_CalcMarketEntityDemand(int a0, int a1)
{
	char* row;
	char* g;
	int sum;
	int i;
	char* e;

	sum = 0;
	row = gm_MarketStockTable + a0 * 0x2a90 + a1 * 0x80;
	g = row + 0x40;
	if (*g == 0) {
		return 0;
	}
	for (i = 0; i < 4; i++) {
		if (*g != 0) {
			e = gm_StartFilteredEntitySearch(1, 5, (unsigned char) *g);
			while (e != 0) {
				sum = (int) ((float) sum + *(float*) (g + 4));
				e = gm_FindNextFilteredEntity();
			}
		}
		g += 8;
	}
	sum = (int) ((float) sum * *(double*) 0x5eb7e8);
	if (*(float*) (row + 0x24) != flt_0_0) {
		sum = (int) ((*(float*) (row + 0x24) / *(float*) (row + 0x20)) * sum);
	}
	return sum;
}
