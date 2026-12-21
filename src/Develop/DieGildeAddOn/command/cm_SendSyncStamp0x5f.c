#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
#pragma intrinsic(memcpy, memset)

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004cd760 */
/* ADDRESS: GOLDTL 0x004ce320 */
/* ADDRESS: GOLDDETL 0x004bbac0 */
/* ADDRESS: GOLDDE 0x004cd760 */
void cm_SendSyncStamp0x5f(int* payload)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	buf[0] = 0x5f;
	*payload = lb_LocalClientId;
	*(int*) (buf + 0x10) = 2;
	memcpy(buf + 0x14, payload, 0x57);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
