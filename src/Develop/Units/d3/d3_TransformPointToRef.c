#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object_view_gold.h"
void d3_TransformPoint(char* object, float* position, float* out);

/* ADDRESS: GOLD 0x00458b10 */
/* ADDRESS: GOLDDE 0x00458b20 */
void d3_TransformPointToRef(char* object, D3_OBJECT_VIEW_GOLD* camera, float* position, float* out)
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
#else
/* SIZE 0xc */
typedef struct Vec3 {
	float x;
	float y;
	float z;
} Vec3;

void d3_TransformPoint(char*, Vec3*, Vec3*);

/* ADDRESS: GOLDDETL 0x0044ad00 */
void d3_TransformPointToRef(char* node, char* ref, Vec3* point, Vec3* out)
{
	float t[4];

	if ((node[0x214] & 0x20) == 0 && ref != 0) {
		d3_TransformPoint(node, point, (Vec3*) t);
		t[0] -= *(float*) (ref + 0x4c);
		t[1] -= *(float*) (ref + 0x50);
		t[2] -= *(float*) (ref + 0x54);
		t[0] -= *(float*) (ref + 0x78);
		t[1] -= *(float*) (ref + 0x7c);
		t[2] -= *(float*) (ref + 0x80);
		out->x = t[0] * *(float*) (ref + 0x18c) + t[1] * *(float*) (ref + 0x19c) + t[2] * *(float*) (ref + 0x1ac);
		out->y = t[0] * *(float*) (ref + 0x190) + t[1] * *(float*) (ref + 0x1a0) + t[2] * *(float*) (ref + 0x1b0);
		out->z = t[0] * *(float*) (ref + 0x194) + t[1] * *(float*) (ref + 0x1a4) + t[2] * *(float*) (ref + 0x1b4);
	}
	else {
		d3_TransformPoint(node, point, out);
	}
}
#endif
