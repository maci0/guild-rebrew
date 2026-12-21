#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_UnitAxisVectors[3];

void d3_SelectSceneContext(int, int);
void d3_TransformDirection(int, float*, float*);

/* ADDRESS: GOLDDETL 0x0057def0 */
/* ADDRESS: GOLDDE 0x0058fd90 */
void d3_ComputeObjectYawToTarget(float* out, int obj)
{
	float v[3];
	int save;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
	out[0] = 0;
	out[1] = 0;
	out[2] = 0;
	d3_TransformDirection(obj, d3_UnitAxisVectors, v);
	out[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, v);
	d3_SelectSceneContext(save, 1);
}
