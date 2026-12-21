#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

/* Lobby packet 0x5f subcommand 3 (leave lobby). */
typedef struct {
	char kind;
	char pad1[0xf];
	int subcommand;
	int client_id;
	char pad18[0x84];
} LB_LEAVE_LOBBY_PACKET;

/* ADDRESS: GOLD 0x004cd6a0 */
/* ADDRESS: GOLDTL 0x004ce260 */
/* ADDRESS: GOLDDETL 0x004bba00 */
/* ADDRESS: GOLDDE 0x004cd6a0 */
void lb_RequestLeaveLobby(int unused)
{
	LB_LEAVE_LOBBY_PACKET packet;

	memset(&packet.subcommand, 0, 0x80);
	packet.kind = 0x5f;
	packet.subcommand = 3;
	packet.client_id = lb_LocalClientId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &packet);
}
