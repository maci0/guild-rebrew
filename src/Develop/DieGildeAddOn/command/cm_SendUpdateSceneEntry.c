/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"



#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>
/* clang-format on */

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004cd7c0 */
/* ADDRESS: GOLDTL 0x004ce380 */
/* ADDRESS: GOLDDETL 0x004bbb20 */
/* ADDRESS: GOLDDE 0x004cd7c0 */
void cm_SendUpdateSceneEntry(void* payload)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	buf[0] = 0x5f;
	*(int*) payload = lb_LocalClientId;
	*(int*) (buf + 0x10) = 4;
	memcpy(buf + 0x14, payload, 0x57);
	cm_EnqueueClientPacket(buf);
}
