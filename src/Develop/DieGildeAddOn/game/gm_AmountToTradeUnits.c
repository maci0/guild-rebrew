extern char gm_CharacterStatRecords[];
#ifdef REBREW_GOLD
#define VA_6995BC 0x61a88c
#else
#define VA_6995BC 0x6995bc
#endif

#if defined(REBREW_GOLD)
#define TRADE_UNITS_TABLE ((int) gm_CharacterStatRecords + 0x224)
#elif defined(REBREW_GOLDDETL)
#define TRADE_UNITS_TABLE ((int) gm_CharacterStatRecords + 0x224)
#else
#define TRADE_UNITS_TABLE VA_6995BC
#endif

/* gm_AmountToTradeUnits: (param1) / table[param2]. */

/* ADDRESS: GOLD 0x00508640 */
/* ADDRESS: GOLDTL 0x0050b7a0 */
/* ADDRESS: GOLDDETL 0x004f6810 */
/* ADDRESS: GOLDDE 0x00508640 */
int gm_AmountToTradeUnits(int a, int b)
{
	return a / *(int*) ((char*) TRADE_UNITS_TABLE + b * 4);
}
