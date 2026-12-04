


__declspec(dllimport) int __stdcall send(int s, const char* buf, int len, int flags);
__declspec(dllimport) int __stdcall WSAGetLastError(void);

#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char* nt_SendBuffer;
extern unsigned short nt_SendOffset;
extern unsigned int nt_SentBytes;
void __cdecl nt_LogWinsockError(int err);
void __cdecl nt_CloseClientConnection(void);
void __cdecl nt_RecordPacketStats(unsigned char* p, unsigned int n, char flag);

/* ADDRESS: GOLDDE 0x0041e160 */
int __cdecl nt_FlushSend(void)
{
	int n;
	int err;

	if (nt_ClientSocket == -1) {
		return 1;
	}
	if (nt_SendBuffer == 0) {
		return 0;
	}
	n = send(nt_ClientSocket, (char*) nt_SendBuffer + nt_SendOffset, *(unsigned short*) (nt_SendBuffer + 1) - nt_SendOffset, 0);
	if (n == -1) {
		err = WSAGetLastError();
		if (err == 10035) {
			return 0;
		}
		nt_LogWinsockError(err);
		nt_CloseClientConnection();
		return 1;
	}
	nt_SendOffset += n;
	(*(int *)&nt_SentBytes) += n;
	if (nt_SendOffset == *(unsigned short*) (nt_SendBuffer + 1)) {
		nt_RecordPacketStats(nt_SendBuffer, nt_SendOffset, 0);
		nt_SendBuffer = 0;
		nt_SendOffset = 0;
	}
	return 0;
}
