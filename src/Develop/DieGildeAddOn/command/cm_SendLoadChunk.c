#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
typedef struct CM_LOAD_CHUNK_BODY {
	int v[0x20];
} CM_LOAD_CHUNK_BODY;
/* SIZE 0x80 */

/* ADDRESS: GOLD 0x004c4500 */
/* ADDRESS: GOLDTL 0x004c4e70 */
/* ADDRESS: GOLDDETL 0x004b2880 */
/* ADDRESS: GOLDDE 0x004c4500 */
void cm_SendLoadChunk(CM_LOAD_CHUNK_BODY* data)
{
	char buf[0x9c];

	buf[0] = 9;
	*(CM_LOAD_CHUNK_BODY*) (buf + 0x10) = *data;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
