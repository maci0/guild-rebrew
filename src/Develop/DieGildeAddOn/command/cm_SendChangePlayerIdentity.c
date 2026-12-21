#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_change_player_identity_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c4770 */
/* ADDRESS: GOLDTL 0x004c50e0 */
/* ADDRESS: GOLDDETL 0x004b2af0 */
/* ADDRESS: GOLDDE 0x004c4770 */
void cm_SendChangePlayerIdentity(int player_id, int identity_id)
{
	char buf[0x9c];
	CM_CHANGE_PLAYER_IDENTITY_CMD* packet = (CM_CHANGE_PLAYER_IDENTITY_CMD*) buf;

	packet->command_id = cmdt_CHANGE_PLAYER_IDENTITY;
	packet->player_id = player_id;
	packet->identity_id = identity_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
