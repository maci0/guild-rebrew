#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c5c40 */
/* ADDRESS: GOLDTL 0x004c67c0 */
/* ADDRESS: GOLDDETL 0x004b3fc0 */
/* ADDRESS: GOLDDE 0x004c5c40 */
int cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload)
{
	char buf[0x9c];

	buf[0] = 0x50;
	*(int*) (buf + 0x10) = slotId;
	*(int*) (buf + 0x40) = cut_ActiveCutscene != 0 ? *cut_ActiveCutscene : -1;
	memcpy(buf + 0x14, payload, 0x2c);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
