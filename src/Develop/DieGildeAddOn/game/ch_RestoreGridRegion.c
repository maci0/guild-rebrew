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
extern int ch_GridBackupLayerA[];
extern int ch_GridBackupLayerB[];
extern int ch_DirtyGridMinX;
extern int ch_DirtyGridMinY;
extern int ch_DirtyGridMaxX;
extern int ch_DirtyGridMaxY;

/* ADDRESS: GOLDDE 0x00404c00 */
void __cdecl ch_RestoreGridRegion(Grid* m)
{
	int* dst;
	int i;
	int j;

	if ((*(Grid**)tp_ch_PathGrid) == m) {
		dst = ch_GridBackupLayerA;
	} else if (*(Grid**) (((char*)d3_ActiveScene) + 0xb0) == m) {
		dst = ch_GridBackupLayerB;
	} else {
		return;
	}
	ch_DirtyGridMinX = ch_DirtyGridMinX < 0 ? 0 : ch_DirtyGridMinX;
	if (m->n < ch_DirtyGridMaxX) {
		ch_DirtyGridMaxX = m->n;
	}
	ch_DirtyGridMinY = ch_DirtyGridMinY < 0 ? 0 : ch_DirtyGridMinY;
	if (m->n < ch_DirtyGridMaxY) {
		ch_DirtyGridMaxY = m->n;
	}
	for (i = ch_DirtyGridMinX; i < ch_DirtyGridMaxX; i++) {
		for (j = ch_DirtyGridMinY; j < ch_DirtyGridMaxY; j++) {
			m->cells[m->n * j + i].v = dst[m->n * j + i];
		}
	}
	ch_DirtyGridMinX = m->n;
	ch_DirtyGridMaxX = 0;
	ch_DirtyGridMinY = m->n;
	ch_DirtyGridMaxY = 0;
}
