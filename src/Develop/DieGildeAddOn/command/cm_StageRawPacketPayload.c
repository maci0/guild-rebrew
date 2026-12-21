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
