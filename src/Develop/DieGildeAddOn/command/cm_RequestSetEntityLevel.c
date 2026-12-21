#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_set_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c59b0 */
/* ADDRESS: GOLDTL 0x004c6470 */
/* ADDRESS: GOLDDETL 0x004b3d30 */
/* ADDRESS: GOLDDE 0x004c59b0 */
void cm_RequestSetEntityLevel(int entityId, char level)
{
	char buf[0x9c];
	CM_SET_ENTITY_LEVEL_CMD* packet;

	packet = (CM_SET_ENTITY_LEVEL_CMD*) buf;
	packet->command_id = cmdt_SET_ENTITY_LEVEL;
	packet->entity_id = entityId;
	packet->level = (unsigned char) level;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
