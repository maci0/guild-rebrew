#if defined(REBREW_GOLD)
#define TRADE_UNITS_TABLE 0x61a88c
#elif defined(REBREW_GOLDDE)
#define TRADE_UNITS_TABLE 0x643b3c
#else
#define TRADE_UNITS_TABLE 0x6995bc
#endif

// fcn_00508640 — (param1) / table[param2].

/* ADDRESS: GOLDTL 0x0050b7a0 */
/* ADDRESS: GOLDDE 0x004f6810 */
int __cdecl gm_AmountToTradeUnits(int a, int b)
{
	return a / *(int*) ((char*) TRADE_UNITS_TABLE + b * 4);
}
