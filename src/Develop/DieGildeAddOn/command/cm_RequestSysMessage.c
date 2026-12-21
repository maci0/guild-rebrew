#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <string.h>
#pragma intrinsic(memcpy, memset)

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c4db0 */
/* ADDRESS: GOLDTL 0x004c5790 */
/* ADDRESS: GOLDDETL 0x004b3130 */
/* ADDRESS: GOLDDE 0x004c4db0 */
void cm_RequestSysMessage(char kind, char* data)
{
	char buf[0x9c];

	buf[0] = cmdt_SYS_MESSAGE;
	buf[0x10] = kind;
	if (data != 0) {
		memcpy(buf + 0x11, data, 0x7c);
	}
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
