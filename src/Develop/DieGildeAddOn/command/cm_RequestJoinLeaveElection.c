#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

typedef struct {
	int code;
	int entity_id;
	int unknown_8;
} CM_JOIN_LEAVE_ELECTION_BODY;
/* SIZE 0xc */

/* ADDRESS: GOLD 0x004c5d80 */
/* ADDRESS: GOLDTL 0x004c6900 */
/* ADDRESS: GOLDDETL 0x004b4100 */
/* ADDRESS: GOLDDE 0x004c5d80 */
void cm_RequestJoinLeaveElection(CM_JOIN_LEAVE_ELECTION_BODY* data)
{
	char buf[0x9c];

	buf[0] = cmdt_JOIN_LEAVE_ELECTION;
	*(CM_JOIN_LEAVE_ELECTION_BODY*) (buf + 0x10) = *data;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
