#include "nt_sockaddr_in.h"
#include "Develop/Units/net/net.h"


#if defined(REBREW_SERVERDE)
#define nt_BroadcastSocket g_broadcast_ff
struct sockaddr_in nt_BroadcastAddr;
#else
extern int (__stdcall *imp_sendto)(int, int, int, int, int, int);
#endif

/* ADDRESS: GOLDDE 0x00401cb0 */
void nt_SendBroadcast(int buf, int len)
{
	int h;

	h = nt_BroadcastSocket;
	if (h != -1) {
#if defined(REBREW_SERVERDE)
        sendto(h, (const char*)buf, len, 0, (struct sockaddr*)&nt_BroadcastAddr, sizeof(nt_BroadcastAddr));
#else
		imp_sendto(h, buf, len, 0, (int) &nt_BroadcastAddr, 0x10);
#endif
	}
}
