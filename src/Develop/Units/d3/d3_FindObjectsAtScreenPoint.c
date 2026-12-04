// SIZE 0x8
#include "Develop/Units/d3/d3_object.h"
typedef struct Hit {
	char* e;
	float d;
} Hit;

// SIZE 0x58
typedef struct Ctx {
	Hit hits[9];
	int cam;
	int mask;
	float x;
	float y;
} Ctx;

extern Ctx d3_ScreenPickContext;
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl d3_VisitSceneObjects(int, int, int, void*, void*);

Ctx* __cdecl d3_FindObjectsAtScreenPoint(float a, float b, int flags, int mask, int cam)
{
	unsigned int i;

	for (i = 0; i < 9; i++) {
		d3_ScreenPickContext.hits[i].d = 1.0e10f;
		d3_ScreenPickContext.hits[i].e = 0;
	}
	d3_ScreenPickContext.cam = cam;
	d3_ScreenPickContext.mask = mask;
	d3_ScreenPickContext.x = d3_ViewportCenterX - a;
	d3_ScreenPickContext.y = d3_ViewportCenterY - b;
	d3_VisitSceneObjects(d3_ActiveScene, 0, flags, d3_PickClosestObjectCallback, &d3_ScreenPickContext);
	return &d3_ScreenPickContext;
}
