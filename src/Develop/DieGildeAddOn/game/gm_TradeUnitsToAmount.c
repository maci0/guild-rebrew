#ifdef REBREW_GOLD
#define VA_6995BC 0x61a88c
#else
#define VA_6995BC 0x6995bc
#endif


// fcn_00508620 — (param1) * table[param2].

/* ADDRESS: GOLD 0x00508620 */
/* ADDRESS: GOLDTL 0x0050b780 */
/* ADDRESS: GOLDDE 0x004f67f0 */
int __cdecl gm_TradeUnitsToAmount(int a, int b)
{
	return a * *(int*) ((char*) VA_6995BC + b * 4);
}
