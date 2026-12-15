#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <string.h>
void* rt_CloneRoutePoints(void*);

/* ADDRESS: GOLDTL 0x004cdda0 */
/* ADDRESS: GOLDDE 0x004bb580 */
int cm_ExSetEntityRoute(char* command, unsigned char* response, unsigned char* unused)
{
	char buf[0x240];
	OBJECT_INSTANCE* p;
	char* prev = 0;
	char* node;
	int n;
	int i;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	p = gm_FindRecordById(*(int*) (command + 0x10));
	if (p == 0) {
		return -1;
	}
	if (p->route_points.s32 != 0) {
		rt_FreeRoutePoints(p->route_points.vp);
		p->route_points.s32 = 0;
	}
	n = *(int*) (command + 0x14);
	memcpy(buf, cm_IncomingPacketData, n * 64);
	node = buf;

	for (i = 0; i < n; i++) {
		*(char**) (node + 0x38) = prev;
		*(char**) (node + 0x3c) = node + 0x40;
		prev = node;
		node += 0x40;
	}
	*(int*) (buf + i * 0x40 - 4) = 0;
	p->route_points.vp = rt_CloneRoutePoints(buf);
	if (response != 0) {
		response[0] = 1;
	}
	return 0;
}
