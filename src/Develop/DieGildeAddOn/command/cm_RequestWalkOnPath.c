#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* Dispatch 0x2e -> cm_ExWalkToDummyAction (table at 0x68a9e0+0x2e*4). */
#define cmdt_EX_WALK_TO_DUMMY_ACTION 0x2e

/* ADDRESS: GOLD 0x004c5100 */
/* ADDRESS: GOLDTL 0x004c5b50 */
/* ADDRESS: GOLDDE 0x004b3480 */
void cm_RequestWalkOnPath(int entity_id, int x, int y, int target_id)
{
	char buf[0x9c];

	buf[0] = cmdt_EX_WALK_TO_DUMMY_ACTION;
	*(int*) (buf + 0x10) = entity_id;
	*(int*) (buf + 0x14) = x;
	*(int*) (buf + 0x18) = y;
	*(int*) (buf + 0x1c) = target_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
