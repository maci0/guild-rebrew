#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLDTL 0x004c5d60 */
/* ADDRESS: GOLD 0x004c52a0 */
/* ADDRESS: GOLDDETL 0x004b3620 */
/* ADDRESS: GOLDDE 0x004c52a0 */
void cm_RequestSpawnBuildingCharacter(int id, int type, int sub)
{
	char buf[0x9c];

	buf[0] = 0x34;
	*(int*) (buf + 0x10) = id;
	*(int*) (buf + 0x14) = type;
	*(int*) (buf + 0x18) = sub;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
