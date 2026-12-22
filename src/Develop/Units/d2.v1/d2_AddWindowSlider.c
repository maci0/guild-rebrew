extern char str_Too_many_objects_on_window[28];
typedef struct D2_SLIDER_WIN {
	char pad0[0x4];
	short x;
	short y;
	char pad8[0x1c - 0x8];
	short count;
	char pad1e[0x248 - 0x1e];
	int base;
	char pad24c[0x280 - 0x24c];
	int active;
	char pad284[0x3c4 - 0x284];
} D2_SLIDER_WIN;

void ReportClientMessage(const char* msg);
int d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags);
void d2_AddWindowChild(int child, int win_id);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#else
extern char d2_Windows[];
#endif
/* ADDRESS: GOLD 0x0046a950 */
/* ADDRESS: GOLDDE 0x0046a960 */
int d2_AddWindowValueGauge(
	int x,
	int y,
	int barLength,
	int value,
	int maxValue,
	int resourceId,
	int flags,
	int windowId
)
{
	D2_SLIDER_WIN* win;
	int id;

	if (windowId < 0 || windowId > 0x60) {
		return -1;
	}
	win = &((D2_SLIDER_WIN*) d2_Windows)[windowId];
	if (win->active == 0) {
		return -1;
	}
	if (win->count >= 0x180) {
		ReportClientMessage(str_Too_many_objects_on_window);
		return -1;
	}
	id = d2_CreateValueGauge(win->x + x, win->y - win->base + y, barLength, value, maxValue, resourceId, flags);
	d2_AddWindowChild(id, windowId);
	return id;
}
