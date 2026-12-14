#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c54a0 */
/* ADDRESS: GOLDTL 0x004c5f60 */
/* ADDRESS: GOLDDE 0x004b3820 */
void cm_SendSetGebBesitzer(int gebId, int eigentuemerId, int besitzerId)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_GEB_BESITZER;
	*(int*) (buf + 0x10) = gebId;
	*(int*) (buf + 0x14) = eigentuemerId;
	*(int*) (buf + 0x18) = besitzerId;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
