/* Formats the network statistics summary and its 106 hourly rows. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "net.h"

#include <stdio.h>

/* ADDRESS: GOLDTL 0x00420bf0 */
/* ADDRESS: GOLDDETL 0x0041db50 */
/* ADDRESS: GOLDDE 0x00424860 */
void nt_FormatPacketStats(void)
{
	unsigned int packetType;
	char statsLine[256];
	unsigned int* packetCounters;

	sprintf(
		statsLine,
		"Recv: %u Packets w/ %u bytes, Send: %u Packets w/ %u bytes",
		nt_ReceivedPacketCount,
		(unsigned int) nt_ReceivedBytes,
		(unsigned int) nt_SentPacketCount,
		(unsigned int) nt_SentBytes
	);
	packetCounters = (unsigned int*) &nt_PacketStats;
	for (packetType = 0; packetType < 0x6a; packetType++, packetCounters += 4) {
		sprintf(
			statsLine,
			"%u. Recv: %u Packets (%02f%%) w/ %u bytes (%02f%%), Send: %u Packets (%02f%%) w/ %u bytes (%02f%%)",
			packetType,
			packetCounters[0],
			((double) packetCounters[0] * 100.0) / nt_ReceivedPacketCount,
			packetCounters[1],
			((double) packetCounters[1] * 100.0) / (unsigned int) nt_ReceivedBytes,
			packetCounters[2],
			((double) packetCounters[2] * 100.0) / (unsigned int) nt_SentPacketCount,
			packetCounters[3],
			((double) packetCounters[3] * 100.0) / (unsigned int) nt_SentBytes
		);
	}
}
