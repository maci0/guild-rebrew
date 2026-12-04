
// gm_TradeUnitsToAmount: (param1) * table[param2].

extern char gm_CharacterStatRecords[];
/* ADDRESS: GOLD 0x00508620 */
/* ADDRESS: GOLDTL 0x0050b780 */
/* ADDRESS: GOLDDE 0x004f67f0 */
int __cdecl gm_TradeUnitsToAmount(int a, int b)
{
	return a * *(int*) ((gm_CharacterStatRecords + 0x224) + b * 4);
}
