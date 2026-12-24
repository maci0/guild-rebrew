#include "Develop/DieGildeAddOn/game/currency_units.h"

/* gm_AmountToTradeUnits: (param1) / table[param2]. */

/* ADDRESS: GOLD 0x00508640 */
/* ADDRESS: GOLDTL 0x0050b7a0 */
/* ADDRESS: GOLDDETL 0x004f6810 */
/* ADDRESS: GOLDDE 0x00508640 */
int gm_AmountToTradeUnits(int a, int b)
{
	return a / gm_CurrencyUnitValues[b - GM_FIRST_CURRENCY_TYPE];
}
