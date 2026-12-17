/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#else
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
#endif

/* ADDRESS: GOLDTL 0x004132a0 */
void d3_ScreenRayToHeight(float x, float y, float y0, float y1, float* out)
{
	float v[4];
	float m[16];
	float dx;
	float dy;
	float t;

#if defined(REBREW_GOLD)
	d3_TransposeMatrix4x4((int*) ((d3_ActiveCamera) + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) ((d3_ActiveCamera) + 0x18c));
#endif
	v[0] = x - d3_ViewportCenterX;
	v[1] = -(y - d3_ViewportCenterY);
	v[2] = d3_ProjectionDist;
	d3_NormalizeVector(v);
	dx = m[8] * v[2] + m[4] * v[1] + m[0] * v[0];
	dy = m[9] * v[2] + m[5] * v[1] + m[1] * v[0];
	v[2] = m[10] * v[2] + m[6] * v[1] + m[2] * v[0];
	t = (y1 - y0) / dy;
	out[0] = t * dx;
	out[1] = t * dy;
	out[2] = t * v[2];
}
