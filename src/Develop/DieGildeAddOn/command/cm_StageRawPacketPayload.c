#include <string.h>

int cm_StagedRawPacketLen;
unsigned char cm_RawPacketPayloadBuf[0x400];

/* ADDRESS: GOLD 0x004c4480 */
/* ADDRESS: GOLDTL 0x004c4df0 */
/* ADDRESS: GOLDDE 0x004b2800 */
int cm_StageRawPacketPayload(unsigned short n, void* src)
{
	if (cm_StagedRawPacketLen != 0) {
		return 0;
	}
	if (n > 0x3fe) {
		return 0;
	}
	*(unsigned short*) cm_RawPacketPayloadBuf = n;
	memcpy(cm_RawPacketPayloadBuf + sizeof(n), src, n);
	cm_StagedRawPacketLen = n + 2;
	return 1;
}
