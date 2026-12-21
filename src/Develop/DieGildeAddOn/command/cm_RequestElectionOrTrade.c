#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

typedef struct CM_ELECTION_TRADE_BODY {
	int v[5];
} CM_ELECTION_TRADE_BODY;
/* SIZE 0x14 */

/* ADDRESS: GOLD 0x004c5d40 */
/* ADDRESS: GOLDTL 0x004c68c0 */
/* ADDRESS: GOLDDETL 0x004b40c0 */
/* ADDRESS: GOLDDE 0x004c5d40 */
void cm_RequestElectionOrTrade(CM_ELECTION_TRADE_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_ELECTION_OR_TRADE;
	*(CM_ELECTION_TRADE_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
