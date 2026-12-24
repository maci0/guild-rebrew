#if defined(REBREW_GOLD)
extern int d2_ClipRight;
extern int d2_ClipBottom;
extern int g_63120c;
extern int g_6ed9a4[];
extern int g_6f0458;
extern int g_6f045c;
extern int g_fb9060;
extern int g_fb9064;
extern int g_fb9068;
extern int g_fb906c;
typedef struct DirtyRectGold {
	int x;
	int y;
	int w;
	int h;
} DirtyRectGold;
extern DirtyRectGold* g_6ed994[];
/* ADDRESS: GOLD 0x00468ea0 */
/* ADDRESS: GOLDDE 0x00468eb0 */
void d2_AddDirtyRect(int x, int y, int w, int h)
{
	int idx;
	int i;
	int hh;
	int bottom;
	int right;

	idx = g_63120c;
	i = g_6ed9a4[idx];
	if (i < 0x300) {
		if (x > d2_ClipRight) {
			x = d2_ClipRight;
		}
		if (x & 1) {
			x--;
			w = (w + 2) & ~1;
		}
		bottom = y + h;
		if (bottom > d2_ClipBottom) {
			hh = d2_ClipBottom - y;
		}
		else {
			hh = h;
		}
		right = x + w;
		if (right > d2_ClipRight) {
			w = d2_ClipRight - x;
		}
		if (y < g_6f045c) {
			y = g_6f045c;
		}
		if (x < g_6f0458) {
			x = g_6f0458;
		}
		if (w > 0 && hh > 0 && (y <= g_fb9064 || y + hh >= g_fb906c || x <= g_fb9060 || x + w >= g_fb9068)) {
			g_6ed994[idx][i].x = x;
			g_6ed994[idx][i].y = y;
			g_6ed994[idx][i].w = w;
			g_6ed994[idx][i].h = hh;
			g_6ed9a4[idx]++;
		}
	}
}

#else
#include "d2_capacity.h"
typedef struct DirtyRect {
	int x;
	int y;
	void* owner;
	int w;
	int h;
} DirtyRect;
/* SIZE 0x14 */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern DirtyRect* d2_DirtyRects;

/* ADDRESS: GOLDTL 0x00465ff0 */
/* ADDRESS: GOLDDETL 0x00459c10 */
void d2_AddDirtyRect(int x, int y, int w, int h, char* owner)
{
	int i;

	if (*(int*) (owner + 0x190) == 0 || owner + 0x1ac == 0) {
		return;
	}
	if (x > d2_ClipRight) {
		x = d2_ClipRight;
	}
	if (x & 1) {
		x--;
		w = (w + 2) & ~1;
	}
	if (y + h > d2_ClipBottom) {
		h = d2_ClipBottom - y;
	}
	if (x + w > d2_ClipRight) {
		w = d2_ClipRight - x;
	}
	if (y < d2_ClipTop) {
		y = d2_ClipTop;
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
	for (i = 0; d2_DirtyRects[i].owner != 0 && i < d2_ELEMENT_CAPACITY; i++) {
	}
	if (i < d2_ELEMENT_CAPACITY) {
		d2_DirtyRects[i].x = x;
		d2_DirtyRects[i].y = y;
		d2_DirtyRects[i].w = w;
		d2_DirtyRects[i].h = h;
		d2_DirtyRects[i].owner = owner;
	}
}
#endif
