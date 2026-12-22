/* hp_GetProdSellPriceFactor -- p=hp_FindProdSetting([a+1]); return p ? *(float*)(p+0x38) : *(float*)0x5eb780. */

char* hp_FindProdSetting(int);

extern float flt_1_0;

/* ADDRESS: GOLD 0x005a8a30 */
/* ADDRESS: GOLDDE 0x005a88e0 */
float hp_GetProdSellPriceFactor(char* entity)
{
	int setting;
	setting = hp_FindProdSetting(*(int*) (entity + 1));
	if (setting != 0) {
		return *(float*) (setting + 0x38);
	}
	return flt_1_0;
}
