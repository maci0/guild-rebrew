#include <string.h>

int cm_StagedRawPacketLen;
unsigned char cm_RawPacketPayloadBuf[0x400];

/* ADDRESS: GOLD 0x004c4480 */
/* ADDRESS: GOLDTL 0x004c4df0 */
/* ADDRESS: GOLDDETL 0x004b2800 */
/* ADDRESS: GOLDDE 0x004c4480 */
int cm_StageRawPacketPayload(unsigned short payload_size, void* payload)
{
	if (cm_StagedRawPacketLen != 0) {
		return 0;
	}
	if (payload_size > 0x3fe) {
		return 0;
	}
	*(unsigned short*) cm_RawPacketPayloadBuf = payload_size;
	memcpy(cm_RawPacketPayloadBuf + sizeof(payload_size), payload, payload_size);
	cm_StagedRawPacketLen = payload_size + 2;
	return 1;
}

#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/route_point.h"

/* ADDRESS: GOLD 0x004c62a0 */
/* ADDRESS: GOLDTL 0x004c6e20 */
/* ADDRESS: GOLDDETL 0x004b4620 */
/* ADDRESS: GOLDDE 0x004c62a0 */
void cm_SendSetObjektRoute(char* record, char* head)
{
	char buf[0x9c];
	ROUTING_NODE items[8];
	int count;
	int i;
	ROUTING_NODE* point;

	point = (ROUTING_NODE*) head;
	count = rt_CountRoutePoints((char*) point);
	buf[0] = 0x68;
	*(int*) (buf + 0x10) = *(int*) (record + 2);
	*(int*) (buf + 0x14) = count;
	for (i = 0; i < count; i++) {
		items[i] = *point;
		point = point->next;
	}
	cm_StageRawPacketPayload(count << 6, (char*) items);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
#endif
