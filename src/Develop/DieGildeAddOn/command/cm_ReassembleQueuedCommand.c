#include <string.h>
extern int cm_ReassembledCommandLen;

#pragma intrinsic(memcpy)

extern char* cm_CommandQueueHead;
extern unsigned char cm_IncomingPacketData[];

/* ADDRESS: GOLDTL 0x004c4250 */
/* ADDRESS: GOLDDE 0x004b1c60 */
int __cdecl cm_ReassembleQueuedCommand(char* obj)
{
	char* e;
	char* prev;
	int i;

	if (*(int*) (obj + 0xc) == 0) {
		return 0;
	}
	for (e = cm_CommandQueueHead; e != 0; e = *(char**) (e + 0x95)) {
		if (*(unsigned char*) (e + 3) == *(unsigned char*) (obj + 3) &&
				*(int*) (e + 8) == *(int*) (obj + 0xc)) {
			break;
		}
	}
	if (e == 0) {
		return 0;
	}
	*(int*) (obj + 0xc) = 0;
	cm_ReassembledCommandLen = *(unsigned short*) (e + 0x10);
	memcpy(cm_IncomingPacketData, e + 0x12, 0x7e);
	*e = 0;
	i = 0x7e;
	prev = e;
	while (i < cm_ReassembledCommandLen) {
		e = cm_CommandQueueHead;
		if (e == 0) {
			return 0;
		}
		while (!(*(unsigned char*) (e + 3) == *(unsigned char*) (prev + 3) &&
			*(int*) (e + 8) == *(int*) (prev + 0xc))) {
			e = *(char**) (e + 0x95);
			if (e == 0) {
				return 0;
			}
		}
		*(int*) (prev + 0xc) = 0;
		memcpy(cm_IncomingPacketData + i, e + 0x10, 0x80);
		*e = 0;
		i += 0x80;
		prev = e;
	}
	*(int*) (e + 0xc) = 0;
	return cm_ReassembledCommandLen;
}
unsigned char _dpad_9badd0[712560];
