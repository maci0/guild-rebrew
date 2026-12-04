// SIZE 0x1c
#include "Develop/DieGildeAddOn/game/game_data.h"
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
extern int g_14d1f40[];
extern int g_1511f40[];
extern int g_675320;
extern int g_675324;
extern int g_6b5c4c;
extern int g_6b5c50;

/* ADDRESS: GOLDDE 0x00404c00 */
void __cdecl ch_RestoreGridRegion(Grid* m)
{
	int* dst;
	int i;
	int j;

	if ((*(Grid**)tp_ch_PathGrid) == m) {
		dst = g_14d1f40;
	} else if (*(Grid**) (((char*)d3_ActiveScene) + 0xb0) == m) {
		dst = g_1511f40;
	} else {
		return;
	}
	g_675320 = g_675320 < 0 ? 0 : g_675320;
	if (m->n < g_6b5c4c) {
		g_6b5c4c = m->n;
	}
	g_675324 = g_675324 < 0 ? 0 : g_675324;
	if (m->n < g_6b5c50) {
		g_6b5c50 = m->n;
	}
	for (i = g_675320; i < g_6b5c4c; i++) {
		for (j = g_675324; j < g_6b5c50; j++) {
			m->cells[m->n * j + i].v = dst[m->n * j + i];
		}
	}
	g_675320 = m->n;
	g_6b5c4c = 0;
	g_675324 = m->n;
	g_6b5c50 = 0;
}
