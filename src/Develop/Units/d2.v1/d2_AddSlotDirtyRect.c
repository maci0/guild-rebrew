#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int dd_FlipParity;
extern int g_6ed9a4[];
extern void* g_6ed994[];

void d2_AddDirtyRect(int x, int y, int w, int h)
{
	int slot;
	int n;
	int* table;
	char* rec;
	int right;
	int bottom;
	int ww;
	int hh;

	slot = dd_FlipParity;
	n = g_6ed9a4[slot];
	if (n >= 0x300) {
		return;
	}
	if (x > d2_ClipRight) {
		x = d2_ClipRight;
	}
	if (x & 1) {
		x--;
		ww = (w + 2) & ~1;
	}
	else {
		ww = w;
	}
	bottom = y + h;
	right = x + ww;
	if (bottom > d2_ClipBottom) {
		hh = d2_ClipBottom - y;
	}
	else {
		hh = h;
	}
	if (right > d2_ClipRight) {
		ww = d2_ClipRight - x;
	}
	if (y < d2_ClipTop) {
		y = d2_ClipTop;
	}
	if (x < d2_ClipLeft) {
		x = d2_ClipLeft;
	}
	if (ww <= 0 || hh <= 0) {
		return;
	}
	if (y > d2_DirtyMaxY) {
		if (y + hh < d2_DirtyMinY) {
			if (x > d2_DirtyMaxX) {
				if (x + ww < d2_DirtyMinX) {
					return;
				}
			}
		}
	}
	table = (int*) &g_6ed994[slot];
	n = n << 4;
	rec = (char*) (*table);
	*(int*) (rec + n) = x;
	rec = (char*) (*table);
	*(int*) (rec + n + 4) = y;
	rec = (char*) (*table);
	*(int*) (rec + n + 8) = ww;
	rec = (char*) (*table);
	*(int*) (rec + n + 0xc) = hh;
	g_6ed9a4[slot]++;
}
