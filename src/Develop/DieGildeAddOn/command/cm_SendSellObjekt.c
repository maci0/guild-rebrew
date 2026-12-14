#include "Develop/DieGildeAddOn/command/client_packet_queue.h"


#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c4880 */
/* ADDRESS: GOLDTL 0x004c51f0 */
/* ADDRESS: GOLDDE 0x004b2c00 */
int cm_SendSellObjekt(int targetId, int buildingId, short itemId, int amount, char marketId, int flags)
{
	char buf[0x9c];

	buf[0] = cmdt_SELL_OBJEKT;
	*(int*) (buf + 0x10) = targetId;
	*(int*) (buf + 0x14) = buildingId;
	*(short*) (buf + 0x18) = itemId;
	buf[0x1e] = marketId;
	*(int*) (buf + 0x1f) = amount;
	*(int*) (buf + 0x23) = flags;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
