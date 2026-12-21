#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>

/* Packet type 6 (trace end); no cmdt_ constant evidenced in command_ids.h. */
#define CM_TRACE_END_TYPE 6

/* ADDRESS: GOLD 0x004c4580 */
/* ADDRESS: GOLDTL 0x004c4ef0 */
/* ADDRESS: GOLDDETL 0x004b2900 */
/* ADDRESS: GOLDDE 0x004c4580 */
void cm_SendTraceEnd(char* source)
{
	char buf[0x9c];

	buf[0] = CM_TRACE_END_TYPE;
	strncpy(buf + 0x10, source, 0x80);
	cm_EnqueueClientPacket(buf);
}
