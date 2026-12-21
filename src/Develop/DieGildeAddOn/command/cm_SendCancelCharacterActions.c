#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c5230 */
/* ADDRESS: GOLDTL 0x004c5c80 */
/* ADDRESS: GOLDDETL 0x004b35b0 */
/* ADDRESS: GOLDDE 0x004c5230 */
void cm_SendCancelCharacterActions(int characterId)
{
	char buf[0x9c];

	buf[0] = 0x31;
	*(int*) (buf + 0x10) = characterId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
