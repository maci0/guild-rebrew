#include <string.h>

typedef struct RT_POINT_NODE RT_POINT_NODE;
struct RT_POINT_NODE {
	int f0;
	int f4;
	char pad8[0x30];
	RT_POINT_NODE* prev;
	RT_POINT_NODE* next;
};
/* SIZE 0x40 */

extern char str_rt_point[9];

#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x004bd950 */
/* ADDRESS: GOLDTL 0x004be1f0 */
/* ADDRESS: GOLDDE 0x004abd70 */
RT_POINT_NODE* rt_AllocRoutePoint(RT_POINT_NODE* head)
{
	int routePointCount;
	RT_POINT_NODE* lastPoint;
	RT_POINT_NODE* currentPoint;
	RT_POINT_NODE* newPoint;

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
	newPoint->f4 = -1;
	return newPoint;
}
