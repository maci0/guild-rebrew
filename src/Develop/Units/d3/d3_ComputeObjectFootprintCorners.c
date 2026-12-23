#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

void d3_UpdateObjectCameraTransform(char*, char*, int);
#if defined(REBREW_GOLD)
#endif

/* ADDRESS: GOLDTL 0x00413480 */
/* ADDRESS: GOLDDETL 0x00411a30 */
/* ADDRESS: GOLD 0x00411d10 */
/* ADDRESS: GOLDDE 0x00411d10 */
int d3_ComputeObjectFootprintCorners(
	char* obj,
	float height_limit,
	float* min_x_min_z,
	float* max_x_min_z,
	float* max_x_max_z,
	float* min_x_max_z
)
{
	float height_limit_local = height_limit;
	float lo[4];
	float hi[4];
	int i;
	char* m;
	float* p;
	float* q;
	char* e = 0;
	int n;
	float t[4];
	int j;

	if (*(int*) (obj + 0x218) != 4) {
		return 1;
	}
#if defined(REBREW_GOLD)
	d3_UpdateObjectLodMesh(obj);
	m = *(char**) (obj + 0x1cc);
	n = *(int*) (m + 8);
	e = *(char**) m;
	for (i = 0; i < n; e += 0x50, i++) {
		if (*(float*) (e + 4) <= height_limit_local) {
			q = *(float**) (e + 0x48);
			lo[0] = q[0];
			lo[1] = q[1];
			lo[2] = q[2];
			hi[0] = q[0];
			hi[1] = q[1];
			hi[2] = q[2];
			break;
		}
	}
	for (; i < *(int*) (m + 8); i++, e += 0x50) {
		if (*(float*) (e + 4) <= height_limit_local) {
			q = *(float**) (e + 0x48);
			for (j = 0; j < 3; j++) {
				lo[j] = MIN(lo[j], q[j]);
				hi[j] = MAX(hi[j], q[j]);
			}
		}
	}
#else
	if ((*(unsigned char*) (obj + 0x216) & 0x20) == 0) {
		d3_UpdateObjectCameraTransform(obj, d3_ActiveCamera, 0);
	}
	m = *(char**) (*(char**) (obj + 0x1cc) + 0x318);
	n = *(int*) (m + 0x44);
	for (i = 0; i < n; i++) {
		p = *(float**) (m + 0x27c) + i * 3;
		e = *(char**) (obj + 0x1ec);
		if ((((p[1] * *(float*) (e + 0x1c)) + p[2] * *(float*) (e + 0x2c)) + p[0] * *(float*) (e + 0xc)) +
				*(float*) (e + 0x3c) <=
			height_limit_local) {
			q = *(float**) (m + 0x27c) + i * 3;
			lo[0] = q[0];
			lo[1] = q[1];
			lo[2] = q[2];
			hi[0] = q[0];
			hi[1] = q[1];
			hi[2] = q[2];
			break;
		}
	}
	for (; i < *(int*) (m + 0x44); i++) {
		p = *(float**) (m + 0x27c) + i * 3;
		e = *(char**) (obj + 0x1ec);
		if ((((p[1] * *(float*) (e + 0x1c)) + p[2] * *(float*) (e + 0x2c)) + p[0] * *(float*) (e + 0xc)) +
				*(float*) (e + 0x3c) <=
			height_limit_local) {
			for (j = 0; 3 > j; j++) {
				lo[j] = MIN(lo[j], (*(float**) (m + 0x27c))[i * 3 + j]);
				hi[j] = MAX(hi[j], (*(float**) (m + 0x27c))[i * 3 + j]);
			}
		}
	}
#endif
	t[0] = lo[0];
	t[1] = lo[1];
	t[2] = lo[2];
	d3_TransformToObjectSpace(obj, t, min_x_min_z);
	t[0] = hi[0];
	t[1] = lo[1];
	t[2] = lo[2];
	d3_TransformToObjectSpace(obj, t, max_x_min_z);
	t[0] = hi[0];
	t[1] = lo[1];
	t[2] = hi[2];
	d3_TransformToObjectSpace(obj, t, max_x_max_z);
	t[0] = lo[0];
	t[1] = lo[1];
	t[2] = hi[2];
	d3_TransformToObjectSpace(obj, t, min_x_max_z);
	return 0;
}
