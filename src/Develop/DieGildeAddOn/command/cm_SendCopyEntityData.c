#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4b70 */
/* ADDRESS: GOLDTL 0x004c5530 */
/* ADDRESS: GOLDDETL 0x004b2ef0 */
/* ADDRESS: GOLDDE 0x004c4b70 */
void cm_SendCopyEntityData(char* packet)
{
	char buf[0x9c];
	int i;
	int* cursor;

	buf[0] = cmdt_SET_HE;
	cursor = (int*) (packet + 0x38);
	for (i = 8; i != 0; i--) {
		if (*cursor == 0) {
			*cursor = -1;
		}
		cursor++;
	}
	cm_StageRawPacketPayload(0xf8, packet);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
