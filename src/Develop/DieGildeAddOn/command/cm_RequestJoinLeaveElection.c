#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

typedef struct {
	int a;
	int b;
	int c;
} Small3i;
/* SIZE 0xc */

/* ADDRESS: GOLD 0x004c5d80 */
/* ADDRESS: GOLDTL 0x004c6900 */
/* ADDRESS: GOLDDE 0x004b4100 */
void cm_RequestJoinLeaveElection(Small3i* data)
{
	char buf[0x9c];

	buf[0] = cmdt_JOIN_LEAVE_ELECTION;
	*(Small3i*) (buf + 0x10) = *data;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
