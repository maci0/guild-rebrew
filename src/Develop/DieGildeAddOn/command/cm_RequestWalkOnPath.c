#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* Dispatch 0x2e -> cm_ExWalkToDummyAction (table at 0x68a9e0+0x2e*4). */
#define cmdt_EX_WALK_TO_DUMMY_ACTION 0x2e

/* ADDRESS: GOLD 0x004c5100 */
/* ADDRESS: GOLDTL 0x004c5b50 */
/* ADDRESS: GOLDDETL 0x004b3480 */
/* ADDRESS: GOLDDE 0x004c5100 */
void cm_RequestWalkOnPath(int entity_id, int cell_x, int cell_y, int target_id)
{
	char packet[0x9c];

	packet[0] = cmdt_EX_WALK_TO_DUMMY_ACTION;
	*(int*) (packet + 0x10) = entity_id;
	*(int*) (packet + 0x14) = cell_x;
	*(int*) (packet + 0x18) = cell_y;
	*(int*) (packet + 0x1c) = target_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}
