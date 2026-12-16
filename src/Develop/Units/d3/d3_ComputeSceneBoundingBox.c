#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);

void d3_ComputeSceneBoundingBox(float* mn, float* mx)
{
	float bb[8];

	bb[0] = 1.0e10f;
	bb[1] = 1.0e10f;
	bb[2] = 1.0e10f;
	bb[4] = -1.0e10f;
	bb[5] = -1.0e10f;
	bb[6] = -1.0e10f;
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3_AccumulateObjectBounds, bb);
	mn[0] = bb[0];
	mn[1] = bb[1];
	mn[2] = bb[2];
	mx[0] = bb[4];
	mx[1] = bb[5];
	mx[2] = bb[6];
}
