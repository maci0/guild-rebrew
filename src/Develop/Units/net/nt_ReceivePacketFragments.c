/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "net.h"
#include <stdio.h>


/* Inferred Gold name; native twin is GoldTL 4210a0. */
/* ADDRESS: GOLD 0x00424c80 */
int nt_ReceivePacketFragments(void)
{
	char buf[256];
	int n;
	int err;
	int seq;
	int aseq;
	char* pkt;
	int(__stdcall * receive)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		goto ret1;
	}
	if (nt_RecvBuffer == 0) {
		return 0;
	}
	receive = (*(int(__stdcall**)(unsigned int, char*, int, int)) 0x005eb2d8);
	if (nt_RecvOffset < 3) {
		n = receive(
			nt_ClientSocket,
			((*(int*) &nt_RecvOffset) & 0xffff) + nt_RecvBuffer,
			3 - ((*(int*) &nt_RecvOffset) & 0xffff),
			0
		);
		if (n == 0) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		nt_ReceivedBytes += n;
		nt_RecvOffset += n;
		if (nt_RecvOffset < 3) {
			return 0;
		}
	}
	n = receive(
		nt_ClientSocket,
		((*(int*) &nt_RecvOffset) & 0xffff) + nt_RecvBuffer,
		*(unsigned short*) (nt_RecvBuffer + 1) - ((*(int*) &nt_RecvOffset) & 0xffff),
		0
	);
	if (n == 0) {
		nt_CloseClientConnection();
		return 1;
	}
	if (n == -1) {
	got_error:
		err = (*(int(__stdcall**)(void)) 0x005eb2c4)();
		if (err == 0x2733) {
			return 0;
		}
		nt_ReportWinsockError(err);
	fail:
		nt_CloseClientConnection();
	ret1:
		return 1;
	}
	nt_ReceivedBytes += n;
	nt_RecvOffset += n;
	pkt = nt_RecvBuffer;
	if (nt_RecvOffset != *(unsigned short*) (pkt + 1)) {
		return 0;
	}
	if (*(int*) (pkt + 4) == -1) {
		goto purge;
	}
	seq = *(int*) (pkt + 8);
	if (seq != nt_LastRecvSequence + 1) {
		if (seq == cm_LastSyncCount) {
			sprintf(buf, (char*) 0x5f7ef8, aseq = seq, cm_LastSyncCount);
			pkt = nt_RecvBuffer;
			goto purge;
		}
		if (*(unsigned char*) pkt == ' ' && *(unsigned char*) (pkt + 0x10) == 0x0e) {
			sprintf(buf, (char*) 0x5f7eb8, aseq = *(int*) (pkt + 8), nt_LastRecvSequence);
			pkt = nt_RecvBuffer;
			goto purge;
		}
		sprintf(buf, (char*) 0x5f7e70, aseq = *(int*) (pkt + 8), nt_LastRecvSequence);
		pkt = nt_RecvBuffer;
	}
	nt_LastRecvSequence = *(int*) (pkt + 8);
purge:
	nt_RecordPacketStats((unsigned char*) pkt, (*(int*) &nt_RecvOffset) & 0xffff, 1);
	nt_RecvBuffer = 0;
	nt_RecvOffset = 0;
	return 0;
}
