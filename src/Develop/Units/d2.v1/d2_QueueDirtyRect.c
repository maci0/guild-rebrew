#include "Develop/DieGildeAddOn/game/game_data.h"
extern void * d2_DirtyRects;
/* ADDRESS: GOLD 0x00468fa0 */
void __cdecl d2_QueueDirtyRect(int x, int y, int w, int h, char* obj)
{
	int lim;
	int right;
	int bottom;
	int limy;
	int i;
	char* slot;
	char* base;

	if (*(int*) (obj + 0x190) == 0 || *(int*) (obj + 0x1a8) == 0) {
		return;
	}
	lim = d2_ClipRight;
	if (x > lim) {
		x = lim;
	}
	if (x & 1) {
		x--;
		w = (w + 2) & ~1;
	}
	limy = *(int*) 0x5fed60;
	bottom = y + h;
	if (bottom > limy) {
		h = limy - y;
	}
	right = x + w;
	if (right > lim) {
		w = lim - x;
	}
	if (y < *(int*) 0x6f045c) {
		y = *(int*) 0x6f045c;
	}
	if (x < d2_ClipLeft) {
		x = d2_ClipLeft;
	}
	if (w < 0) {
		w = 1;
	}
	if (h < 0) {
		h = 1;
	}
	base = *(char**) &d2_DirtyRects;
	slot = base;
	i = 0;
	while (*(int*) (slot + 8) != 0) {
		if (i >= 0x300) {
			return;
		}
		slot += 0x14;
		i++;
	}
	if (i >= 0x300) {
		return;
	}
	*(int*) (base + i * 0x14) = x;
	*(int*) (*(char**) &d2_DirtyRects + i * 0x14 + 4) = y;
	*(int*) (*(char**) &d2_DirtyRects + i * 0x14 + 0xc) = w;
	*(int*) (*(char**) &d2_DirtyRects + i * 0x14 + 0x10) = h;
	*(int*) (*(char**) &d2_DirtyRects + i * 0x14 + 8) = (int) obj;
}
