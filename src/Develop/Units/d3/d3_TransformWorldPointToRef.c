

#include "Develop/Units/d3/client_scene_transform.h"

#include "Develop/Units/d3/d3_object_view_tl.h"
void __cdecl d3_TransformWorldPointToRef(char* node, D3_OBJECT_VIEW_TL* ref, float* point, float* out)
{
	float t[4];

	if ((node[0x214] & 0x20) == 0 && ref != 0) {
		d3_TransformToObjectSpace(node, point, t);
		t[0] -= ref->f_4c.f32;
		t[1] -= ref->f_50.f32;
		t[2] -= ref->f_54.f32;
		t[0] -= ref->f_78.f32;
		t[1] -= ref->f_7c.f32;
		t[2] -= ref->f_80.f32;
		out[0] = t[0] * ref->f_18c + t[1] * ref->f_19c + t[2] * ref->f_1ac;
		out[1] = t[0] * ref->f_190 + t[1] * ref->f_1a0 + t[2] * ref->f_1b0;
		out[2] = t[0] * ref->f_194 + t[1] * ref->f_1a4 + t[2] * ref->f_1b4;
	} else {
		d3_TransformToObjectSpace(node, point, out);
	}
}
