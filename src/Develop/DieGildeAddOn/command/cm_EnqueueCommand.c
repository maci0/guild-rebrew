#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

unsigned short __cdecl ahm_GetCommandPayloadSize(char* n);

/* ADDRESS: GOLDTL 0x004c49f0 */
/* ADDRESS: GOLDDE 0x004b2400 */
int __cdecl cm_EnqueueCommand(char* src)
{
	char* p;
	char* q;
	char** pn;

	p = cm_CommandQueueFreeHead;
	if (p == 0) {
		if (nt_ClientSocket != -1) {
			nt_CloseClientConnection();
		}
		return 1;
	}
	pn = (char**) (cm_CommandQueueFreeHead + 0x95);
	cm_CommandQueueFreeHead = *pn;
	memcpy(p, src, 0x99);
	*(unsigned short*) (p + 1) = ahm_GetCommandPayloadSize(p);
	q = cm_CommandQueueHead;
	if (q != 0) {
		while (*(char**) (q + 0x95) != 0) {
			q = *(char**) (q + 0x95);
		}
		*(char**) (p + 0x91) = q;
		*pn = 0;
		*(char**) (q + 0x95) = p;
	} else {
		*(char**) (p + 0x91) = 0;
		*pn = 0;
		cm_CommandQueueHead = p;
	}
	return 0;
}
