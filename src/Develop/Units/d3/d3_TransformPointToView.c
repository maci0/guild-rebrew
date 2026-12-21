#include "Develop/Units/d3/d3_object_view_gold.h"
void d3_TransformPoint(char* object, float* position, float* out);

/* ADDRESS: GOLD 0x00458b10 */
/* ADDRESS: GOLDDE 0x00458b20 */
void d3_TransformPointToView(char* object, D3_OBJECT_VIEW_GOLD* camera, float* position, float* out)
{
	float v[4];

	if ((((D3_OBJECT_VIEW_GOLD*) object)->f_210.u8 & 0x80) != 0 || camera == 0) {
		d3_TransformPoint(object, position, out);
		return;
	}
	d3_TransformPoint(object, position, v);
	v[0] -= camera->positionX.f32;
	v[1] -= camera->positionY.f32;
	v[2] -= camera->positionZ.f32;
	v[0] -= camera->positionOffsetX.f32;
	v[1] -= camera->positionOffsetY.f32;
	v[2] -= camera->positionOffsetZ.f32;
	out[0] = v[2] * camera->transformZX + v[1] * camera->transformYX + v[0] * camera->transformXX;
	out[1] = v[2] * camera->transformZY + v[1] * camera->transformYY + v[0] * camera->transformXY;
	out[2] = v[2] * camera->transformZZ + v[1] * camera->transformYZ + v[0] * camera->transformXZ;
}
