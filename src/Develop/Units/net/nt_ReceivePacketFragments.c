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
	int(__stdcall * receive)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		goto return_one;
	}
	if (!(*(char**) 0x01460ae4)) {
		return 0;
	}
	receive = (*(int(__stdcall**)(unsigned int, char*, int, int)) 0x005eb2d8);
	if ((*(unsigned short*) 0x01460aec) < 3) {
		n = receive(
			nt_ClientSocket,
			(*(char**) 0x01460ae4) + ((*(unsigned int*) 0x01460aec) & 0xffff),
			3 - ((*(unsigned int*) 0x01460aec) & 0xffff),
			0
		);
		if (!n) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		(*(unsigned short*) 0x01460aec) = (*(unsigned short*) 0x01460aec) + n;
		nt_ReceivedBytes += n;
		if ((*(unsigned short*) 0x01460aec) < 3) {
			return 0;
		}
	}
	n = receive(
		nt_ClientSocket,
		(*(char**) 0x01460ae4) + ((*(unsigned int*) 0x01460aec) & 0xffff),
		*(unsigned short*) ((*(char**) 0x01460ae4) + 1) - ((*(unsigned int*) 0x01460aec) & 0xffff),
		0
	);
	if (!n) {
		nt_CloseClientConnection();
		return 1;
	}
	if (n == -1) {
	got_error:
		n = (*(int(__stdcall**)(void)) 0x005eb2c4)();
		if (n == 0x2733) {
			return 0;
		}
		nt_ReportWinsockError(n);
	fail:
		nt_CloseClientConnection();
	return_one:
		return 1;
	}
	nt_ReceivedBytes += n;
	(*(unsigned short*) 0x01460aec) = (*(unsigned short*) 0x01460aec) + n;
	if ((*(unsigned short*) 0x01460aec) != *(unsigned short*) ((*(char**) 0x01460ae4) + 1)) {
		return 0;
	}
	if (*(int*) ((*(char**) 0x01460ae4) + 4) != -1) {
		if (*(int*) ((*(char**) 0x01460ae4) + 8) != *(int*) 0x01460ac4 + 1) {
			if (*(int*) ((*(char**) 0x01460ae4) + 8) == *(int*) 0xa687e0) {
				sprintf(buf, (char*) 0x5f7ef8, *(int*) ((*(char**) 0x01460ae4) + 8), *(int*) 0xa687e0);
				goto purge;
			}
			if (*(unsigned char*) (*(char**) 0x01460ae4) == ' ' &&
				*(unsigned char*) ((*(char**) 0x01460ae4) + 0x10) == 0x0e) {
				sprintf(buf, (char*) 0x5f7eb8, *(int*) ((*(char**) 0x01460ae4) + 8), *(int*) 0x01460ac4);
				goto purge;
			}
			sprintf(buf, (char*) 0x5f7e70, *(int*) ((*(char**) 0x01460ae4) + 8), *(int*) 0x01460ac4);
		}
		*(int*) 0x01460ac4 = *(int*) ((*(char**) 0x01460ae4) + 8);
	}
purge:
	nt_RecordPacketStats((unsigned char*) (*(char**) 0x01460ae4), (*(unsigned int*) 0x01460aec) & 0xffff, 1);
	(*(char**) 0x01460ae4) = 0;
	(*(unsigned short*) 0x01460aec) = 0;
	return 0;
}
