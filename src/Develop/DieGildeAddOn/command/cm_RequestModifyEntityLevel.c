#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_modify_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLDTL 0x004c6ba0 */
/* ADDRESS: GOLD 0x004c6020 */
/* ADDRESS: GOLDDETL 0x004b43a0 */
/* ADDRESS: GOLDDE 0x004c6020 */
void cm_RequestModifyEntityLevel(int entityId, int index, int delta)
{
	char buf[0x9c];
	CM_MODIFY_ENTITY_LEVEL_CMD* packet;

	packet = (CM_MODIFY_ENTITY_LEVEL_CMD*) buf;
	packet->command_id = cmdt_MODIFY_STAT;
	packet->entity_id = entityId;
	packet->stat_index = index;
	packet->stat_delta = delta;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
