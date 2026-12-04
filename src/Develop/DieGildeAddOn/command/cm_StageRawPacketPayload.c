


#include <string.h>

extern int cm_StagedRawPacketLen;
extern unsigned short cm_RawPacketPayloadBuf;
extern char g_aece02[];

/* ADDRESS: GOLDDE 0x004b2800 */
int __cdecl cm_StageRawPacketPayload(unsigned short n, void* src)
{
	if (cm_StagedRawPacketLen != 0) {
		return 0;
	}
	if (n > 0x3fe) {
		return 0;
	}
	cm_RawPacketPayloadBuf = n;
	memcpy(g_aece02, src, n);
	cm_StagedRawPacketLen = n + 2;
	return 1;
}
