#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c5fa0 */
/* ADDRESS: GOLDTL 0x004c6b20 */
/* ADDRESS: GOLDDETL 0x004b4320 */
/* ADDRESS: GOLDDE 0x004c5fa0 */
void cm_SendBlockCharacter(int entityId, int delta, int vacateOffices)
{
	char buf[0x9c];

	buf[0] = cmdt_MODIFY_STAMINA;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = delta;
	*(int*) (buf + 0x18) = vacateOffices;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
