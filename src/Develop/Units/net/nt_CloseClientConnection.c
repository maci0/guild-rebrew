#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"
__declspec(dllimport) void __stdcall shutdown(int, int);
__declspec(dllimport) int __stdcall closesocket(int);
__declspec(dllimport) void __stdcall WSACleanup(void);

/* ADDRESS: GOLD 0x00424c30 */
/* ADDRESS: GOLDTL 0x00421050 */
/* ADDRESS: GOLDDETL 0x0041df20 */
/* ADDRESS: GOLDDE 0x00424c30 */
void nt_CloseClientConnection(void)
{
	if (nt_ClientSocket != -1) {
		shutdown(nt_ClientSocket, 2);
		closesocket(nt_ClientSocket);
		nt_ClientSocket = -1;
		nt_ConnectionClosed = 1;
	}
	WSACleanup();
	nt_WsaInitialized = 0;
}

NT_CONNECTION nt_Connection;
