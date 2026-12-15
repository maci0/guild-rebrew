#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
void d3_TransformWorldPointToRef(char* node, D3_OBJECT_VIEW_TL* ref, float* point, float* out)
{
	float t[4];

	if ((node[0x214] & 0x20) == 0 && ref != 0) {
		d3_TransformToObjectSpace(node, point, t);
		t[0] -= ref->positionX.f32;
		t[1] -= ref->positionY.f32;
		t[2] -= ref->positionZ.f32;
		t[0] -= ref->positionOffsetX.f32;
		t[1] -= ref->positionOffsetY.f32;
		t[2] -= ref->positionOffsetZ.f32;
		out[0] = t[0] * ref->transformXX + t[1] * ref->transformYX + t[2] * ref->transformZX;
		out[1] = t[0] * ref->transformXY + t[1] * ref->transformYY + t[2] * ref->transformZY;
		out[2] = t[0] * ref->transformXZ + t[1] * ref->transformYZ + t[2] * ref->transformZZ;
	}
	else {
		d3_TransformToObjectSpace(node, point, out);
	}
}
