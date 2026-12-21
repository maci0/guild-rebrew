#include <string.h>

typedef struct {
	short words[7];
} stamp14;
/* SIZE 0xe */

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/client_table_names.h"

/* ADDRESS: GOLD 0x004c4c60 */
/* ADDRESS: GOLDTL 0x004c5620 */
/* ADDRESS: GOLDDETL 0x004b2fe0 */
/* ADDRESS: GOLDDE 0x004c4c60 */
int cm_SendSetHE(char mode, unsigned char* action_record)
{
	char packet[0x9c];

	packet[0] = 0x1d;
	*(int*) (packet + 0x10) = *(int*) (action_record + 4);
	*(stamp14*) (packet + 0x14) = *(stamp14*) (action_record + 0x44);
	*(stamp14*) (packet + 0x22) = *(stamp14*) (action_record + 0x52);
	*(stamp14*) (packet + 0x30) = *(stamp14*) (action_record + 0x60);
	packet[0x3e] = mode;
	strcpy(packet + 0x3f, he_ActionNames[*action_record]);
	cm_StageRawPacketPayload(0xa0, action_record + 0xac);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}
