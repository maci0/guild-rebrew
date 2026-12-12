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
	int expected;
	int newReceived;
	unsigned short newOffset;
	int(__stdcall * receive)(unsigned int, char*, int, int);

	if (nt_ClientSocket == -1) {
		return 1;
	}
	if ((*(char**) 0x01460ae4) == 0) {
		return 0;
	}
	receive = (*(int(__stdcall**)(unsigned int, char*, int, int)) 0x005eb2d8);
	if ((*(unsigned short*) 0x01460aec) < 3) {
		n = receive(
			nt_ClientSocket,
			(*(char**) 0x01460ae4) + ((*(int*) 0x01460aec) & 0xffff),
			3 - ((*(int*) 0x01460aec) & 0xffff),
			0
		);
		if (n == 0) {
			goto fail;
		}
		if (n == -1) {
			goto got_error;
		}
		newOffset = (*(unsigned short*) 0x01460aec) + n;
		newReceived = (*&nt_ReceivedBytes) + n;
		if (newOffset < 3) {
			(*&nt_ReceivedBytes) = newReceived;
			(*(unsigned short*) 0x01460aec) = newOffset;
			return 0;
		}
		(*&nt_ReceivedBytes) = newReceived;
		(*(unsigned short*) 0x01460aec) = newOffset;
	}
	n = receive(
		nt_ClientSocket,
		(*(char**) 0x01460ae4) + ((*(int*) 0x01460aec) & 0xffff),
		*(unsigned short*) ((*(char**) 0x01460ae4) + 1) - ((*(int*) 0x01460aec) & 0xffff),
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
		return 1;
	}
	newReceived = (*&nt_ReceivedBytes) + n;
	newOffset = (*(unsigned short*) 0x01460aec) + n;
	(*&nt_ReceivedBytes) = newReceived;
	(*(unsigned short*) 0x01460aec) = newOffset;
	if (newOffset != *(unsigned short*) ((*(char**) 0x01460ae4) + 1)) {
		return 0;
	}
	if (*(int*) ((*(char**) 0x01460ae4) + 4) == -1) {
		goto purge;
	}
	n = *(int*) ((*(char**) 0x01460ae4) + 8);
	expected = (*(int*) 0x01460ac4) + 1;
	if (n == expected) {
		goto store_sequence;
	}
	if (n != expected) {
		if (n == *(int*) 0xa687e0) {
			sprintf(buf, (char*) 0x5f7ef8, n, *(int*) 0xa687e0);
			goto purge;
		}
		if (*(unsigned char*) (*(char**) 0x01460ae4) == ' ' &&
			*(unsigned char*) ((*(char**) 0x01460ae4) + 0x10) == 0x0e) {
			sprintf(buf, (char*) 0x5f7eb8, *(int*) ((*(char**) 0x01460ae4) + 8), (*(int*) 0x01460ac4));
			goto purge;
		}
		sprintf(buf, (char*) 0x5f7e70, *(int*) ((*(char**) 0x01460ae4) + 8), (*(int*) 0x01460ac4));
	}
store_sequence:
	(*(int*) 0x01460ac4) = *(int*) ((*(char**) 0x01460ae4) + 8);
purge:
	nt_RecordPacketStats((unsigned char*) (*(char**) 0x01460ae4), (*(int*) 0x01460aec) & 0xffff, 1);
	(*(char**) 0x01460ae4) = 0;
	(*(unsigned short*) 0x01460aec) = 0;
	return 0;
}
