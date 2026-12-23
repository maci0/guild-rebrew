/* gm_TradeUnitsToAmount: (param1) * table[param2]. */

#include "Develop/DieGildeAddOn/game/currency_units.h"

/* ADDRESS: GOLD 0x00508620 */
/* ADDRESS: GOLDTL 0x0050b780 */
/* ADDRESS: GOLDDETL 0x004f67f0 */
/* ADDRESS: GOLDDE 0x00508620 */
int gm_TradeUnitsToAmount(int a, int b)
{
	return a * gm_CurrencyUnitValues[b - GM_FIRST_CURRENCY_TYPE];
}
