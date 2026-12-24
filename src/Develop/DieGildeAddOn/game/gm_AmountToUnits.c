#include "Develop/DieGildeAddOn/game/currency_units.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004f6780 */
/* ADDRESS: GOLDDE 0x005085b0 */
int gm_AmountToUnits(int a, unsigned char k)
{
	return (
		(float) a /
			gm_CurrencyUnitValues[*(unsigned short*) (gm_TownRegionTable + k * 0x2f4) - GM_FIRST_CURRENCY_TYPE] +
		0.5
	);
}
