#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdlib.h>

/* SIZE 0x1c */
typedef struct {
	int v;
	int pad[6];
} Cell;

typedef struct {
	char pad0[0x20];
	int n;
	Cell* cells;
} Grid;

extern char tp_ch_PathGrid[];
extern int ch_DirtyGridMinX;
extern int ch_DirtyGridMinY;
extern int ch_DirtyGridMaxX;
extern int ch_DirtyGridMaxY;

#if defined(REBREW_GOLD)
/* Gold404fd2..404fe3 select a 992-byte scene record, TL uses988. */
#define GRID_CONTEXT_POINTER_STRIDE 248
#define ch_DirtyGridMinX (*(int*)0x5f12a8)
#define ch_DirtyGridMinY (*(int*)0x5f12ac)
#define ch_DirtyGridMaxX (*(int*)0x63107c)
#define ch_DirtyGridMaxY (*(int*)0x631080)
#else
#define GRID_CONTEXT_POINTER_STRIDE 247
#endif


/* ADDRESS: GOLDTL 0x00405a50 */
/* ADDRESS: GOLDDE 0x00404cf0 */
int __cdecl ch_MarkGridDiamond(int a, int b, int id, int value, int radius)
{
	Grid* g;
	int r = 0;
	int row;
	int rowend;
	int col;
	int colend;
	int dy;
	int w;

	g = ((Grid**) tp_ch_PathGrid)[(id & 0xff) * GRID_CONTEXT_POINTER_STRIDE];
	if (((Grid**) tp_ch_PathGrid)[0] != g && *(Grid**) (d3_ActiveScene + 0xb0) != g) {
		return 0;
	}
	if (g == 0) {
		return 0;
	}
	for (; r < g->n; r++) {
		if (r >= radius) {
			break;
		}
		rowend = g->n - 2 < b + r ? g->n - 2 : b + r;
		row = b - r < 1 ? 1 : b - r;
		for (; row <= rowend; row++) {
			dy = abs(b - row);
			w = r - dy;
			colend = g->n - 2 < a + w ? g->n - 2 : a + w;
			col = a - w;
			if (col < 1) {
				col = 1;
			}
			for (; col <= colend; col++) {
				if (row >= 1 && row < g->n - 1 && col >= 1 && col < g->n - 1) {
					g->cells[g->n * row + col].v = value;
				}
			}
		}
	}
	if (a - radius < ch_DirtyGridMinX) {
		ch_DirtyGridMinX = a - radius;
	}
	if (a + radius > ch_DirtyGridMaxX) {
		ch_DirtyGridMaxX = a + radius + 1;
	}
	if (b - radius < ch_DirtyGridMinY) {
		ch_DirtyGridMinY = b - radius;
	}
	if (b + radius > ch_DirtyGridMaxY) {
		ch_DirtyGridMaxY = b + radius + 1;
	}
	return 1;
}
