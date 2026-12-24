#include "Develop/Units/net/net.h"

__declspec(dllimport) int __stdcall closesocket(int);

/* ADDRESS: GOLDDETL 0x00401c90 */
/* ADDRESS: GOLDDE 0x00401e50 */
void nt_CloseBroadcastSocket(void)
{
	int h;

	h = nt_BroadcastSocket;
	if (h != -1) {
		closesocket(h);
		nt_BroadcastSocket = -1;
	}
}
