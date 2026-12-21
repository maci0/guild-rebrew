#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLDTL 0x004c5480 */
/* ADDRESS: GOLD 0x004c4ac0 */
/* ADDRESS: GOLDDETL 0x004b2e40 */
/* ADDRESS: GOLDDE 0x004c4ac0 */
void cm_RequestChangeFloat(int entity_id, int offset, int delta)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_FLOAT;
	*(int*) (buf + 0x10) = entity_id;
	*(int*) (buf + 0x14) = offset;
	*(int*) (buf + 0x18) = delta;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
