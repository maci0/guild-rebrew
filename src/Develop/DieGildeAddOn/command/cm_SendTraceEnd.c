#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c4580 */
/* ADDRESS: GOLDTL 0x004c4ef0 */
/* ADDRESS: GOLDDE 0x004b2900 */
void cm_SendTraceEnd(char* source)
{
	char buf[0x9c];

	buf[0] = 6;
	strncpy(buf + 0x10, source, 0x80);
	cm_EnqueueClientPacket(buf);
}
