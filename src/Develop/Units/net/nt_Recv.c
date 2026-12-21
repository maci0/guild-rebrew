/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

extern int(__stdcall* imp_recv)(unsigned int s, char* buf, int len, int flags);
extern int(__stdcall* imp_WSAGetLastError)(void);
extern char str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe[70];
extern char str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn[64];
extern char str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn[100];

int sprintf(char* buf, char* fmt, ...);
void nt_RecordPacketStats(char* buf, int len, int flag);

#define NT_RECV_SYNC_COUNT cm_LastSyncCount
#define NT_RECV_FORMAT_SYNC str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn
#define NT_RECV_FORMAT_TYPE_0E str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn
#define NT_RECV_FORMAT_SEQUENCE str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe

/* ADDRESS: GOLDTL 0x004210a0 */
/* ADDRESS: GOLDDETL 0x0041df70 */
int nt_Recv(void)
{
	int(__stdcall * receiveBytes)(unsigned int, char*, int, int);
	char sequenceMessage[256];
	int receivedCount;
	int err;
	char* packet;

	if (nt_ClientSocket == -1) {
		goto ret_one;
	}
	if (nt_RecvBuffer == 0) {
		return 0;
	}
	receiveBytes = imp_recv;
	if (nt_RecvOffset < 3) {
		receivedCount = receiveBytes(
			nt_ClientSocket,
			nt_RecvBuffer + (*(int*) &nt_RecvOffset & 0xffff),
			3 - (*(int*) &nt_RecvOffset & 0xffff),
			0
		);
		if (receivedCount == 0) {
			goto fail;
		}
		if (receivedCount == -1) {
			goto got_error;
		}
		(*(int*) &nt_ReceivedBytes) += receivedCount;
		nt_RecvOffset = nt_RecvOffset + receivedCount;
		if (nt_RecvOffset < 3) {
			return 0;
		}
	}
	receivedCount = receiveBytes(
		nt_ClientSocket,
		nt_RecvBuffer + (*(int*) &nt_RecvOffset & 0xffff),
		*(unsigned short*) (nt_RecvBuffer + 1) - (*(int*) &nt_RecvOffset & 0xffff),
		0
	);
	if (receivedCount == 0) {
		nt_CloseClientConnection();
		return 1;
	}
	if (receivedCount == -1) {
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
	(*(int*) &nt_ReceivedBytes) += receivedCount;
	nt_RecvOffset = nt_RecvOffset + receivedCount;
	packet = nt_RecvBuffer;
	if (nt_RecvOffset != *(unsigned short*) (packet + 1)) {
		return 0;
	}
	if (*(int*) (packet + 4) != -1) {
		if (*(int*) (packet + 8) != nt_LastRecvSequence + 1) {
			if (*(int*) (packet + 8) == NT_RECV_SYNC_COUNT) {
				sprintf(sequenceMessage, NT_RECV_FORMAT_SYNC, *(int*) (nt_RecvBuffer + 8), NT_RECV_SYNC_COUNT);
				goto purge;
			}
			if (*nt_RecvBuffer == ' ' && nt_RecvBuffer[0x10] == 0x0e) {
				sprintf(sequenceMessage, NT_RECV_FORMAT_TYPE_0E, *(int*) (nt_RecvBuffer + 8), nt_LastRecvSequence);
				goto purge;
			}
			sprintf(sequenceMessage, NT_RECV_FORMAT_SEQUENCE, *(int*) (nt_RecvBuffer + 8), nt_LastRecvSequence);
			nt_LastRecvSequence = *(int*) (nt_RecvBuffer + 8);
		}
		else {
			nt_LastRecvSequence = *(int*) (packet + 8);
		}
	}
purge:
	nt_RecordPacketStats(nt_RecvBuffer, *(int*) &nt_RecvOffset & 0xffff, 1);
	nt_RecvBuffer = 0;
	nt_RecvOffset = 0;
	return 0;
}
