#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

typedef struct
{
	int a;
	int b;
	int c;
} EVIDENCE_CLEAR_ARGS;
/* SIZE 0xc */

/* ADDRESS: GOLD 0x004c4f10 */
/* ADDRESS: GOLDTL 0x004c58f0 */
/* ADDRESS: GOLDDE 0x004b3290 */
void cm_RequestClearEvidenceLink(int key, int owner, int unused)
{
	char buf[0x9c];

	buf[0] = 0x25;
	*(int*) (buf + 0x14) = owner;
	*(int*) (buf + 0x10) = key;
	*(int*) (buf + 0x18) = unused;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
