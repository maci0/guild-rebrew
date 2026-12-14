#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#ifndef REBREW_SERVERDE
#include "Develop/Units/net/net.h"
#else
extern unsigned char* nt_SendCmd;
#ifndef nt_SendBuffer
#define nt_SendBuffer nt_SendCmd
#endif
#endif

int cm_EnqueueCommand(char* node);

/* ADDRESS: GOLDDE 0x004b1a00 */
int cm_FlushCommandQueue(void)
{
	if (cm_CommandQueueCount == 0)
		return 0;
	if (nt_ClientSocket == -1) {
		while (1) {
			if (cm_EnqueueCommand((char*)cm_CommandQueueCount) != 0)
				break;
			cm_CommandQueueCount = cm_CommandQueueCount->next;
			if (cm_CommandQueueCount == 0)
				return 0;
			cm_CommandQueueCount->prev = 0;
		}
		return 1;
	}
	do {
		if (nt_SendBuffer != 0) {
			nt_FlushSend();
			if (nt_SendBuffer != 0)
				return 0;
		}
		nt_SendBuffer = (unsigned char*)cm_CommandQueueCount;
		cm_CommandQueueCount = cm_CommandQueueCount->next;
		if (cm_CommandQueueCount != 0)
			cm_CommandQueueCount->prev = 0;
		nt_FlushSend();
	} while (cm_CommandQueueCount != 0);
	return 0;
}
