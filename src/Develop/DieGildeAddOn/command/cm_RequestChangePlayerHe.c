#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c5970 */
/* ADDRESS: GOLDTL 0x004c6430 */
/* ADDRESS: GOLDDETL 0x004b3cf0 */
/* ADDRESS: GOLDDE 0x004c5970 */
void cm_RequestChangePlayerHe(int entity_id, int kind, int unused)
{
	char buf[0x9c];

	buf[0] = 0x47;
	*(int*) (buf + 0x10) = entity_id;
	*(int*) (buf + 0x14) = kind;
	*(int*) (buf + 0x18) = unused;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
