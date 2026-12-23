#include "Develop/DieGildeAddOn/game/currency_units.h"

#if defined(REBREW_GOLDDETL)
#define GM_UNIT_DESC_BASE 0x810154
#elif defined(REBREW_GOLD)
#define GM_UNIT_DESC_BASE 0x7e3f94
#else
#define GM_UNIT_DESC_BASE 0x8680b4
#endif

/* ADDRESS: GOLDTL 0x0050b750 */
/* ADDRESS: GOLDDETL 0x004f67c0 */
/* ADDRESS: GOLD 0x005085f0 */
/* ADDRESS: GOLDDE 0x005085f0 */
int gm_ConvertUnitsToAmount(int value, int index)
{
	unsigned short e;

	index &= 0xff;
	e = *(unsigned short*) (GM_UNIT_DESC_BASE + index * 756);
	return gm_CurrencyUnitValues[e - GM_FIRST_CURRENCY_TYPE] * value;
}
