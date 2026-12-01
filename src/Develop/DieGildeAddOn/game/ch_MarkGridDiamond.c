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
extern int d3_ActiveScene;
extern int g_675320;
extern int g_675324;
extern int g_6b5c4c;
extern int g_6b5c50;

#if defined(REBREW_GOLD)
/* Gold404fd2..404fe3 select a 992-byte scene record, TL uses988. */
#define GRID_CONTEXT_POINTER_STRIDE 248
#define tp_ch_PathGrid ((char*)0xfd7c50)
#define d3_ActiveScene (*(int*)0x5fb5b0)
#define g_675320 (*(int*)0x5f12a8)
#define g_675324 (*(int*)0x5f12ac)
#define g_6b5c4c (*(int*)0x63107c)
#define g_6b5c50 (*(int*)0x631080)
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
	if (a - radius < g_675320) {
		g_675320 = a - radius;
	}
	if (a + radius > g_6b5c4c) {
		g_6b5c4c = a + radius + 1;
	}
	if (b - radius < g_675324) {
		g_675324 = b - radius;
	}
	if (b + radius > g_6b5c50) {
		g_6b5c50 = b + radius + 1;
	}
	return 1;
}
