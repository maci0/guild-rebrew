#include "Develop/DieGildeAddOn/command/command_ids.h"
int gm_FindAndReserveEntity(int a, int b, int c);
void* gm_FindAvailableResidence(int a, int b);
int cm_EnqueueClientPacket(void* req);

/* ADDRESS: GOLDTL 0x004c6090 */
/* ADDRESS: GOLDDE 0x004b3950 */
int cm_RequestAssignWorker(int a0, char a1, int a2, int a3)
{
	char buf[0x9c];
	char* residence;
	int worker;
	int tmp;

	buf[0] = cmdt_EMPLOY_WORKER;
	if (a0 == 0) {
		return -1;
	}
	worker = gm_FindAndReserveEntity(a0, a2, a3);
	tmp = *(int*) (a0 + 1);
	*(int*) (buf + 0x10) = tmp;
	if (worker != 0) {
		tmp = *(int*) (worker + 4);
		*(int*) (buf + 0x19) = tmp;
		if (*(int*) (worker + 0x170) == 0) {
			residence = gm_FindAvailableResidence(*(unsigned short*) worker, a0);
		}
		else {
			goto skip;
		}
	}
	else {
		*(int*) (buf + 0x19) = -1;
		residence = gm_FindAvailableResidence(0xffff, a0);
	}
	if (residence != 0) {
		tmp = *(int*) (residence + 1);
		*(int*) (buf + 0x14) = tmp;
	}
	else {
	skip:
		*(int*) (buf + 0x14) = -1;
	}
	buf[0x18] = a1;
	buf[0x1d] = a2;
	buf[0x1e] = a3;
	return cm_EnqueueClientPacket(buf);
}
