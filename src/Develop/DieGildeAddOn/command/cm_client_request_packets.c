#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

#include <string.h>

typedef struct {
	int v[12];
} ALLOC_RAUM_BLK;
#pragma pack(push, 1)
typedef struct {
	unsigned char type;
	char pad0[0x13];
	unsigned short id;
	int value;
	unsigned short extra;
	int has_blk;
	ALLOC_RAUM_BLK blk;
	char pad2[0x4c];
} ALLOC_RAUM_MSG;
#pragma pack(pop)

#if defined(REBREW_SERVERDE) && !defined(nt_SendBuffer)
#define nt_SendBuffer nt_SendCmd
#endif

int cm_EnqueueCommand(char* node);

void cm_RequestSysMessage(char kind, char* data);

/* ADDRESS: GOLD 0x004c3680 */
/* ADDRESS: GOLDTL 0x004c3ff0 */
/* ADDRESS: GOLDDETL 0x004b1a00 */
/* ADDRESS: GOLDDE 0x004c3680 */
int cm_FlushCommandQueue(void)
{
	if (cm_ClientPacketQueueHead == 0) {
		return 0;
	}
	if (nt_ClientSocket == -1) {
		while (1) {
			if (cm_EnqueueCommand((char*) cm_ClientPacketQueueHead) != 0) {
				break;
			}
			cm_ClientPacketQueueHead = cm_ClientPacketQueueHead->next;
			if (cm_ClientPacketQueueHead == 0) {
				return 0;
			}
			cm_ClientPacketQueueHead->prev = 0;
		}
		return 1;
	}
	do {
		if (nt_SendBuffer != 0) {
			nt_FlushSend();
			if (nt_SendBuffer != 0) {
				return 0;
			}
		}
		nt_SendBuffer = (unsigned char*) cm_ClientPacketQueueHead;
		cm_ClientPacketQueueHead = cm_ClientPacketQueueHead->next;
		if (cm_ClientPacketQueueHead != 0) {
			cm_ClientPacketQueueHead->prev = 0;
		}
		nt_FlushSend();
	} while (cm_ClientPacketQueueHead != 0);
	return 0;
}

/* ADDRESS: GOLD 0x004c3ef0 */
/* ADDRESS: GOLDTL 0x004c4860 */
/* ADDRESS: GOLDDETL 0x004b2270 */
/* ADDRESS: GOLDDE 0x004c3ef0 */
void cm_SetGameSpeedSetting(unsigned int speed)
{
	char buf[0x7c];

	if (speed >= 4) {
		speed = 4;
	}
	if (speed != (*(unsigned int*) cm_GameSpeedSetting)) {
		*(unsigned int*) buf = speed;
		cm_RequestSysMessage(0x12, buf);
	}
}

#if !defined(REBREW_SERVERDE)
/* ADDRESS: GOLD 0x004c45c0 */
/* ADDRESS: GOLDTL 0x004c4f30 */
/* ADDRESS: GOLDDETL 0x004b2940 */
/* ADDRESS: GOLDDE 0x004c45c0 */
int cm_RequestAllocRaum(unsigned char id, int value, ALLOC_RAUM_BLK* block, unsigned short extra)
{
	ALLOC_RAUM_MSG msg;

	msg.type = 0xa;
	if (id == 0) {
		return -1;
	}
	msg.id = id;
	msg.value = value;
	msg.extra = extra;
	if (block != 0) {
		msg.blk = *block;
		msg.has_blk = 1;
	}
	else {
		memset(&msg.blk, 0, sizeof(msg.blk));
		msg.has_blk = 0;
	}
	return cm_EnqueueClientPacket(&msg);
}

/* ADDRESS: GOLD 0x004c4880 */
/* ADDRESS: GOLDTL 0x004c51f0 */
/* ADDRESS: GOLDDETL 0x004b2c00 */
/* ADDRESS: GOLDDE 0x004c4880 */
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags)
{
	char buf[0x9c];

	buf[0] = cmdt_SELL_OBJEKT;
	*(int*) (buf + 0x10) = targetId;
	*(int*) (buf + 0x14) = buildingId;
	*(short*) (buf + 0x18) = itemId;
	buf[0x1e] = marketId;
	*(int*) (buf + 0x1f) = amount;
	*(int*) (buf + 0x23) = flags;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}

/* ADDRESS: GOLD 0x004c5510 */
/* ADDRESS: GOLDTL 0x004c5fd0 */
/* ADDRESS: GOLDDETL 0x004b3890 */
/* ADDRESS: GOLDDE 0x004c5510 */
void cm_RequestDestroyBuilding(int value)
{
	char buf[0x9c];

	buf[0] = cmdt_DESTROY_BUILDING;
	*(int*) (buf + 0x10) = value;
	cm_EnqueueClientPacket(buf);
}

/* ADDRESS: GOLD 0x004c6320 */
/* ADDRESS: GOLDTL 0x004c6ea0 */
/* ADDRESS: GOLDDETL 0x004b46a0 */
/* ADDRESS: GOLDDE 0x004c6320 */
void cm_SendClearObjektResources(char* source)
{
	char buf[0x9c];

	buf[0] = 0x69;
	*(int*) (buf + 0x10) = *(int*) (source + 2);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#endif
