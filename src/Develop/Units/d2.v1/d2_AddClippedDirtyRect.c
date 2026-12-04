typedef struct ClipRect {
	int x;
	int y;
	int w;
	int h;
} ClipRect;
// SIZE 0x10

#include "Develop/DieGildeAddOn/game/game_data.h"
extern ClipRect* d2_DirtyRectBuffers[2];
extern int d2_DirtyRectCounts[2];

/* ADDRESS: GOLDTL 0x004660f0 */
void __cdecl d2_AddClippedDirtyRect(int x, int y, int w, int h)
{
	int i;
	int n;

	if (x & 1) {
		x--;
		w = (w + 2) & ~1;
	}
	if (y + h > d2_ClipBottom) {
		h = d2_ClipBottom - y;
	}
	if (y < d2_ClipTop) {
		h += y - d2_ClipTop;
		y = d2_ClipTop;
	}
	for (i = 0; i < 2; i++) {
		n = d2_DirtyRectCounts[i];
		d2_DirtyRectBuffers[i][n].x = x;
		d2_DirtyRectBuffers[i][n].y = y;
		d2_DirtyRectBuffers[i][n].w = w;
		d2_DirtyRectBuffers[i][n].h = h;
		d2_DirtyRectCounts[i]++;
	}
}
