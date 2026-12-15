#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
/* ADDRESS: GOLDTL 0x004c3ed0 */
void cm_InitCommandQueuePool(void)
{
	char* rec;
	char* e;
	int i;
	int z;
	int one;

	z = 0;
	for (i = 0; i < 0x2000; i++) {
		rec = (char*) cm_CommandQueuePool + i * 0x99;
		rec[0] = z;
		if (i == 0) {
			*(int*) ((char*) cm_CommandQueuePool + 0x91) = z;
			*(int*) (rec + 0x95) = (int) (rec + 0x99);
		}
		else {
			*(int*) (rec + 0x91) = (int) (rec - 0x99);
			if (i < 0x1fff) {
				*(int*) (rec + 0x95) = (int) (rec + 0x99);
			}
			else {
				*(int*) (rec + 0x95) = z;
			}
		}
	}
	*(int*) &cm_CommandQueueFreeHead = (int) cm_CommandQueuePool;
	*(int*) &cm_CommandQueueHead = z;
	cm_RecvCommandSlot.type = z;
	cm_CommandTick = z;
	*(int*) &cm_ClientPacketQueueHead = z;
	one = -1;
	for (e = (char*) cm_CommandStatusQueue; (int) e < ((int) cm_CommandStatusQueue + 0x50000); e += 0xa) {
		*(int*) (e + 2) = one;
		e[0] = 1;
	}
}
