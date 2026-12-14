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
	int n;
	RT_POINT_NODE* last;
	RT_POINT_NODE* p;
	RT_POINT_NODE* point;

	n = 0;
	last = 0;
	for (p = head; p != 0; p = p->next) {
		last = p;
		n++;
	}
	if (head != 0 && n >= 8) {
		return 0;
	}
	point = m_alloc(0x40, str_rt_point);
	memset(point, 0, sizeof(*point));
	if (last != 0) {
		last->next = point;
	}
	point->prev = last;
	point->f4 = -1;
	return point;
}
