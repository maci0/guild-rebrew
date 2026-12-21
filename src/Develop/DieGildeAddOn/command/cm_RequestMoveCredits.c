#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_move_credits_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c47e0 */
/* ADDRESS: GOLDTL 0x004c5150 */
/* ADDRESS: GOLDDETL 0x004b2b60 */
/* ADDRESS: GOLDDE 0x004c47e0 */
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount)
{
	char buf[0x9c];
	CM_MOVE_CREDITS_CMD* packet = (CM_MOVE_CREDITS_CMD*) buf;

	packet->command_id = cmdt_MOVE_CREDITS;
	packet->destination_entity_id = destination_entity_id;
	packet->source_entity_id.s32 = source_entity_id;
	packet->slot_kind.c = slot_kind;
	packet->amount = amount;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c4830 */
/* ADDRESS: GOLDTL 0x004c51a0 */
/* ADDRESS: GOLDDETL 0x004b2bb0 */
/* ADDRESS: GOLDDE 0x004c4830 */
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount)
{
	char buf[0x9c];
	CM_MOVE_CREDITS_CMD* packet = (CM_MOVE_CREDITS_CMD*) buf;

	packet->command_id = cmdt_TRANSFER_CURRENCY_NO_KILL;
	packet->destination_entity_id = destination_entity_id;
	packet->source_entity_id.s32 = source_entity_id;
	packet->slot_kind.c = slot_kind;
	packet->amount = amount;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
