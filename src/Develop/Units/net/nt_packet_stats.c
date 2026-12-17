#include "Develop/Units/net/net.h"

#include <string.h>

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDETL 0x0041dad0 */
void nt_ResetPacketStats(void)
{
	memset(nt_PacketStats, 0, sizeof(nt_PacketStats));
	nt_ReceivedPacketCount = 0;
	nt_ReceivedBytes = 0;
	nt_SentPacketCount = 0;
	nt_SentBytes = 0;
}

/* ADDRESS: GOLDDETL 0x0041db00 */
void nt_RecordPacketStats(unsigned char* packetData, unsigned int packetLength, char wasReceived)
{
	int packet_count_column;

	if (packetData != 0 && packetLength > *packetData && *packetData < 0x6a) {
		packet_count_column = wasReceived ? 0 : 2;
		nt_PacketStats[*packetData][packet_count_column]++;
		nt_PacketStats[*packetData][packet_count_column + 1] += packetLength;
	}
}
