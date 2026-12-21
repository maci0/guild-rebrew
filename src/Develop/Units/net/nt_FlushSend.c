

__declspec(dllimport) int __stdcall send(int s, const char* buf, int len, int flags);
__declspec(dllimport) int __stdcall WSAGetLastError(void);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

/* ADDRESS: GOLDDETL 0x0041e160 */
/* ADDRESS: GOLDDE 0x00424e70 */
int nt_FlushSend(void)
{
	int bytes_sent;
	int socket_error;

	if (nt_ClientSocket == -1) {
		return 1;
	}
	if (nt_SendBuffer == 0) {
		return 0;
	}
	bytes_sent = send(
		nt_ClientSocket,
		(char*) nt_SendBuffer + nt_SendOffset,
		*(unsigned short*) (nt_SendBuffer + 1) - nt_SendOffset,
		0
	);
	if (bytes_sent == -1) {
		socket_error = WSAGetLastError();
		if (socket_error == 10035) {
			return 0;
		}
		nt_LogWinsockError(socket_error);
		nt_CloseClientConnection();
		return 1;
	}
	nt_SendOffset += bytes_sent;
	(*(int*) &nt_SentBytes) += bytes_sent;
	if (nt_SendOffset == *(unsigned short*) (nt_SendBuffer + 1)) {
		nt_RecordPacketStats(nt_SendBuffer, nt_SendOffset, 0);
		nt_SendBuffer = 0;
		nt_SendOffset = 0;
	}
	return 0;
}
