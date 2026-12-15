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

/* ADDRESS: GOLDDE 0x004b3e60 */
/* ADDRESS: GOLD 0x004c5ae0 */
/* ADDRESS: GOLDTL 0x004c65a0 */
int cm_RequestCreateGeb(int a, int b, float* v, FLOAT3_PACK* w)
{
	char buf[0x19c];

	buf[0] = cmdt_CREATE_GEB;
	if (b == 0) {
		return -1;
	}
	*(int*) (buf + 0x10) = a;
	buf[0x18] = b;
	*(FLOAT4_PACK*) (buf + 0x19) = *(FLOAT4_PACK*) v;
	*(FLOAT3_PACK*) (buf + 0x29) = *w;
	sprintf(buf + 0x9c, str_cm_RequestCreateGeb_pos, v[0], v[1], v[2]);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
