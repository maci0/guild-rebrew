

/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct {
	int sender_id;
	int channel;
	char text[0x40];
} CHAT_INFO;
/* SIZE 0x48 */

typedef struct {
	char kind;
	char pad1[0xf];
	int sender_count;
	CHAT_INFO info;
	char pad5c[0x40];
} CHAT_MSG;
/* SIZE 0x9c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004cd6e0 */
/* ADDRESS: GOLDTL 0x004ce2a0 */
/* ADDRESS: GOLDDETL 0x004bba40 */
/* ADDRESS: GOLDDE 0x004cd6e0 */
int cm_SendChatMessage(int channel, char* text)
{
	CHAT_INFO info;
	CHAT_MSG m;

	memset(&m.sender_count, 0, 0x80);
	info.sender_id = lb_LocalClientId;
	m.kind = 0x5f;
	info.channel = channel;
	strncpy(info.text, text, 0x3f);
	info.text[0x3f] = 0;
	m.sender_count = 6;
	m.info = info;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &m);
}
