#include "Develop/DieGildeAddOn/command/command.h"
#include <stdio.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(push, 1)
typedef struct HE_HDR14 {
	int x0;
	int x4;
	int x8;
	short xc;
} HE_HDR14;
#pragma pack(pop)
/* SIZE 0xe */

char* he_StartHandlungSearch(int, int, int);

/* Serializes one entity (cmd+0x14..cmd+0x3e) into the fresh record returned by
 * he_StartHandlungSearch and copies the 0xa0-byte message template into it. Native extent
 * is 244 bytes (ret at 0x004c9433); the stored 101-byte size is a stale split. */
/* ADDRESS: GOLDTL 0x004c9340 */
/* ADDRESS: GOLDDE 0x004b6b20 */
int cm_ExSetHE(char* cmd, char* result)
{
	char buf[0x100];
	char* p;

	if (result != 0) {
		result[0] = 2;
		result[1] = 4;
		*(int*) (result + 6) = 0;
	}
	p = he_StartHandlungSearch(1, 1, *(int*) (cmd + 0x10));
	if (p == 0) {
		sprintf(buf, "cm_ExSetHE(): He not found. id:%i name:%s",
		        *(int*) (cmd + 0x10), cmd + 0x3f);
		return 1;
	}
	*(HE_HDR14*) (p + 0x44) = *(HE_HDR14*) (cmd + 0x14);
	*(HE_HDR14*) (p + 0x52) = *(HE_HDR14*) (cmd + 0x22);
	*(HE_HDR14*) (p + 0x60) = *(HE_HDR14*) (cmd + 0x30);
	((HE_ACTION_RECORD*) p)->f_70 = *(signed char*) (cmd + 0x3e);
	memcpy(p + 0xac, (void*) &cm_IncomingPacketData, 0xa0);
	if (result != 0) {
		result[0] = 1;
		result[1] = 4;
		*(char**) (result + 6) = p;
	}
	return 0;
}
