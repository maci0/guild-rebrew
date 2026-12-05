#include "Develop/DieGildeAddOn/command/command_ids.h"
int cm_StageRawPacketPayload(unsigned short n, void* src);
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLDDE 0x004b2ef0 */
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
	cm_EnqueueClientPacket((struct pkt99*)buf);
}
