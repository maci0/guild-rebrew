/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* nt_RecvBuffer;
extern unsigned short nt_RecvOffset;
extern unsigned int nt_ReceivedBytes;
extern int nt_LastRecvSequence;

extern int (__stdcall* imp_recv)(unsigned int s, char* buf, int len, int flags);
extern int (__stdcall* imp_WSAGetLastError)(void);
extern int cm_LastSyncCount;
extern char str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe[70];
extern char str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn[64];
extern char str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn[100];

void nt_CloseClientConnection(void);
void nt_LogWinsockError(int err);
void sprintf(char* buf, char* fmt, int a, int b);
void nt_RecordPacketStats(char* buf, int len, int flag);

#if defined(REBREW_GOLDDE)
#define NT_RECV_SYNC_COUNT (*(int*)0xa949a0)
#define NT_RECV_FORMAT_SYNC str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn
#define NT_RECV_FORMAT_TYPE_0E str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn
#define NT_RECV_FORMAT_SEQUENCE str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe
#else
#define NT_RECV_SYNC_COUNT cm_LastSyncCount
#define NT_RECV_FORMAT_SYNC str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn
#define NT_RECV_FORMAT_TYPE_0E str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn
#define NT_RECV_FORMAT_SEQUENCE str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe
#endif

/* ADDRESS: GOLDTL 0x004210a0 */
/* ADDRESS: GOLDDE 0x0041df70 */
int nt_Recv(void)
{
	int(__stdcall * receive)(unsigned int, char*, int, int);
	char buf[256];
	int n;
	int err;
	int seq;
	int last;

	if (nt_ClientSocket == -1) {
		goto ret_one;
	}
	if (nt_RecvBuffer == 0) {
		return 0;
	}
	receive = imp_recv;
	if (nt_RecvOffset < 3) {
		n = receive(
			nt_ClientSocket,
			nt_RecvBuffer + (*(int*) &nt_RecvOffset & 0xffff),
			3 - (*(int*) &nt_RecvOffset & 0xffff),
			0
		);
		if (n == 0) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		(*(int*) &nt_ReceivedBytes) += n;
		nt_RecvOffset = nt_RecvOffset + n;
		if (nt_RecvOffset < 3) {
			return 0;
		}
	}
	err = (int) nt_RecvBuffer;
	n = receive(
		nt_ClientSocket,
		nt_RecvBuffer + (*(int*) &nt_RecvOffset & 0xffff),
		*(unsigned short*) ((char*) err + 1) - (*(int*) &nt_RecvOffset & 0xffff),
		0
	);
	if (n == 0) {
		nt_CloseClientConnection();
		return 1;
	}
	if (n == -1) {
	got_error:
		err = imp_WSAGetLastError();
		if (err == 0x2733) {
			return 0;
		}
		nt_LogWinsockError(err);
	fail:
		nt_CloseClientConnection();
	ret_one:
		return 1;
	}
	(*(int*) &nt_ReceivedBytes) += n;
	nt_RecvOffset = nt_RecvOffset + n;
	err = (int) nt_RecvBuffer;
	if (nt_RecvOffset != *(unsigned short*) ((char*) err + 1)) {
		return 0;
	}
	if (*(int*) ((char*) err + 4) == -1) {
		goto purge;
	}
	last = nt_LastRecvSequence;
	seq = *(int*) ((char*) err + 8);
	if (seq != last + 1) {
		if (seq == NT_RECV_SYNC_COUNT) {
			sprintf(buf, NT_RECV_FORMAT_SYNC, (err = seq), NT_RECV_SYNC_COUNT);
			goto purge;
		}
		if (*(unsigned char*) (char*) err == ' ' && *(unsigned char*) ((char*) err + 0x10) == 0x0e) {
			sprintf(buf, NT_RECV_FORMAT_TYPE_0E, *(int*) (nt_RecvBuffer + 8), nt_LastRecvSequence);
			goto purge;
		}
		sprintf(buf, NT_RECV_FORMAT_SEQUENCE, *(int*) ((char*) err + 8), last);
		seq = *(int*) ((char*) err + 8);
	}
	nt_LastRecvSequence = seq;
purge:
	nt_RecordPacketStats(nt_RecvBuffer, *(int*) &nt_RecvOffset & 0xffff, 1);
	nt_RecvBuffer = 0;
	nt_RecvOffset = 0;
	return 0;
}
