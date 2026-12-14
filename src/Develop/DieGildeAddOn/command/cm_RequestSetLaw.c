#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#pragma pack(push, 1)

typedef struct {
	int id;
	unsigned char k;
	int v;
} SET_LAW_BODY;
/* SIZE 0x9 */

#pragma pack(pop)

/* ADDRESS: GOLD 0x004c5930 */
/* ADDRESS: GOLDTL 0x004c63f0 */
/* ADDRESS: GOLDDE 0x004b3cb0 */
void cm_RequestSetLaw(SET_LAW_BODY* body)
{
	char buf[0x9c];

	buf[0] = 0x46;
	*(SET_LAW_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
