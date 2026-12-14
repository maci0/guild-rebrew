/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "net.h"
#include <stdio.h>

extern char* nt_RecvBuffer;
extern unsigned short nt_RecvOffset;
extern int nt_LastRecvSequence;
extern int cm_LastSyncCount;
extern int(__stdcall * imp_recv)(unsigned int, char*, int, int);
extern int(__stdcall * imp_WSAGetLastError)(void);

/* Inferred Gold name; native twin is GoldTL 4210a0. */
/* ADDRESS: GOLD 0x00424c80 */
int nt_ReceivePacketFragments(void)
{
	char buf[256];
	char* p;
	int n;
	int err;
	int(__stdcall * receive)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		goto done1;
	}
	p = nt_RecvBuffer;
	if (p == 0) {
		return 0;
	}
	receive = imp_recv;
	if (nt_RecvOffset < 3) {
		n = receive(nt_ClientSocket, p + (nt_RecvOffset & 0xffff), 3 - (nt_RecvOffset & 0xffff), 0);
		if (n == 0) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		(*&nt_ReceivedBytes) += n;
		if ((nt_RecvOffset += n) < 3) {
			return 0;
		}
		p = nt_RecvBuffer;
	}
	n = receive(
		nt_ClientSocket,
		p + (nt_RecvOffset & 0xffff),
		*(unsigned short*) (p + 1) - (nt_RecvOffset & 0xffff),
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
		nt_ReportWinsockError(err);
	fail:
		nt_CloseClientConnection();
	done1:
		return 1;
	}
	(*&nt_ReceivedBytes) += n;
	nt_RecvOffset = nt_RecvOffset + n;
	p = nt_RecvBuffer;
	if (nt_RecvOffset != *(unsigned short*) (p + 1)) {
		return 0;
	}
	if (*(int*) (p + 4) == -1) {
		goto purge;
	}
	n = *(int*) (p + 8);
	if (nt_LastRecvSequence + 1 == n) {
		goto store_seq;
	}
	if (n == cm_LastSyncCount) {
		sprintf(buf, (char*) 0x5f7ef8, *(int*) (p + 8), cm_LastSyncCount);
		p = nt_RecvBuffer;
		goto purge;
	}
	if (*(unsigned char*) p == ' ' && *(unsigned char*) (p + 0x10) == 0x0e) {
		sprintf(buf, (char*) 0x5f7eb8, *(int*) (p + 8), nt_LastRecvSequence);
		p = nt_RecvBuffer;
		goto purge;
	}
	sprintf(buf, (char*) 0x5f7e70, *(int*) (p + 8), nt_LastRecvSequence);
	p = nt_RecvBuffer;
	n = *(int*) (p + 8);
store_seq:
	nt_LastRecvSequence = n;
purge:
	nt_RecordPacketStats((unsigned char*) p, nt_RecvOffset & 0xffff, 1);
	nt_RecvBuffer = 0;
	nt_RecvOffset = 0;
	return 0;
}
