#include "Develop/Units/d3/d3_object_view_gold.h"
void __cdecl d3_TransformPoint(char* object, float* position, float* out);

/* ADDRESS: GOLD 0x00458b10 */
void __cdecl d3_TransformPointToView(char* object, D3_OBJECT_VIEW_GOLD* camera, float* position, float* out)
{
    float v[4];

    if ((((D3_OBJECT_VIEW_GOLD*) object)->f_210.u8 & 0x80) != 0 || camera == 0) {
        d3_TransformPoint(object, position, out);
        return;
    }
    d3_TransformPoint(object, position, v);
    v[0] -= camera->f_4c.f32;
    v[1] -= camera->f_50.f32;
    v[2] -= camera->f_54.f32;
    v[0] -= camera->f_78.f32;
    v[1] -= camera->f_7c.f32;
    v[2] -= camera->f_80.f32;
    out[0] = v[2] * camera->f_1ac + v[1] * camera->f_19c + v[0] * camera->f_18c;
    out[1] = v[2] * camera->f_1b0 + v[1] * camera->f_1a0 + v[0] * camera->f_190;
    out[2] = v[2] * camera->f_1b4 + v[1] * camera->f_1a4 + v[0] * camera->f_194;
}
