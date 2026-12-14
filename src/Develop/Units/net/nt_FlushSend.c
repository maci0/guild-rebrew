

__declspec(dllimport) int __stdcall send(int s, const char* buf, int len, int flags);
__declspec(dllimport) int __stdcall WSAGetLastError(void);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

/* ADDRESS: GOLDDE 0x0041e160 */
int nt_FlushSend(void)
{
	int n;
	int err;

	if (nt_ClientSocket == -1) {
		return 1;
	}
	if (nt_SendBuffer == 0) {
		return 0;
	}
	n = send(
		nt_ClientSocket,
		(char*) nt_SendBuffer + nt_SendOffset,
		*(unsigned short*) (nt_SendBuffer + 1) - nt_SendOffset,
		0
	);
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
	(*(int*) &nt_SentBytes) += n;
	if (nt_SendOffset == *(unsigned short*) (nt_SendBuffer + 1)) {
		nt_RecordPacketStats(nt_SendBuffer, nt_SendOffset, 0);
		nt_SendBuffer = 0;
		nt_SendOffset = 0;
	}
	return 0;
}
