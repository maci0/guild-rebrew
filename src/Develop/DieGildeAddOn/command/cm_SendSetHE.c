


#include <string.h>

typedef struct {
	short v[7];
} stamp14;
/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/client_table_names.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLD 0x004c4c60 */
/* ADDRESS: GOLDTL 0x004c5620 */
/* ADDRESS: GOLDDE 0x004b2fe0 */
int cm_SendSetHE(char mode, unsigned char* e)
{
	char buf[0x9c];

	buf[0] = 0x1d;
	*(int*) (buf + 0x10) = *(int*) (e + 4);
	*(stamp14*) (buf + 0x14) = *(stamp14*) (e + 0x44);
	*(stamp14*) (buf + 0x22) = *(stamp14*) (e + 0x52);
	*(stamp14*) (buf + 0x30) = *(stamp14*) (e + 0x60);
	buf[0x3e] = mode;
	strcpy(buf + 0x3f, he_ActionNames[*e]);
	cm_StageRawPacketPayload(0xa0, e + 0xac);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
