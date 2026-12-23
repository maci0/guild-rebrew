#include "Develop/Units/net/net.h"
#include "nt_sockaddr_in.h"

#if defined(REBREW_SERVERDE)
struct sockaddr_in nt_BroadcastAddr;
#else
__declspec(dllimport) int __stdcall sendto(int, int, int, int, int, int);
#endif

/* ADDRESS: GOLDDETL 0x00401cb0 */
/* ADDRESS: GOLDDE 0x00401e70 */
void nt_SendBroadcast(int packetBuffer, int packetLength)
{
	int socketHandle;

	socketHandle = nt_BroadcastSocket;
	if (socketHandle != -1) {
#if defined(REBREW_SERVERDE)
		sendto(
			socketHandle,
			(const char*) packetBuffer,
			packetLength,
			0,
			(struct sockaddr*) &nt_BroadcastAddr,
			sizeof(nt_BroadcastAddr)
		);
#else
		sendto(socketHandle, packetBuffer, packetLength, 0, (int) &nt_BroadcastAddr, 0x10);
#endif
	}
}
