#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c5a70 */
/* ADDRESS: GOLDTL 0x004c6530 */
/* ADDRESS: GOLDDETL 0x004b3df0 */
/* ADDRESS: GOLDDE 0x004c5a70 */
void cm_SendKillTransporter(int transporter_id)
{
	char buf[0x9c];

	buf[0] = cmdt_KILL_TRANSPORTER;
	*(int*) (buf + 0x10) = transporter_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
