/* clang-format off */
#include <math.h>
/* clang-format on */

#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#define MINV(a, b) ((b) < (a) ? (b) : (a))

/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern float d3_UnitAxisVectors[3];

float* __stdcall D3DXMatrixTranspose(float*, const float*);
void d3_TransformPoint(char*, char*, float*);
void d3_FreeObjectAnimation(char* cam);
void d3_AnimateObjectTransform(char* cam, float* a, float* b, int d, int e);

/* ADDRESS: GOLDDETL 0x00515f10 */
/* ADDRESS: GOLDDE 0x00527e90 */
void d3_AnimateCameraToObject(char* entity)
{
	float lo;
	float hi;
	float w[4];
	float r[4];
	float t[3];
	float p[4];
	float m[16];
	float offsetX;
	float offsetY;
	float offsetZ;
	float dir[4];
	float dy;
	float h;
	float dx;
	float dz;
	float len;
	float n;
	char* cam;

	d3_GetObjectVerticalBounds(entity, &lo, &hi);
#if defined(REBREW_GOLD)
	d3_TransposeMatrix4x4((int*) (d3_ActiveCamera + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));
#endif
	offsetX = d3_UnitAxisVectors[0] * -600.0f;
	offsetY = d3_UnitAxisVectors[1] * -600.0f;
	offsetZ = d3_UnitAxisVectors[2] * -600.0f;
	r[0] = m[8] * offsetZ + m[4] * offsetY + m[0] * offsetX;
	r[1] = m[9] * offsetZ + m[5] * offsetY + m[1] * offsetX;
	r[2] = m[10] * offsetZ + m[6] * offsetY + m[2] * offsetX;
	d3_TransformPoint(entity, entity + 0x4c, p);
	w[0] = p[0] + r[0];
	w[1] = p[1] + r[1];
	w[2] = p[2] + r[2];
	h = d3_SampleAverageTerrainHeight(w);
	w[1] = h + ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight);
	dir[1] = w[1] - p[1];
	d3_GetObjectVerticalBounds(entity, &lo, &hi);
	n = r[1] / ((hi - lo) * 0.5f + dir[1]);
	w[0] = (w[0] - (n * r[0] - r[0] * 1.8));
	w[2] = (w[2] - (n * r[2] - r[2] * 1.8));
	cam = d3_ActiveCamera;
	t[0] = *(float*) (cam + 0x84);
	t[1] = *(float*) (cam + 0x88);
	t[2] = *(float*) (cam + 0x8c);
	d3_FreeObjectAnimation(cam);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
	h = d3_SampleAverageTerrainHeight(w);
	w[1] = h + ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight);
	cam = d3_ActiveCamera;
	dx = w[0] - *(float*) (cam + 0x4c);
	dy = w[1] - *(float*) (cam + 0x50);
	dz = w[2] - *(float*) (cam + 0x54);
	n = d3_CameraAnimDuration;
	len = (float) sqrt(dz * dz + dy * dy + dx * dx) * n * 0.0005f;
	d3_AnimateObjectTransform(cam, w, t, (int) MINV(MAXV(n, len), (float) (d3_CameraAnimDuration * 3)), 0x68);
}
