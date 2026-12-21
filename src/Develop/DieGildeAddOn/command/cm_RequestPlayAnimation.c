#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c5410 */
/* ADDRESS: GOLDTL 0x004c5ed0 */
/* ADDRESS: GOLDDETL 0x004b3790 */
/* ADDRESS: GOLDDE 0x004c5410 */
void cm_RequestPlayAnimation(int entity_id, char* anim_name, char count)
{
	char buf[0x9c];

	*(int*) (buf + 0x10) = entity_id;
	buf[0] = 0x37;
	buf[0x44] = count;
	strncpy(buf + 0x14, anim_name, 0x2f);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
