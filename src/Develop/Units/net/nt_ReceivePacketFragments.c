/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "net.h"

#include <stdio.h>

/* Inferred Gold name; native twin is GoldTL 4210a0. */
/* ADDRESS: GOLD 0x00424c80 */
int nt_ReceivePacketFragments(void)
{
	unsigned int recv_result;
	register int _t301;
	char _pad_88[4];
	char(buf)[256];
	register int winsock_error;
	int seq;
	short aseq;
	register char* pkt;
	int(__stdcall * recv_bytes)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		goto ret1;
	}
	if (!nt_RecvBuffer) {
		return 0;
	}
	recv_bytes = (*(int(__stdcall**)(unsigned int, char*, int, int)) 0x005eb2d8);
	if (nt_RecvOffset < 3) {
		if (0) {
		}
		recv_result = recv_bytes(
			(nt_ClientSocket),
			((*(int*) &nt_RecvOffset) & 0xffff) + nt_RecvBuffer,
			3 - ((*(int*) &nt_RecvOffset) & 0xffff),
			0
		);
		if (!recv_result) {
			goto fail;
		}
		if (recv_result == -1) {
			goto got_error;
		}
		{
			register int _reg_25;
			nt_ReceivedBytes += recv_result;
			nt_RecvOffset = nt_RecvOffset + recv_result;
		}
		if (nt_RecvOffset < 3) {
			return 0;
		}
	}
	recv_result = recv_bytes(
		nt_ClientSocket,
		((*(int*) &nt_RecvOffset) & 0xffff) + nt_RecvBuffer,
		*(unsigned short*) (nt_RecvBuffer + 1) - (0xffff & (*(int*) &nt_RecvOffset)),
		0
	);
	if (recv_result == 0) {
		nt_CloseClientConnection();
		return 1;
	}
	if (recv_result == -1) {
	got_error:
		winsock_error = (*(int(__stdcall**)(void)) 0x005eb2c4)();
		if (winsock_error == 0x2733) {
			if (0) {
			}
			return 0;
		}
		nt_ReportWinsockError(winsock_error);
	fail:
		nt_CloseClientConnection();
	ret1:
		return 1;
	}
	nt_ReceivedBytes += recv_result;
	nt_RecvOffset += recv_result;
	pkt = nt_RecvBuffer;
	if (nt_RecvOffset != *(unsigned short*) (1 + pkt)) {
	ret_false:
		return 0;
	}
	if (*(int*) (4 + pkt) == -1) {
		goto purge;
	}
	if (0) {
	}
	seq = *(int*) (pkt + 8);
	if (seq != nt_LastRecvSequence + 1) {
		if (cm_LastSyncCount == seq) {
			{
				register int _reg_58;
				{
					volatile register int _reg_23;
					{
						register int _reg_69;
						/* Preserve the measured native call and its argument conversions. */
						/* clang-format off */
						((int (*)(int, unsigned char, int, int)
						) sprintf)(buf, (char*) 0x5f7ef8, aseq = seq, cm_LastSyncCount);
						/* clang-format on */
						pkt = nt_RecvBuffer;
					}
				}
			}
			goto purge;
		}
		if ((*(char*) pkt == ' ') && (*(unsigned char*) (pkt + 0x10) == 0x0e)) {
			sprintf(buf, (char*) 0x5f7eb8, aseq = *(int*) (pkt + 8), nt_LastRecvSequence);
			pkt = nt_RecvBuffer;
			goto purge;
		}
		/* Preserve the measured native call and its argument conversions. */
		/* clang-format off */
		((int (*)(int, unsigned char, int, unsigned int)
		) sprintf)(buf, (char*) 0x5f7e70, aseq = *(int*) (pkt + 8), nt_LastRecvSequence);
		/* clang-format on */
		pkt = nt_RecvBuffer;
	}
	nt_LastRecvSequence = *(int*) (pkt + 8);
purge:
	nt_RecordPacketStats((unsigned char*) pkt, (*(int*) &nt_RecvOffset) & 0xffff, 1);
	nt_RecvBuffer = 0;
	nt_RecvOffset = 0;
	return 0;
}
