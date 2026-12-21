#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_alloc_spieler_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4650 */
/* ADDRESS: GOLDTL 0x004c4fc0 */
/* ADDRESS: GOLDDETL 0x004b29d0 */
/* ADDRESS: GOLDDE 0x004c4650 */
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
	CM_ALLOC_SPIELER_CMD* packet;

	packet = (CM_ALLOC_SPIELER_CMD*) buf;
	packet->command_id = cmdt_ALLOC_SPIELER;
	packet->player_type = (unsigned char) type;
	packet->mother_id = motherId;
	packet->father_id = fatherId;
	packet->parent_id = (unsigned short) parentId;
	packet->location_id = locationId;
	packet->stat_a = (unsigned char) statA;
	packet->stat_b = (unsigned char) statB;
	packet->flags = (unsigned char) flags;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
