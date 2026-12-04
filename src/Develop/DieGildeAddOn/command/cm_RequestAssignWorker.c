#include "Develop/DieGildeAddOn/command/command_ids.h"
int __cdecl gm_FindAndReserveEntity(int a, int b, int c);
void* __cdecl gm_FindAvailableResidence(int a, int b);
int __cdecl cm_EnqueueClientPacket(void* req);

/* ADDRESS: GOLDTL 0x004c6090 */
/* ADDRESS: GOLDDE 0x004b3950 */
int __cdecl cm_RequestAssignWorker(int a0, char a1, int a2, int a3)
{
	char buf[0x9c];
	char* residence;
	int worker;

	buf[0] = cmdt_EMPLOY_WORKER;
	if (a0 == 0) {
		return -1;
	}
	worker = gm_FindAndReserveEntity(a0, a2, a3);
	*(int*) (buf + 0x10) = *(int*) (a0 + 1);
	if (worker != 0) {
		if (*(int*) (worker + 0x170) != 0) {
			*(int*) (buf + 0x19) = *(int*) (worker + 4);
			goto skip;
		}
		*(int*) (buf + 0x19) = *(int*) (worker + 4);
		residence = gm_FindAvailableResidence(*(unsigned short*) worker, a0);
	} else {
		*(int*) (buf + 0x19) = -1;
		residence = gm_FindAvailableResidence(0xffff, a0);
	}
	if (residence != 0) {
		*(int*) (buf + 0x14) = *(int*) (residence + 1);
	} else {
skip:
		*(int*) (buf + 0x14) = -1;
	}
	buf[0x18] = a1;
	buf[0x1d] = a2;
	buf[0x1e] = a3;
	return cm_EnqueueClientPacket(buf);
}
