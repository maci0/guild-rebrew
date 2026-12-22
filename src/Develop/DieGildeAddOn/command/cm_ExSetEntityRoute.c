#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/route_point.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x004cdda0 */
/* ADDRESS: GOLDDETL 0x004bb580 */
/* ADDRESS: GOLDDE 0x004cd220 */
/* ADDRESS: GOLD 0x004cd220 */
int cm_ExSetEntityRoute(char* command, unsigned char* response, unsigned char* unused)
{
	char route_buffer[0x240];
	OBJECT_INSTANCE* object_record;
	ROUTING_NODE* previous_point = 0;
	ROUTING_NODE* route_point;
	int route_point_count;
	int route_point_index;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	object_record = gm_FindRecordById(*(int*) (command + 0x10));
	if (object_record == 0) {
		return -1;
	}
	if (object_record->route_points.s32 != 0) {
		rt_FreeRoutePoints(object_record->route_points.vp);
		object_record->route_points.s32 = 0;
	}
	route_point_count = *(int*) (command + 0x14);
	memcpy(route_buffer, cm_IncomingPacketData, route_point_count * sizeof(*route_point));
	route_point = (ROUTING_NODE*) route_buffer;

	for (route_point_index = 0; route_point_index < route_point_count; route_point_index++) {
		route_point->prev = previous_point;
		route_point->next = route_point + 1;
		previous_point = route_point;
		route_point++;
	}
	*(int*) (route_buffer + route_point_index * sizeof(*route_point) - 4) = 0;
	object_record->route_points.vp = rt_CloneRoutePoints((ROUTING_NODE*) route_buffer);
	if (response != 0) {
		response[0] = 1;
	}
	return 0;
}
