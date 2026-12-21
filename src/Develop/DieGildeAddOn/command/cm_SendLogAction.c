#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c4540 */
/* ADDRESS: GOLDTL 0x004c4eb0 */
/* ADDRESS: GOLDDETL 0x004b28c0 */
/* ADDRESS: GOLDDE 0x004c4540 */
void cm_SendLogAction(char* source)
{
	char buf[0x9c];

	buf[0] = 5;
	strncpy(buf + 0x10, source, 0x80);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
