#include "Develop/Units/net/net.h"

#include <string.h>

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDE 0x0041dad0 */
void nt_ResetPacketStats(void)
{
	memset(nt_PacketStats, 0, sizeof(nt_PacketStats));
	nt_ReceivedPacketCount = 0;
	nt_ReceivedBytes = 0;
	nt_SentPacketCount = 0;
	nt_SentBytes = 0;
}

/* ADDRESS: GOLDDE 0x0041db00 */
void nt_RecordPacketStats(unsigned char* p, unsigned int n, char flag)
{
	int k;

	if (p != 0 && n > *p && *p < 0x6a) {
		k = flag ? 0 : 2;
		nt_PacketStats[*p][k]++;
		nt_PacketStats[*p][k + 1] += n;
	}
}
