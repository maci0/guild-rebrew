#if defined(REBREW_GOLD)
#define TRADE_UNIT_AMOUNTS_VA 0x61a88c
#elif defined(REBREW_GOLDDE)
#define TRADE_UNIT_AMOUNTS_VA 0x643b3c
#else
#define TRADE_UNIT_AMOUNTS_VA 0x6995bc
#endif

// gm_TradeUnitsToAmount: (param1) * table[param2].

/* ADDRESS: GOLD 0x00508620 */
/* ADDRESS: GOLDTL 0x0050b780 */
/* ADDRESS: GOLDDE 0x004f67f0 */
int __cdecl gm_TradeUnitsToAmount(int a, int b)
{
	return a * *(int*) ((char*) TRADE_UNIT_AMOUNTS_VA + b * 4);
}
