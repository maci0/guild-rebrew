#include "Develop/DieGildeAddOn/command/cm_market_slot_delta.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"

/* ADDRESS: GOLD 0x004cb730 */
/* ADDRESS: GOLDTL 0x004cc2b0 */
/* ADDRESS: GOLDDETL 0x004b9a90 */
/* ADDRESS: GOLDDE 0x004cb730 */
int cm_ExMarktSlotDelta(char* x, char* out)
{
	CM_MARKET_SLOT* s;
	CM_MARKET_SLOT_DELTA_PACKET* packet;

	packet = (CM_MARKET_SLOT_DELTA_PACKET*) x;
	s = (CM_MARKET_SLOT*) gm_FindSlotById(packet->town_index, packet->slot_id);
	if (s == 0) {
		return 1;
	}
	s->unknown_10 += packet->unknown_10_delta;
	s->unknown_14 += packet->unknown_14_delta;
	s->unknown_18 += packet->unknown_18_delta;
	s->basis_stock += packet->basis_stock_delta;
	s->price_factor += packet->price_factor_delta;
	s->unknown_2c += packet->unknown_2c_delta;
	s->market_price += packet->market_price_delta;
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
