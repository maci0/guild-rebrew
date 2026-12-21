/* clang-format off */
#include "Develop/Units/net/net.h"
#include "nt_sockaddr_in.h"
/* clang-format on */

__declspec(dllimport) int __stdcall WSAStartup(unsigned short, void*);
__declspec(dllimport) int __stdcall socket(int, int, int);
__declspec(dllimport) int __stdcall setsockopt(int, int, int, const char*, int);
__declspec(dllimport) unsigned long __stdcall htonl(unsigned long);
__declspec(dllimport) unsigned short __stdcall htons(unsigned short);
__declspec(dllimport) int __stdcall bind(int, const void*, int);
__declspec(dllimport) unsigned long __stdcall GetLastError(void);
__declspec(dllimport) unsigned long __stdcall FormatMessageA(
	unsigned long,
	const void*,
	unsigned long,
	unsigned long,
	char*,
	unsigned long,
	void*
);
__declspec(dllimport) void* __stdcall LocalFree(void*);

/* Opens the UDP broadcast socket once: bound to any address, with the
 * broadcast destination on the given port. */
/* ADDRESS: GOLD 0x00401d50 */
/* ADDRESS: GOLDTL 0x00402220 */
/* ADDRESS: GOLDDETL 0x00401b90 */
/* ADDRESS: GOLDDE 0x00401d50 */
void nt_InitBroadcastSocket(unsigned short port)
{
	int one;
	char* msg;
	char wsa[0x190];

	one = 1;
	if (nt_BroadcastSocket != -1) {
		return;
	}
	WSAStartup(2, wsa);
	nt_BroadcastSocket = socket(2, 2, 0);
	if (nt_BroadcastSocket == -1) {
		GetLastError();
		if (FormatMessageA(0x1300, 0, GetLastError(), 0x400, (char*) &msg, 0, 0) == 0) {
			LocalFree(msg);
		}
		return;
	}
	setsockopt(nt_BroadcastSocket, 0xffff, 0x20, (const char*) &one, 4);
	nt_BroadcastBindAddr.family = 2;
	nt_BroadcastBindAddr.addr = htonl(0);
	nt_BroadcastBindAddr.port = htons(0);
	bind(nt_BroadcastSocket, &nt_BroadcastBindAddr, 0x10);
	nt_BroadcastAddr.family = 2;
	nt_BroadcastAddr.addr = htonl(0xffffffff);
	nt_BroadcastAddr.port = htons(port);
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_14eaae0[423232];
#endif
