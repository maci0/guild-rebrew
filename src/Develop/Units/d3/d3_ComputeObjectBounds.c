#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#ifdef REBREW_GOLD
#define d3_HAS_CAMERA_TRANSFORM(e) ((e)[0x212] & 0x80)
#else
#define d3_HAS_CAMERA_TRANSFORM(e) (*(unsigned char*) ((e) + 0x216) & 0x20)
#endif

/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_UpdateObjectCameraTransform(char* e, char* cam, int f);
char* d3_ComputeNodeBoundsBox(char* e, int h, char* p);

/* ADDRESS: GOLDTL 0x004546e0 */
/* ADDRESS: GOLDDETL 0x00449f90 */
/* ADDRESS: GOLDDE 0x00457db0 */
char d3_ComputeObjectBounds(char* e, float* lo, float* hi)
{
	float* q;
	int i;
	int h;

	if (!d3_HAS_CAMERA_TRANSFORM(e)) {
		d3_UpdateObjectCameraTransform(e, *(char**) &d3_ActiveCamera, 0);
	}
	h = *(int*) (e + 0x1ec);
	q = (float*) d3_ComputeNodeBoundsBox(e, h + 0xf4, (char*) (h + 8));
	if (q != 0) {
		*lo = 1.0e10f;
		lo[1] = 1.0e10f;
		lo[2] = 1.0e10f;
		*hi = -1.0e10f;
		hi[1] = -1.0e10f;
		hi[2] = -1.0e10f;
		for (i = 8; i != 0; i--) {
			*lo = MIN(*lo, q[0]);
			lo[1] = MIN(lo[1], q[1]);
			lo[2] = MIN(lo[2], q[2]);
			*hi = MAX(*hi, q[0]);
			hi[1] = MAX(hi[1], q[1]);
			hi[2] = MAX(hi[2], q[2]);
			q += 20;
		}
		*(float*) (*(int*) (e + 0x1ec) + 0x90) = *lo;
		*(float*) (*(int*) (e + 0x1ec) + 0x94) = lo[1];
		*(float*) (*(int*) (e + 0x1ec) + 0x98) = lo[2];
		*(float*) (*(int*) (e + 0x1ec) + 0xa0) = *hi;
		*(float*) (*(int*) (e + 0x1ec) + 0xa4) = hi[1];
		*(float*) (*(int*) (e + 0x1ec) + 0xa8) = hi[2];
		return 1;
	}
	return 0;
}
