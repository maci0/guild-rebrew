#ifdef REBREW_GOLD
/* clang-format off */
#include <math.h>
/* clang-format on */

/* SIZE 0x50 */
typedef struct {
	float x;
	float y;
	float z;
	char pad[0x44];
} GOLD_BBOX_CORNER;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} GOLD_SPHERE_RESULT;

typedef GOLD_BBOX_CORNER* (*GOLD_GET_CORNERS_FN)(char* obj, char* m, char* p);

extern float flt_0_0;
void d3_UpdateObjectCameraTransform(char* obj, char* cam, int flag);

/* ADDRESS: GOLDDE 0x00411eb0 */
char d3_ComputeObjectBoundingSphere(char* obj, char* cam, float* center, float* radius)
{
	char r;
	char* m;
	GOLD_BBOX_CORNER* p;
	GOLD_BBOX_CORNER* q;
	GOLD_SPHERE_RESULT c;
	float d;
	float dx;
	float dy;
	float dz;
	int i;

	r = 0;
	if (obj != 0 && (center != 0 || radius != 0) && *(int*) (*(char**) (obj + 0x1ec) + 0x104) != 0) {
		m = *(char**) (obj + 0x1ec) + 0xf4;
		d3_UpdateObjectCameraTransform(obj, cam, 0);
		p = (*(GOLD_GET_CORNERS_FN*) (*(char**) (m + 0x10) + 0x1f4))(obj, m, *(char**) (obj + 0x1ec) + 8);
		if (p != 0) {
			c.x = p[0].x;
			c.y = p[0].y;
			c.z = p[0].z;
			q = p + 1;
			for (i = 1; i < 8; i++) {
				c.x += q->x;
				c.y += q->y;
				c.z += q->z;
				q++;
			}
			c.x *= 0.125f;
			c.y *= 0.125f;
			c.z *= 0.125f;
			c.w = flt_0_0;
			for (i = 0; i < 8; i++) {
				dx = c.x - p[i].x;
				dy = c.y - p[i].y;
				dz = c.z - p[i].z;
				d = dz * dz + dy * dy + dx * dx;
				if (!(c.w > d)) {
					c.w = d;
				}
			}
			r = 1;
			c.w = sqrt(c.w);
			if (radius != 0) {
				*radius = c.w;
			}
			if (center != 0) {
				center[0] = c.x;
				center[1] = c.y;
				center[2] = c.z;
			}
		}
	}
	return r;
}
#else
/* clang-format off */
#include <math.h>
/* clang-format on */

/* SIZE 0x50 */
typedef struct {
	float x;
	float y;
	float z;
	char pad[0x44];
} P413680;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} P413680c;

typedef P413680* (*Corners413680)(char* obj, char* m, char* p);

extern float flt_0_0;
void d3_UpdateObjectCameraTransform(char* obj, char* cam, int flag);

/* ADDRESS: GOLDDETL 0x00411c30 */
char d3_ComputeObjectBoundingSphere(char* obj, char* cam, float* center, float* radius)
{
	char r;
	char* m;
	P413680* p;
	P413680* q;
	P413680c c;
	float d;
	float dx;
	float dy;
	float dz;
	int i;

	r = 0;
	if (obj != 0 && (center != 0 || radius != 0) && *(int*) (*(char**) (obj + 0x1ec) + 0x40c) != 0) {
		m = *(char**) (obj + 0x1ec) + 0xf4;
		d3_UpdateObjectCameraTransform(obj, cam, 0);
		p = (*(Corners413680*) (*(char**) (m + 0x318) + 0x1f0))(obj, m, *(char**) (obj + 0x1ec) + 8);
		if (p != 0) {
			c.x = p[0].x;
			c.y = p[0].y;
			c.z = p[0].z;
			q = p + 1;
			for (i = 1; i < 8; i++) {
				c.x += q->x;
				c.y += q->y;
				c.z += q->z;
				q++;
			}
			c.x *= 0.125f;
			c.y *= 0.125f;
			c.z *= 0.125f;
			c.w = flt_0_0;
			for (i = 0; i < 8; i++) {
				dx = c.x - p[i].x;
				dy = c.y - p[i].y;
				dz = c.z - p[i].z;
				d = dz * dz + dy * dy + dx * dx;
				if (!(c.w > d)) {
					c.w = d;
				}
			}
			r = 1;
			c.w = sqrt(c.w);
			if (radius != 0) {
				*radius = c.w;
			}
			if (center != 0) {
				center[0] = c.x;
				center[1] = c.y;
				center[2] = c.z;
			}
		}
	}
	return r;
}
#endif
