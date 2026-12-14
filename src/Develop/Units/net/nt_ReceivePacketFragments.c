/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "net.h"
#include <stdio.h>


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
	p = (*(char**) 0x01460ae4);
	if (p == 0) {
		return 0;
	}
	receive = (*(int(__stdcall**)(unsigned int, char*, int, int)) 0x005eb2d8);
	if ((*(unsigned short*) 0x01460aec) < 3) {
		n = receive(nt_ClientSocket, p + ((*(int*) 0x01460aec) & 0xffff), 3 - ((*(int*) 0x01460aec) & 0xffff), 0);
		if (n == 0) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		(*&nt_ReceivedBytes) += n;
		if (((*(unsigned short*) 0x01460aec) += n) < 3) {
			return 0;
		}
		p = (*(char**) 0x01460ae4);
	}
	n = receive(
		nt_ClientSocket,
		p + ((*(int*) 0x01460aec) & 0xffff),
		*(unsigned short*) (p + 1) - ((*(int*) 0x01460aec) & 0xffff),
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
	done1:
		return 1;
	}
	(*&nt_ReceivedBytes) += n;
	(*(unsigned short*) 0x01460aec) = (*(unsigned short*) 0x01460aec) + n;
	p = (*(char**) 0x01460ae4);
	if ((*(unsigned short*) 0x01460aec) != *(unsigned short*) (p + 1)) {
		return 0;
	}
	if (*(int*) (p + 4) == -1) {
		goto purge;
	}
	n = *(int*) (p + 8);
	if ((*(int*) 0x01460ac4) + 1 == n) {
		goto store_seq;
	}
	if (n == *(int*) 0xa687e0) {
		sprintf(buf, (char*) 0x5f7ef8, *(int*) (p + 8), *(int*) 0xa687e0);
		p = (*(char**) 0x01460ae4);
		goto purge;
	}
	if (*(unsigned char*) p == ' ' && *(unsigned char*) (p + 0x10) == 0x0e) {
		sprintf(buf, (char*) 0x5f7eb8, *(int*) (p + 8), (*(int*) 0x01460ac4));
		p = (*(char**) 0x01460ae4);
		goto purge;
	}
	sprintf(buf, (char*) 0x5f7e70, *(int*) (p + 8), (*(int*) 0x01460ac4));
	p = (*(char**) 0x01460ae4);
	n = *(int*) (p + 8);
store_seq:
	(*(int*) 0x01460ac4) = n;
purge:
	nt_RecordPacketStats((unsigned char*) p, (*(int*) 0x01460aec) & 0xffff, 1);
	(*(char**) 0x01460ae4) = 0;
	(*(unsigned short*) 0x01460aec) = 0;
	return 0;
}
