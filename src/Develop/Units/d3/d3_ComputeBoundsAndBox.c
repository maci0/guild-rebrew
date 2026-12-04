#include <math.h>

#include "Develop/Units/d3/d3_mesh.h"
typedef struct Vert {
	float x;
	float y;
	float z;
	char padc[0xc];
} Vert;
// SIZE 0x18


/* Stores the bounding radius of o's vertices at 0x1d4 and appends the eight
 * corners of their bounding box after the last vertex. */
/* ADDRESS: GOLDTL 0x0044f8e0 */
/* ADDRESS: GOLDDE 0x00445500 */
void __cdecl d3_ComputeBoundsAndBox(D3_MESH* o)
{
	float bb[6];
	float r;
	float d;
	Vert* v;
	int i;

	r = 0.0f;
	for (i = 0; i < o->f_44; i++) {
		v = &(*(Vert**) (((char *) o) + 0x40))[i];
		d = (float) sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
		if (d > r) {
			r = d;
		}
	}
	o->f_1d4 = r;
	if (o->f_44 <= 0) {
		return;
	}
	for (i = 0; i < 6; i++) {
		if (i & 1) {
			bb[i] = -1e10f;
		} else {
			bb[i] = 1e10f;
		}
	}
	for (i = 0; i < o->f_44; i++) {
		v = &(*(Vert**) (((char *) o) + 0x40))[i];
		if (v->x < bb[0]) {
			bb[0] = v->x;
		}
		if (v->x > bb[1]) {
			bb[1] = v->x;
		}
		if (v->y < bb[2]) {
			bb[2] = v->y;
		}
		if (v->y > bb[3]) {
			bb[3] = v->y;
		}
		if (v->z < bb[4]) {
			bb[4] = v->z;
		}
		if (v->z > bb[5]) {
			bb[5] = v->z;
		}
	}
	(*(Vert**) (((char *) o) + 0x40))[o->f_44].x = bb[0];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44].y = bb[2];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44].z = bb[4];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 1].x = bb[1];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 1].y = bb[2];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 1].z = bb[4];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 2].x = bb[0];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 2].y = bb[3];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 2].z = bb[4];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 3].x = bb[1];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 3].y = bb[3];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 3].z = bb[4];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 4].x = bb[0];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 4].y = bb[2];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 4].z = bb[5];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 5].x = bb[1];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 5].y = bb[2];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 5].z = bb[5];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 6].x = bb[0];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 6].y = bb[3];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 6].z = bb[5];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 7].x = bb[1];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 7].y = bb[3];
	(*(Vert**) (((char *) o) + 0x40))[o->f_44 + 7].z = bb[5];
}
