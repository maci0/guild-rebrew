#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4650 */
/* ADDRESS: GOLDTL 0x004c4fc0 */
/* ADDRESS: GOLDDE 0x004b29d0 */
int cm_RequestAllocSpieler(
	char type,
	int motherId,
	int fatherId,
	short parentId,
	int locationId,
	char statA,
	char statB,
	char flags
)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_SPIELER;
	buf[0x14] = type;
	*(int*) (buf + 0x15) = motherId;
	*(int*) (buf + 0x19) = fatherId;
	*(short*) (buf + 0x1d) = parentId;
	*(int*) (buf + 0x1f) = locationId;
	buf[0x23] = statA;
	buf[0x24] = statB;
	buf[0x25] = flags;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
