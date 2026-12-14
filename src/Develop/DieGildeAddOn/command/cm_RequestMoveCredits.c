#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLDDE 0x004b2b60 */
/* ADDRESS: GOLD 0x004c47e0 */
/* ADDRESS: GOLDTL 0x004c5150 */
void cm_RequestMoveCredits(int dst_id, int src_id, char kind, int amount)
{
	char buf[0x9c];

	buf[0] = cmdt_MOVE_CREDITS;
	*(int*) (buf + 0x10) = dst_id;
	*(int*) (buf + 0x14) = src_id;
	buf[0x1c] = kind;
	*(int*) (buf + 0x1d) = amount;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLDDE 0x004b2bb0 */
/* ADDRESS: GOLD 0x004c4830 */
/* ADDRESS: GOLDTL 0x004c51a0 */
void cm_RequestTransferCurrencyNoKill(int destId, int srcId, char slotKind, int amount)
{
	char buf[0x9c];

	buf[0] = cmdt_TRANSFER_CURRENCY_NO_KILL;
	*(int*) (buf + 0x10) = destId;
	*(int*) (buf + 0x14) = srcId;
	buf[0x1c] = slotKind;
	*(int*) (buf + 0x1d) = amount;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
