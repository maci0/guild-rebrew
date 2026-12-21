#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_market_slot_delta.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"

/* ADDRESS: GOLD 0x004c5710 */
/* ADDRESS: GOLDTL 0x004c61d0 */
/* ADDRESS: GOLDDETL 0x004b3a90 */
/* ADDRESS: GOLDDE 0x004c5710 */
int cm_SendMarktSlotDelta(CM_MARKET_SLOT* source_slot, unsigned char town_index)
{
	CM_MARKET_SLOT slot_delta;
	CM_MARKET_SLOT_DELTA_PACKET packet;
	CM_MARKET_SLOT* current_slot;

	current_slot = (CM_MARKET_SLOT*) gm_FindSlotById(town_index, source_slot->slot_id);
	slot_delta = *source_slot;
	packet.command_type = 0x40;
	slot_delta.unknown_10 -= current_slot->unknown_10;
	slot_delta.unknown_14 -= current_slot->unknown_14;
	slot_delta.unknown_18 -= current_slot->unknown_18;
	slot_delta.basis_stock -= current_slot->basis_stock;
	slot_delta.price_factor -= current_slot->price_factor;
	slot_delta.unknown_2c -= current_slot->unknown_2c;
	slot_delta.market_price -= current_slot->market_price;
	packet.town_index = town_index;
	packet.slot_id = source_slot->slot_id;
	packet.unknown_10_delta = slot_delta.unknown_10;
	packet.unknown_14_delta = slot_delta.unknown_14;
	packet.unknown_18_delta = slot_delta.unknown_18;
	packet.basis_stock_delta = slot_delta.basis_stock;
	packet.price_factor_delta = slot_delta.price_factor;
	packet.unknown_2c_delta = slot_delta.unknown_2c;
	packet.market_price_delta = slot_delta.market_price;
	return cm_EnqueueClientPacket((struct pkt99*) &packet);
}
