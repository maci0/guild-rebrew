/* SIZE 0x8 */
typedef struct Hit {
	char* object;
	float screenDistanceSquared;
} Hit;

/* SIZE 0x58 */
typedef struct Ctx {
	Hit hits[9];
	char* camera;
	int objectMask;
	float projectedCursorX;
	float projectedCursorY;
} Ctx;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"

/* ADDRESS: GOLDDETL 0x0043c040 */
/* ADDRESS: GOLDDE 0x00448630 */
char* d3_FindSceneObjectAtScreenPoint(float a, float b, int flags, int mask)
{
	float best;
	Ctx ctx;
	char* r = 0;
	unsigned int i;

	best = 1.0e10f;
	for (i = 0; i < 9; i++) {
		ctx.hits[i].screenDistanceSquared = 1.0e10f;
		ctx.hits[i].object = 0;
	}
	ctx.projectedCursorX = d3_ViewportCenterX - a;
	ctx.camera = d3_ActiveCamera;
	ctx.objectMask = mask;
	ctx.projectedCursorY = d3_ViewportCenterY - b;
	d3_VisitSceneObjects(d3_ActiveScene, 0, flags, d3_PickClosestObjectCallback, &ctx);
	for (i = 0; i < 9; i++) {
		if (ctx.hits[i].object != 0 && ctx.hits[i].screenDistanceSquared < best) {
			r = ctx.hits[i].object;
			best = ctx.hits[i].screenDistanceSquared;
		}
	}
	return r;
}
