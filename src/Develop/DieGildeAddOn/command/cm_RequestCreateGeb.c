#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <stdio.h>

typedef struct {
	float v[4];
} FLOAT4_PACK;
/* SIZE 0x10 */

typedef struct {
	float v[3];
} FLOAT3_PACK;
/* SIZE 0xc */

extern char str_cm_RequestCreateGeb_pos[40];

/* ADDRESS: GOLDDETL 0x004b3e60 */
/* ADDRESS: GOLD 0x004c5ae0 */
/* ADDRESS: GOLDTL 0x004c65a0 */
/* ADDRESS: GOLDDE 0x004c5ae0 */
int cm_RequestCreateGeb(int entity_id, int building_kind, float* position, FLOAT3_PACK* rotation)
{
	char packet[0x19c];

	packet[0] = cmdt_CREATE_GEB;
	if (building_kind == 0) {
		return -1;
	}
	*(int*) (packet + 0x10) = entity_id;
	packet[0x18] = building_kind;
	*(FLOAT4_PACK*) (packet + 0x19) = *(FLOAT4_PACK*) position;
	*(FLOAT3_PACK*) (packet + 0x29) = *rotation;
	sprintf(packet + 0x9c, str_cm_RequestCreateGeb_pos, position[0], position[1], position[2]);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}
