#include "g_1552000.h"
#include "Develop/Units/net/net.h"


extern int (__stdcall *imp_sendto)(int, int, int, int, int, int);

/* ADDRESS: GOLDDE 0x00401cb0 */
void __cdecl nt_SendBroadcast(int buf, int len)
{
	int h;

	h = nt_BroadcastSocket;
	if (h != -1) {
		imp_sendto(h, buf, len, 0, (int) &nt_BroadcastAddr, 0x10);
	}
}
