/* For each 0xa4-strided deal record: decrement its countdown byte and clear the dword 4 bytes
 * before it when the countdown reaches zero. */

#include "Develop/DieGildeAddOn/game/event_deal.h"
extern int he_ActiveActionCount;
#define DEALS_FIRST ((int) he_EventDeals + 0x4)
#define DEALS_END ((int) &he_ActiveActionCount)

/* ADDRESS: GOLD 0x0053f100 */
/* ADDRESS: GOLDTL 0x00546ed0 */
/* ADDRESS: GOLDDETL 0x0052d4c0 */
/* ADDRESS: GOLDDE 0x0053eea0 */
void he_TickEventDeals(void)
{
	int p;
	for (p = DEALS_FIRST; p < DEALS_END; p += 0xa4) {
		if (--*(char*) p == 0) {
			*(int*) (p - 4) = 0;
		}
	}
}
