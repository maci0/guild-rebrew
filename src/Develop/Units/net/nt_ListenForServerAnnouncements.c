

#include <stdio.h>
#include <string.h>

#pragma intrinsic(memcpy, strcmp, strcpy)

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

__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
__declspec(dllimport) int __stdcall WSAStartup(unsigned short, void*);
__declspec(dllimport) int __stdcall WSAGetLastError(void);
__declspec(dllimport) int __stdcall WSACleanup(void);
__declspec(dllimport) unsigned short __stdcall htons(unsigned short);
__declspec(dllimport) int __stdcall socket(int, int, int);
__declspec(dllimport) int __stdcall bind(int, const void*, int);
__declspec(dllimport) int __stdcall ioctlsocket(int, long, unsigned long*);
__declspec(dllimport) int __stdcall recvfrom(int, char*, int, int, void*, int*);
__declspec(dllimport) char* __stdcall inet_ntoa(unsigned long);
__declspec(dllimport) int __stdcall closesocket(int);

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
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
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
