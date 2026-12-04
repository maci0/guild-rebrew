/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* g_14cbca4;
extern unsigned short g_14cbcac;
extern unsigned int nt_ReceivedBytes;
extern int g_14cbc84;

extern int (__stdcall* g_662384)(unsigned int s, char* buf, int len, int flags);
extern int (__stdcall* g_662364)(void);
extern int cm_LastSyncCount;
extern char str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe[70];
extern char str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn[64];
extern char str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn[100];

void __cdecl nt_CloseClientConnection(void);
void __cdecl nt_LogWinsockError(int err);
void __cdecl sprintf(char* buf, char* fmt, int a, int b);
void __cdecl nt_RecordPacketStats(char* buf, int len, int flag);

#if defined(REBREW_GOLDDE)
#define NT_RECV_SYNC_COUNT (*(int*)0xa949a0)
#define NT_RECV_FORMAT_SYNC str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn
#define NT_RECV_FORMAT_TYPE_0E str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn
#define NT_RECV_FORMAT_SEQUENCE str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe
#else
#define NT_RECV_SYNC_COUNT cm_LastSyncCount
#define NT_RECV_FORMAT_SYNC ((char*)0x678ba0)
#define NT_RECV_FORMAT_TYPE_0E ((char*)0x678b60)
#define NT_RECV_FORMAT_SEQUENCE ((char*)0x678b18)
#endif

/* ADDRESS: GOLDTL 0x004210a0 */
/* ADDRESS: GOLDDE 0x0041df70 */
int __cdecl nt_Recv(void)
{
	char buf[256];
	int n;
	int err;
	int (__stdcall* receive)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		return 1;
	}
	if (g_14cbca4 == 0) {
		return 0;
	}
	receive = g_662384;
	if (g_14cbcac < 3) {
		n = receive(nt_ClientSocket, g_14cbca4 + (g_14cbcac & 0xffff),
		             3 - (g_14cbcac & 0xffff), 0);
		if (n == 0) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		(*(int *)&nt_ReceivedBytes) += n;
		g_14cbcac = g_14cbcac + n;
		if (g_14cbcac < 3) {
			return 0;
		}
	}
	n = receive(nt_ClientSocket, g_14cbca4 + (g_14cbcac & 0xffff),
	             *(unsigned short*) (g_14cbca4 + 1) - (g_14cbcac & 0xffff), 0);
	if (n == 0) {
		nt_CloseClientConnection();
		return 1;
	}
	if (n == -1) {
got_error:
		err = g_662364();
		if (err == 0x2733) {
			return 0;
		}
		nt_LogWinsockError(err);
fail:
		nt_CloseClientConnection();
		return 1;
	}
	(*(int *)&nt_ReceivedBytes) += n;
	g_14cbcac = g_14cbcac + n;
	if (g_14cbcac != *(unsigned short*) (g_14cbca4 + 1)) {
		return 0;
	}
	if (*(int*) (g_14cbca4 + 4) == -1) {
		nt_RecordPacketStats(g_14cbca4, g_14cbcac & 0xffff, 1);
		g_14cbca4 = 0;
		g_14cbcac = 0;
		return 0;
	}
	n = *(int*) (g_14cbca4 + 8);
	if (n != g_14cbc84 + 1) {
		if (n == NT_RECV_SYNC_COUNT) {
			sprintf(buf, NT_RECV_FORMAT_SYNC, n, NT_RECV_SYNC_COUNT);
			goto purge;
		}
		if (*(unsigned char*) g_14cbca4 == ' ' &&
		    *(unsigned char*) (g_14cbca4 + 0x10) == 0x0e) {
			sprintf(buf, NT_RECV_FORMAT_TYPE_0E, n, g_14cbc84);
			goto purge;
		}
		sprintf(buf, NT_RECV_FORMAT_SEQUENCE, n, g_14cbc84);
	}
	g_14cbc84 = n;
purge:
	nt_RecordPacketStats(g_14cbca4, g_14cbcac & 0xffff, 1);
	g_14cbca4 = 0;
	g_14cbcac = 0;
	return 0;
}
