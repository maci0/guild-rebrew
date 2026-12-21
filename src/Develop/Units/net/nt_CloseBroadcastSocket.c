#include "Develop/Units/net/net.h"

extern int(__stdcall* imp_closesocket)(int);

/* ADDRESS: GOLDDETL 0x00401c90 */
/* ADDRESS: GOLDDE 0x00401e50 */
void nt_CloseBroadcastSocket(void)
{
	int h;

	h = nt_BroadcastSocket;
	if (h != -1) {
		imp_closesocket(h);
		nt_BroadcastSocket = -1;
	}
}
