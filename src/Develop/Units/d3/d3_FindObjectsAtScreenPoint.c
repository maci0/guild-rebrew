/* SIZE 0x8 */
#include "Develop/Units/d3/d3_object.h"
typedef struct Hit {
	char* object;
	float screenDistanceSquared;
} Hit;

/* SIZE 0x58 */
typedef struct Ctx {
	Hit hits[9];
	int camera;
	int objectMask;
	float projectedCursorX;
	float projectedCursorY;
} Ctx;

extern Ctx d3_ScreenPickContext;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);

Ctx* d3_FindObjectsAtScreenPoint(float a, float b, int flags, int mask, int cam)
{
	unsigned int i;

	for (i = 0; i < 9; i++) {
		d3_ScreenPickContext.hits[i].screenDistanceSquared = 1.0e10f;
		d3_ScreenPickContext.hits[i].object = 0;
	}
	d3_ScreenPickContext.camera = cam;
	d3_ScreenPickContext.objectMask = mask;
	d3_ScreenPickContext.projectedCursorX = d3_ViewportCenterX - a;
	d3_ScreenPickContext.projectedCursorY = d3_ViewportCenterY - b;
	d3_VisitSceneObjects(d3_ActiveScene, 0, flags, d3_PickClosestObjectCallback, &d3_ScreenPickContext);
	return &d3_ScreenPickContext;
}
