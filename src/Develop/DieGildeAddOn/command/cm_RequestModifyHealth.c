#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_modify_health_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c5f60 */
/* ADDRESS: GOLDTL 0x004c6ae0 */
/* ADDRESS: GOLDDETL 0x004b42e0 */
/* ADDRESS: GOLDDE 0x004c5f60 */
void cm_RequestModifyHealth(int entityId, int delta)
{
	char buf[0x9c];
	CM_MODIFY_HEALTH_CMD* packet;

	packet = (CM_MODIFY_HEALTH_CMD*) buf;
	packet->command_id = cmdt_MODIFY_HEALTH;
	packet->entity_id = entityId;
	packet->health_delta = delta;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
