/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

extern int(__stdcall* imp_recv)(unsigned int s, char* buf, int len, int flags);
extern int(__stdcall* imp_WSAGetLastError)(void);
extern char str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe[70];
extern char str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn[64];
extern char str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn[100];

void nt_CloseClientConnection(void);
void nt_LogWinsockError(int err);
void sprintf(char* buf, char* fmt, int a, int b);
void nt_RecordPacketStats(char* buf, int len, int flag);

#define NT_RECV_SYNC_COUNT cm_LastSyncCount
#define NT_RECV_FORMAT_SYNC str_nt_Recv_Received_a_Command_with_Count_cm_LastSyn
#define NT_RECV_FORMAT_TYPE_0E str_nt_Recv_Received_Sync_cmd_Count_is_li_LastRequCn
#define NT_RECV_FORMAT_SEQUENCE str_nt_Recv_Lost_a_Command_cmd_Count_is_li_nt_LastRe

/* ADDRESS: GOLDTL 0x004210a0 */
/* ADDRESS: GOLDDE 0x0041df70 */
int nt_Recv(void)
{
	int(__stdcall * receiveBytes)(unsigned int, char*, int, int);
	char sequenceMessage[256];
	int receivedCount;
	int err;
	int currentSequence;
	int previousSequence;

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
	err = (int) nt_RecvBuffer;
	receivedCount = receiveBytes(
		nt_ClientSocket,
		nt_RecvBuffer + (*(int*) &nt_RecvOffset & 0xffff),
		*(unsigned short*) ((char*) err + 1) - (*(int*) &nt_RecvOffset & 0xffff),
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
	nt_RecvOffset = nt_RecvOffset + receivedCount;
	(*(int*) &nt_ReceivedBytes) += receivedCount;
	err = (int) nt_RecvBuffer;
	if (nt_RecvOffset != *(unsigned short*) ((char*) err + 1)) {
		return 0;
	}
	if (*(int*) ((char*) err + 4) == -1) {
		goto purge;
	}
	previousSequence = nt_LastRecvSequence;
	currentSequence = *(int*) ((char*) err + 8);
	if (currentSequence != previousSequence + 1) {
		if (currentSequence == NT_RECV_SYNC_COUNT) {
			sprintf(sequenceMessage, NT_RECV_FORMAT_SYNC, (err = currentSequence), NT_RECV_SYNC_COUNT);
			goto purge;
		}
		if (*(unsigned char*) (char*) err == ' ' && *(unsigned char*) ((char*) err + 0x10) == 0x0e) {
			sprintf(sequenceMessage, NT_RECV_FORMAT_TYPE_0E, *(int*) (nt_RecvBuffer + 8), nt_LastRecvSequence);
			goto purge;
		}
		sprintf(sequenceMessage, NT_RECV_FORMAT_SEQUENCE, *(int*) ((char*) err + 8), previousSequence);
		currentSequence = *(int*) ((char*) err + 8);
	}
	nt_LastRecvSequence = currentSequence;
purge:
	nt_RecordPacketStats(nt_RecvBuffer, *(int*) &nt_RecvOffset & 0xffff, 1);
	nt_RecvBuffer = 0;
	nt_RecvOffset = 0;
	return 0;
}
