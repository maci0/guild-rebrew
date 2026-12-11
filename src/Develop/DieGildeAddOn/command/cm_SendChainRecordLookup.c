
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c5050 */
/* ADDRESS: GOLDTL 0x004c5aa0 */
/* ADDRESS: GOLDDE 0x004b33d0 */
void cm_SendChainRecordLookup(int target_id, char op, char mode, short slot, char flag, int param)
{
	char buf[0x9c];

	buf[0] = 0x2c;
	*(int*) (buf + 0x14) = target_id;
	buf[0x18] = op;
	buf[0x19] = mode;
	*(short*) (buf + 0x1a) = slot;
	buf[0x1c] = flag;
	*(int*) (buf + 0x1d) = param;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
