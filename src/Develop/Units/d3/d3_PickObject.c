/* SIZE 0x8 */
#include "Develop/Units/d3/d3_object.h"
typedef struct Hit {
	char* e;
	float d;
} Hit;

/* SIZE 0x58 */
typedef struct Ctx {
	Hit hits[9];
	int cam;
	int mask;
	float x;
	float y;
} Ctx;

extern char d3_QuadViewEnabled;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);

char* d3_PickObject(int cam, float a, float b, int flags)
{
	float best;
	Ctx ctx;
	char* r = 0;
	unsigned int i;

	best = 1.0e10f;
	for (i = 0; i < 9; i++) {
		ctx.hits[i].d = 1.0e10f;
		ctx.hits[i].e = 0;
	}
	ctx.mask = 0;
	ctx.cam = cam;
	if (d3_QuadViewEnabled != 0) {
		ctx.x = (d3_ViewportRight - d3_ViewportLeft) * 0.5f - a;
		ctx.y = (d3_ViewportBottom - d3_ViewportTop) * 0.5f - b;
	}
	else {
		ctx.x = d3_ViewportCenterX - a;
		ctx.y = d3_ViewportCenterY - b;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, flags, d3_PickClosestObjectCallback, &ctx);
	for (i = 0; i < 9; i++) {
		if (ctx.hits[i].e != 0 && ctx.hits[i].d < best) {
			r = ctx.hits[i].e;
			best = ctx.hits[i].d;
		}
	}
	return r;
}
