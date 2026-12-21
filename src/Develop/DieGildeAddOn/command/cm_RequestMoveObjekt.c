#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_move_object_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4920 */
/* ADDRESS: GOLDTL 0x004c5290 */
/* ADDRESS: GOLDDETL 0x004b2ca0 */
/* ADDRESS: GOLDDE 0x004c4920 */
void cm_RequestMoveObjekt(int destination_owner_id, int source_owner_id, int object_id)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;
	CM_MOVE_OBJECT_CMD* payload;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	payload = (CM_MOVE_OBJECT_CMD*) buf;
	pkt->type = cmdt_MOVE_OBJEKT;
	payload->destination_owner_id = destination_owner_id;
	payload->source_owner_id = source_owner_id;
	payload->object_id = object_id;
	cm_EnqueueClientPacket(pkt);
}
