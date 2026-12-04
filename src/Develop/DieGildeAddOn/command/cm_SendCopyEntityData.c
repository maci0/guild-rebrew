


#include "Develop/DieGildeAddOn/command/command_ids.h"
void cm_StageRawPacketPayload(int, int);
int cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2ef0 */
void cm_SendCopyEntityData(int packet)
{
	char buf[0x9c];
	int i;
	int* cursor;

	buf[0] = cmdt_SET_HE;
	cursor = (int*) (packet + 0x38);
	for (i = 8; i != 0; i--) {
		if (*cursor == 0) {
			*cursor = -1;
		}
		cursor++;
	}
	cm_StageRawPacketPayload(0xf8, packet);
	cm_EnqueueClientPacket(buf);
}
