extern char gm_TownTable[];
extern int g_current_year;
/* gm_UpdateAllCityMarkets — walk 0x7e3f40..0x7e4b10 (stride 0x2f4); stop on a zero byte. */

int __cdecl gm_UpdateCityMarketAndPrices(int, int);

void __cdecl gm_UpdateAllCityMarkets(void)
{
	int i;
	int p;

	i = 0;
	p = (int) gm_TownTable;
	do {
		if (*(char *)p == 0)
			break;
		gm_UpdateCityMarketAndPrices(i, (int) &g_current_year);
		p += 0x2f4;
		i++;
	} while (p < ((int) gm_TownTable + 0xbd0));
}
