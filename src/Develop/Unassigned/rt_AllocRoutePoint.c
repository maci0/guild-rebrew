#include "Develop/DieGildeAddOn/game/route_point.h"

#include <string.h>

extern char str_rt_point[9];

#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x004bd950 */
/* ADDRESS: GOLDTL 0x004be1f0 */
/* ADDRESS: GOLDDETL 0x004abd70 */
/* ADDRESS: GOLDDE 0x004bd950 */
ROUTING_NODE* rt_AllocRoutePoint(ROUTING_NODE* head)
{
	int routePointCount;
	ROUTING_NODE* lastPoint;
	ROUTING_NODE* currentPoint;
	ROUTING_NODE* newPoint;

	routePointCount = 0;
	lastPoint = 0;
	for (currentPoint = head; currentPoint != 0; currentPoint = currentPoint->next) {
		lastPoint = currentPoint;
		routePointCount++;
	}
	if (head != 0 && routePointCount >= 8) {
		return 0;
	}
	newPoint = m_alloc(0x40, str_rt_point);
	memset(newPoint, 0, sizeof(*newPoint));
	if (lastPoint != 0) {
		lastPoint->next = newPoint;
	}
	newPoint->prev = lastPoint;
	newPoint->target_table_id = -1;
	return newPoint;
}
