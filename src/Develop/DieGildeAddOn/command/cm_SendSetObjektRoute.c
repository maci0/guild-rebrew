#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/route_point.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c62a0 */
/* ADDRESS: GOLDTL 0x004c6e20 */
/* ADDRESS: GOLDDETL 0x004b4620 */
/* ADDRESS: GOLDDE 0x004c62a0 */
void cm_SendSetObjektRoute(char* record, char* head)
{
	char buf[0x9c];
	char items[0x200];
	int count;
	int i;
	ROUTING_NODE* point;
	char* dst;
	ROUTING_NODE* point_to_copy;

	point = (ROUTING_NODE*) head;
	count = rt_CountRoutePoints((char*) point);
	buf[0] = 0x68;
	*(int*) (buf + 0x10) = *(int*) (record + 2);
	*(int*) (buf + 0x14) = count;
	if (count > 0) {
		dst = items;
		for (i = count; i > 0; i--) {
			point_to_copy = point;
			point = point->next;
			memcpy(dst, point_to_copy, sizeof(*point_to_copy));
			dst += sizeof(*point_to_copy);
		}
	}
	cm_StageRawPacketPayload((count << 6), items);
	cm_EnqueueClientPacket(buf);
}
