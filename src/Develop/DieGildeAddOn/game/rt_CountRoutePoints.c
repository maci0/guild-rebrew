#include "Develop/DieGildeAddOn/game/route_point.h"
/* ADDRESS: GOLDTL 0x004be340 */
/* ADDRESS: GOLDDETL 0x004abec0 */
int rt_CountRoutePoints(char* head)
{
	ROUTING_NODE* point = (ROUTING_NODE*) head;
	int count;

	count = 0;
	while (point != 0) {
		point = point->next;
		count++;
	}
	return count;
}
