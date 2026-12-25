/* clang-format off */

#if !defined(REBREW_SERVER)
#include <stdio.h>
#include <string.h>
#include "Develop/Units/net/net.h"
#include "Develop/Units/net/nt_sockaddr_in.h"
#endif

#if defined(REBREW_SERVER)
#include "Develop/Units/Error/error.h"
#include <windows.h>
#include <winsock.h>
#endif
/* clang-format on */

#if !defined(REBREW_SERVER)
/* SIZE 0x10 */
typedef struct {
	short family;
	unsigned short port;
	unsigned long addr;
	char zero[8];
} SockAddr;

/* SIZE 0x80 */
typedef struct {
	char name[0x10];
	char info[0x6c];
	int size;
} Host;

#endif

#if !defined(REBREW_SERVER)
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
__declspec(dllimport) int __stdcall closesocket(int);
__declspec(dllimport) int __stdcall sendto(int, int, int, int, int, int);
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
__declspec(dllimport) int __stdcall WSAGetLastError(void);
__declspec(dllimport) int __stdcall WSACleanup(void);
__declspec(dllimport) int __stdcall ioctlsocket(int, long, unsigned long*);
__declspec(dllimport) int __stdcall recvfrom(int, char*, int, int, void*, int*);
__declspec(dllimport) char* __stdcall inet_ntoa(unsigned long);
#endif

int nt_BroadcastSocket = -1;

#if !defined(REBREW_SERVER)
struct NT_SOCKADDR_IN nt_BroadcastAddr;
struct NT_SOCKADDR_IN nt_BroadcastBindAddr;
#endif

#if !defined(REBREW_SERVER)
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

#endif

#if defined(REBREW_SERVER)
/* REF 0x10027030: dword 0xffffffff then path then "Sending Broadcast".
 * Anonymous string COMDATs omitted the leading dword and shifted every later
 * .data symbol by -4 (need dictionary, crashdump blob, LogFile, ...). */
/* SIZE 0x10 -- struct sockaddr_in (Winsock system struct) */
void SendBroadcastPacket(int port, char* buf)
{
	SOCKET s;
	struct sockaddr_in bind_addr;
	struct sockaddr_in broadcast_addr;
	int broadcast_enable;

	broadcast_enable = 1;
	s = socket(AF_INET, SOCK_DGRAM, 0);
	setsockopt(s, SOL_SOCKET, SO_BROADCAST, (char*) &broadcast_enable, 4);

	bind_addr.sin_family = AF_INET;
	bind_addr.sin_addr.s_addr = htonl(0);
	bind_addr.sin_port = htons(0);
	bind(s, (struct sockaddr*) &bind_addr, 16);

	broadcast_addr.sin_family = AF_INET;
	broadcast_addr.sin_addr.s_addr = htonl(0xFFFFFFFF);
	broadcast_addr.sin_port = htons((unsigned short) port);
	sendto(s, buf, 0x6a, 0, (struct sockaddr*) &broadcast_addr, 16);

	closesocket(s);

	LogMessageInternal("D:\\Develop\\Units\\net\\broadcast.c", 0x14f, "Sending Broadcast", 1);
}

/* GOLDTL closes the same socket in nt_CloseBroadcastSocket at 0x402320. */
void CloseBroadcastSocket(void)
{
	SOCKET s;

	s = (SOCKET) nt_BroadcastSocket;
	if (s != INVALID_SOCKET) {
		closesocket(s);
		nt_BroadcastSocket = -1;
	}
}

#endif

#if !defined(REBREW_SERVER)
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

/* Listens on the UDP port for server announcements until the timeout
 * expires or max hosts are listed; returns the host count. */
/* ADDRESS: GOLDDETL 0x00401ce0 */
/* ADDRESS: GOLDDE 0x00401ea0 */
int nt_ListenForServerAnnouncements(unsigned short port, unsigned long timeout, Host* hosts, int max)
{
	char wsa[0x190];
	char announcementPacket[0x100];
	SockAddr from;
	SockAddr local;
	unsigned long startTick;
	int peerAddressLength;
	unsigned long nonBlockingMode;
	int socketHandle;
	int hostCount;
	int hostIndex;
	Host* nextHostSlot;

	nonBlockingMode = 1;
	startTick = timeGetTime();
	hostCount = 0;
	if (max <= 0) {
		return -2;
	}
	{
		int len;

		len = max << 7;
		/* Block-fill prelude no msvc6 C spelling emits (docs/codegen-walls.md 6b). */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (hosts);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, hosts       ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (WSAStartup(2, wsa) == -1) {
		fprintf(stderr, "WSAStartup failed with error %d\n", WSAGetLastError());
		WSACleanup();
		return -1;
	}
	local.family = 2;
	local.addr = 0;
	local.port = htons(port);
	socketHandle = socket(2, 2, 0);
	if (socketHandle == -1) {
		WSACleanup();
		return -1;
	}
	if (bind(socketHandle, &local, 0x10) == -1) {
		WSACleanup();
		return -1;
	}
	if (ioctlsocket(socketHandle, 0x8004667e, &nonBlockingMode) == -1) {
		WSACleanup();
		return -1;
	}
	nextHostSlot = hosts;
	while (timeGetTime() - startTick < timeout && hostCount < max) {
		peerAddressLength = 0x10;
		if ((unsigned int) recvfrom(socketHandle, announcementPacket, 0x100, 0, &from, &peerAddressLength) < 6) {
			continue;
		}
		if (*(short*) (announcementPacket + 4) != 0x6a) {
			continue;
		}
		if (*(short*) (announcementPacket + 2) != 1 && *(short*) (announcementPacket + 2) != 4) {
			continue;
		}
		if (*(short*) announcementPacket != 1) {
			continue;
		}
		for (hostIndex = 0; hostIndex < hostCount; hostIndex++) {
			if (strcmp(hosts[hostIndex].name, inet_ntoa(from.addr)) == 0) {
				goto next;
			}
		}
		strcpy(nextHostSlot->name, inet_ntoa(from.addr));
		if (*(short*) (announcementPacket + 2) == 1) {
			memcpy(nextHostSlot->info, announcementPacket, 0x2a);
			nextHostSlot->size = 0x3f;
		}
		else {
			memcpy(nextHostSlot->info, announcementPacket, 0x6a);
			nextHostSlot->size = 0x7f;
		}
		hostCount++;
		nextHostSlot++;
	next:;
	}
	closesocket(socketHandle);
	WSACleanup();
	return hostCount;
}

#endif

#if defined(REBREW_SERVERDE)
#include "Develop/Units/net/net.h"
#include "nt_sockaddr_in.h"

#if defined(REBREW_SERVERDE)
struct sockaddr_in nt_BroadcastAddr;
#else
__declspec(dllimport) int __stdcall sendto(int, int, int, int, int, int);
#endif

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

#endif
