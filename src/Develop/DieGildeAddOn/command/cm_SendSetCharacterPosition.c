#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* Position components read as floats by ch_SetPosition on the receive side. */
typedef struct CM_CHARACTER_POSITION_VEC3 {
	float x;
	float y;
	float z;
} CM_CHARACTER_POSITION_VEC3;
/* SIZE 0xc */

/* ADDRESS: GOLDTL 0x004c5cb0 */
void cm_SendSetCharacterPosition(
	int entityId,
	CM_CHARACTER_POSITION_VEC3* firstPosition,
	CM_CHARACTER_POSITION_VEC3* secondPosition
)
{
	char buf[0x9c];

	buf[0] = 0x32;
	*(int*) (buf + 0x10) = entityId;
	if (firstPosition != 0) {
		*(CM_CHARACTER_POSITION_VEC3*) (buf + 0x14) = *firstPosition;
	}
	if (secondPosition != 0) {
		*(CM_CHARACTER_POSITION_VEC3*) (buf + 0x24) = *secondPosition;
	}
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
