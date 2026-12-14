#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

/* Lobby packet 0x5f subcommand 1 (toggle ready); layout matches
 * cm_SendChatMessage's trailing info view. */
typedef struct {
	int client_id;
	int ready;
} LB_TOGGLE_READY_INFO;

typedef struct {
	char kind;
	char pad1[0xf];
	int subcommand;
	LB_TOGGLE_READY_INFO info;
	char pad1c[0x80];
} LB_TOGGLE_READY_PACKET;

/* ADDRESS: GOLD 0x004cd650 */
/* ADDRESS: GOLDTL 0x004ce210 */
/* ADDRESS: GOLDDE 0x004bb9b0 */
int lb_RequestToggleReady(int ready)
{
	LB_TOGGLE_READY_INFO info;
	LB_TOGGLE_READY_PACKET packet;

	memset(&packet.subcommand, 0, 0x80);
	info.client_id = lb_LocalClientId;
	packet.kind = 0x5f;
	packet.subcommand = 1;
	info.ready = ready;
	packet.info = info;
	return cm_EnqueueClientPacket((struct pkt99*)&packet);
}
