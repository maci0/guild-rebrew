/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#if defined(REBREW_GOLD)
#define D3_ALIGN_FLAGS 0x210
#define ALIGN_TO_CAMERA 0x80
#define MESH_DEVICE_OBJECT 0x10
#define VTBL_GET_BOUNDS 0x1f4
#define CH_UPDATE_FLAG_OFF 0x96d
#else
#define D3_ALIGN_FLAGS 0x214
#define ALIGN_TO_CAMERA 0x20
#define MESH_DEVICE_OBJECT 0x318
#define VTBL_GET_BOUNDS 0x1f0
#define CH_UPDATE_FLAG_OFF 0x163d
#endif
/* clang-format on */

typedef struct Vec3 {
	float x;
	float y;
	float z;
} Vec3;

void d3_TransformPointToRef(char* object, char* camera, Vec3* position, Vec3* out);
void d3_UpdateObjectCameraTransform(char* object, char* parent, int force);

/* ADDRESS: GOLD 0x004486e0 */
/* ADDRESS: GOLDDE 0x004486e0 */
/* ADDRESS: GOLDDETL 0x0043c0f0 */
/* ADDRESS: GOLDTL 0x00443e10 */
unsigned char d3_GetObjectScreenRect(char* e, int* rect)
{
	float v[4];
	float inv;
	float x;
	float y;
	float r;
	char* d;
	char* owner;
	char* camera;
	float* p;
	float* pts;
	int n;
	int px;
	int py;
	int x0;
	int x1;
	int y0;
	int y1;
	int t;

	if (rect == 0 || e == 0) {
		return 0;
	}
	if (*(int*) (e + 0x218) == 0) {
		d3_TransformPointToRef(e, d3_ActiveCamera, (Vec3*) (e + 0x4c), (Vec3*) v);
		inv = 1.0f / v[2];
		x = d3_ProjectionDist * v[0] * inv + d3_ViewportCenterX;
		y = d3_ProjectionScaleY * v[1] * inv + d3_ViewportCenterY;
		r = d3_ProjectionDist * *(float*) (e + 0x68) * inv * 0.5f;
		rect[0] = (x - r);
		rect[2] = (r + x);
		rect[1] = (y - r);
		rect[3] = (r + y);
		return 1;
	}
	d = *(char**) (e + 0x1ec);
	if (d == 0 || (d[CH_UPDATE_FLAG_OFF] & 0x40) != 0) {
		return 0;
	}
	owner = *(char**) (e + 0x1cc);
	if (owner == 0 || *(int*) (owner + MESH_DEVICE_OBJECT) == 0) {
		return 0;
	}
	camera = d3_ActiveCamera;
	d3_UpdateObjectCameraTransform(e, (e[D3_ALIGN_FLAGS] & ALIGN_TO_CAMERA) ? 0 : camera, 0);
	pts = (float*) (*(int (**)(char*, char*, char*))(*(char**) (owner + MESH_DEVICE_OBJECT) + VTBL_GET_BOUNDS))(
		e,
		owner,
		*(char**) (e + 0x1ec) + 0x48
	);
	rect[1] = 0x10000;
	rect[0] = 0x10000;
	rect[3] = -0x10000;
	rect[2] = -0x10000;
	p = pts + 1;
	n = 8;
	do {
		double w = 1.0f / p[1];

		x = d3_ProjectionDist * p[-1] * w + d3_ViewportCenterX;
		px = x;
		x0 = rect[0] < px ? rect[0] : px;
		rect[0] = x0;
		x1 = rect[2] > px ? rect[2] : px;
		rect[2] = x1;
		y = d3_ProjectionScaleY * p[0] * w + d3_ViewportCenterY;
		py = y;
		y0 = rect[1] < py ? rect[1] : py;
		rect[1] = y0;
		y1 = rect[3] > py ? rect[3] : py;
		rect[3] = y1;
		p += 0x14;
	} while (--n);
	t = *(int*) d3_ViewportRect;
	if (x0 > t) {
		t = x0;
	}
	rect[0] = t;
	t = *(int*) ((char*) d3_ViewportRect + 0x8) - 1;
	if (x1 < t) {
		t = x1;
	}
	rect[2] = t;
	y0 = y0 > *(int*) ((char*) d3_ViewportRect + 0x4) ? y0 : *(int*) ((char*) d3_ViewportRect + 0x4);
	rect[1] = y0;
	t = *(int*) ((char*) d3_ViewportRect + 0xc) - 1;
	y1 = y1 < t ? y1 : t;
	rect[3] = y1;
	return 1;
}
