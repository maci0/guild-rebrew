/* clang-format off */
#include "Develop/Units/d2.v1/d2_route_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char g_86834c[];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_radio_slot.h"
/* clang-format on */
extern char* tp_ch_PathGrid;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

typedef struct MapPos {
	int f0;
	int f4;
	int col;
	int row;
	float x;
	float y;
} MapPos;

char* gm_SearchTable67(unsigned int);
void d3_TransformPoint(char*, float*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
int d2_AddElementToWindow(int, int, int, int);
int d2_CreateRadioGroup(int, ...);

/* ADDRESS: GOLDTL 0x004be3d0 */
/* ADDRESS: GOLDDETL 0x004abf50 */
/* ADDRESS: GOLDDE 0x004bdb30 */
int d2_AddRoutePointMarker(int* town, char* building, char* routeHead, char* point)
{
	float out[4];
	MapPos p;
	char* rec;
	char* obj;
	int idx;
	int a;
	int b;
	int v;
	int n;
	char* map;

	idx = gm_ActiveTownIndex;
	idx = (idx << 6) - idx;
	map = tp_ch_PathGrid;
	rec = point;
	idx = idx * 12;
	a = *(int*) ((int) &g_86834c + idx);
	b = *(int*) (((int) &g_86834c + 0x4) + idx);
	obj = gm_SearchTable67(*(unsigned int*) (rec + 4));
	if (obj == 0) {
		return -1;
	}
	obj = *(char**) (obj + 0x61);
	d3_TransformPoint(obj, (float*) (obj + 0x4c), out);
	/* The native fourth argument slot also holds the height output. */
	if (!d3sm_3D2SuperMap(map, out, &p.col, &p.row, (float*) &point)) {
		return -1;
	}
	d2_ProjectMapCoordToScreen((char*) &p, a, b);
	v = d2_FindLinkedRecordIndex(routeHead, rec) + 0x7bb;
	v = d2_AddElementToWindow((int) p.x - 0x20, (int) p.y - 0x20, v, town[2]);
	n = d2_RouteRadioSlotCount;
	d2_RadioSlots[n].id = v;
#if defined(REBREW_GOLD)
	d2_Controls[v].dirty = 1;
#else
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[v].value_058)) = 1;
#endif
	if (d2_RouteRadioGroupId == -1) {
		d2_RouteRadioGroupId = d2_CreateRadioGroup(1, d2_RadioSlots[d2_RouteRadioSlotCount].id);
	}
	else {
		d2_AddToRadioGroup(d2_RouteRadioGroupId, d2_RadioSlots[d2_RouteRadioSlotCount].id);
	}
	n = d2_RouteRadioSlotCount;
	d2_RadioSlots[n].b = (int) rec;
	v = d2_RadioSlots[n].id;
	d2_RouteRadioSlotCount++;
	return v;
}
