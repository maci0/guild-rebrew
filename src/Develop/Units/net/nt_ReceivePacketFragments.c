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
	unsigned short off;
	int bytes;
	int n;
	int err;
	int seq;
	int last;
	int(__stdcall * receive)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		return 1;
	}
	p = (*(char**) 0x01460ae4);
	if (p == 0) {
		return 0;
	}
	receive = (*(int(__stdcall**)(unsigned int, char*, int, int)) 0x005eb2d8);
	if ((*(unsigned short*) 0x01460aec) < 3) {
		n = receive(
			nt_ClientSocket,
			p + ((*(unsigned short*) 0x01460aec) & 0xffff),
			3 - ((*(unsigned short*) 0x01460aec) & 0xffff),
			0
		);
		if (n) {
			if (n == -1) {
				goto got_error;
			}
		}
		else {
			goto fail;
		}
		off = (*(unsigned short*) 0x01460aec) + n;
		bytes = (*&nt_ReceivedBytes) + n;
		(*&nt_ReceivedBytes) = bytes;
		(*(unsigned short*) 0x01460aec) = off;
		if (off < 3) {
			return 0;
		}
		p = (*(char**) 0x01460ae4);
	}
	n = receive(
		nt_ClientSocket,
		p + ((*(unsigned short*) 0x01460aec) & 0xffff),
		*(unsigned short*) (p + 1) - ((*(unsigned short*) 0x01460aec) & 0xffff),
		0
	);
	if (!n) {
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
		return 1;
	}
	bytes = (*&nt_ReceivedBytes) + n;
	off = (*(unsigned short*) 0x01460aec) + n;
	(*&nt_ReceivedBytes) = bytes;
	(*(unsigned short*) 0x01460aec) = off;
	p = (*(char**) 0x01460ae4);
	if (off != *(unsigned short*) (p + 1)) {
		return 0;
	}
	if (*(int*) (p + 4) != -1) {
		last = (*(int*) 0x01460ac4);
		seq = *(int*) (p + 8);
		if (seq != last + 1) {
			if (seq == *(int*) 0xa687e0) {
				sprintf(buf, (char*) 0x5f7ef8, seq, *(int*) 0xa687e0);
				p = (*(char**) 0x01460ae4);
				goto purge;
			}
			if (*(unsigned char*) p != ' ') {
				goto third;
			}
			if (*(unsigned char*) (p + 0x10) != 0x0e) {
				goto third;
			}
			sprintf(buf, (char*) 0x5f7eb8, *(int*) (p + 8), last);
			p = (*(char**) 0x01460ae4);
			goto purge;
		third:
			sprintf(buf, (char*) 0x5f7e70, *(int*) (p + 8), last);
			p = (*(char**) 0x01460ae4);
			seq = *(int*) (p + 8);
		}
		(*(int*) 0x01460ac4) = seq;
	}
purge:
	nt_RecordPacketStats((unsigned char*) p, (*(unsigned short*) 0x01460aec) & 0xffff, 1);
	(*(char**) 0x01460ae4) = 0;
	(*(unsigned short*) 0x01460aec) = 0;
	return 0;
}
