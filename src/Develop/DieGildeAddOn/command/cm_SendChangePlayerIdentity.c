#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4770 */
/* ADDRESS: GOLDTL 0x004c50e0 */
/* ADDRESS: GOLDDE 0x004b2af0 */
void cm_SendChangePlayerIdentity(int player_id, int identity_id)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_PLAYER_IDENTITY;
	*(int*) (buf + 0x10) = player_id;
	*(int*) (buf + 0x14) = identity_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
