/* Reads one network packet fragment into the receive buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "net.h"
#include <stdio.h>


void __cdecl nt_CloseClientConnection(void);
void __cdecl nt_ReportWinsockError(int err);
void __cdecl nt_RecordPacketStats(unsigned char* buf, unsigned int len, char flag);

/* Inferred Gold name; native twin is GoldTL 4210a0. */
/* ADDRESS: GOLD 0x00424c80 */
int __cdecl nt_ReceivePacketFragments(void)
{
	char buf[256];
	int n;
	int err;
	int (__stdcall* receive)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		return 1;
	}
	if ((*(char**) 0x01460ae4) == 0) {
		return 0;
	}
	receive = (*(int (__stdcall **)(unsigned int, char*, int, int)) 0x005eb2d8);
	if ((*(unsigned short*) 0x01460aec) < 3) {
		n = receive(nt_ClientSocket, (*(char**) 0x01460ae4) + ((*(unsigned short*) 0x01460aec) & 0xffff),
		             3 - ((*(unsigned short*) 0x01460aec) & 0xffff), 0);
		if (n == 0) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		(*(int *)&nt_ReceivedBytes) += n;
		(*(unsigned short*) 0x01460aec) = (*(unsigned short*) 0x01460aec) + n;
		if ((*(unsigned short*) 0x01460aec) < 3) {
			return 0;
		}
	}
	n = receive(nt_ClientSocket, (*(char**) 0x01460ae4) + ((*(unsigned short*) 0x01460aec) & 0xffff),
	             *(unsigned short*) ((*(char**) 0x01460ae4) + 1) - ((*(unsigned short*) 0x01460aec) & 0xffff), 0);
	if (n == 0) {
		nt_CloseClientConnection();
		return 1;
	}
	if (n == -1) {
got_error:
		err = (*(int (__stdcall **)(void)) 0x005eb2c4)();
		if (err == 0x2733) {
			return 0;
		}
		nt_ReportWinsockError(err);
fail:
		nt_CloseClientConnection();
		return 1;
	}
	(*(int *)&nt_ReceivedBytes) += n;
	(*(unsigned short*) 0x01460aec) = (*(unsigned short*) 0x01460aec) + n;
	if ((*(unsigned short*) 0x01460aec) != *(unsigned short*) ((*(char**) 0x01460ae4) + 1)) {
		return 0;
	}
	if (*(int*) ((*(char**) 0x01460ae4) + 4) == -1) {
		nt_RecordPacketStats((unsigned char*) (*(char**) 0x01460ae4), (*(unsigned short*) 0x01460aec) & 0xffff, 1);
		(*(char**) 0x01460ae4) = 0;
		(*(unsigned short*) 0x01460aec) = 0;
		return 0;
	}
	n = *(int*) ((*(char**) 0x01460ae4) + 8);
	if (n != (*(int*) 0x01460ac4) + 1) {
		if (n == *(int*) 0xa687e0) {
			sprintf(buf, (char*) 0x5f7ef8, n, *(int*) 0xa687e0);
			goto purge;
		}
		if (*(unsigned char*) (*(char**) 0x01460ae4) == ' ' &&
		    *(unsigned char*) ((*(char**) 0x01460ae4) + 0x10) == 0x0e) {
			sprintf(buf, (char*) 0x5f7eb8, n, (*(int*) 0x01460ac4));
			goto purge;
		}
		sprintf(buf, (char*) 0x5f7e70, n, (*(int*) 0x01460ac4));
	}
	(*(int*) 0x01460ac4) = n;
purge:
	nt_RecordPacketStats((unsigned char*) (*(char**) 0x01460ae4), (*(unsigned short*) 0x01460aec) & 0xffff, 1);
	(*(char**) 0x01460ae4) = 0;
	(*(unsigned short*) 0x01460aec) = 0;
	return 0;
}
