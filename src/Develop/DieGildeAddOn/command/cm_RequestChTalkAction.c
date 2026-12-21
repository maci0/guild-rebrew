#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c5bc0 */
/* ADDRESS: GOLDTL 0x004c6680 */
/* ADDRESS: GOLDDETL 0x004b3f40 */
/* ADDRESS: GOLDDE 0x004c5bc0 */
int cm_RequestChTalkAction(char* actorName, int destX, int destY, char* targetName)
{
	char buf[0x9c];

	buf[0] = 0x4e;
	strcpy(buf + 0x10, actorName);
	*(int*) (buf + 0x28) = destX;
	*(int*) (buf + 0x2c) = destY;
	if (targetName != 0) {
		strcpy(buf + 0x30, targetName);
	}
	else {
		buf[0x30] = 0;
	}
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
