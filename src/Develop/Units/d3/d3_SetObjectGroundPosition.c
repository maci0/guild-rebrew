void d3_SetNodePosition(char*, float*);
#include "Develop/Units/d3/d3_object.h"
void d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDDETL 0x0057e010 */
/* ADDRESS: GOLDDE 0x0058feb0 */
void d3_SetObjectGroundPosition(char* obj, float* pos)
{
	float v[4];

	d3_SetNodePosition(obj, pos);
	d3_AlignObjectToTerrain(obj, 1, 0);
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (v[1] < pos[1]) {
		d3_SetNodePosition(obj, pos);
	}
}
