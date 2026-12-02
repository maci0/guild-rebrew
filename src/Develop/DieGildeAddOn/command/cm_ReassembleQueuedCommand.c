#include <string.h>

#pragma intrinsic(memcpy)

extern char* cm_CommandQueueHead;
extern unsigned char cm_IncomingPacketData[];

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4b1c60: addresses read from its body (D18) */
#define ADDR_1005764 0xfad324
#else
#define ADDR_1005764 0x1005764
#endif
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
	*(int*) ADDR_1005764 = *(unsigned short*) (e + 0x10);
	memcpy(cm_IncomingPacketData, e + 0x12, 0x7e);
	*(char*) e = 0;
	i = 0x7e;
	prev = e;
	while (i < *(int*) ADDR_1005764) {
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
		*(char*) e = 0;
		i += 0x80;
		prev = e;
	}
	*(int*) (e + 0xc) = 0;
	return *(int*) ADDR_1005764;
}
unsigned char _dpad_9badd0[712560];
