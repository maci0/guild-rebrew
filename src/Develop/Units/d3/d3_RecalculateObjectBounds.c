#include <math.h>

/* SIZE 0x18 */
#include "Develop/Units/d3/d3_mesh.h"
typedef struct Vert {
	float px;
	float py;
	float pz;
	float nx;
	float ny;
	float nz;
} Vert;

/* Mesh view used by the bounding-box pass; native offsets proven. */
typedef struct MeshBox {
	char pad0[0x40];
	Vert* verts;
	int vert_count;
	char* faces;
	int face_count;
	char pad50[0x18];
	float center_x;
	float center_y;
	float center_z;
	char pad74[0x160];
	float radius;
	float diagonal;
	float spread;
} MeshBox;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044ce40 */
/* ADDRESS: GOLDDE 0x0044ce40 */
void d3_RecalculateObjectBounds(void* mArg)
{
	MeshBox* m = (MeshBox*) mArg;
	Vert* v;
	int i;
	int n;
	float r;
	float d;
	float min_v[4];
	float max_v[4];

	r = 0.0f;
	n = m->vert_count;
	if (n > 0) {
		v = m->verts;
		for (i = n; i > 0; i--) {
			d = sqrt(v->pz * v->pz + v->px * v->px + v->py * v->py);
			if (d > r) {
				r = d;
			}
			v++;
		}
	}
	m->diagonal = r;
	m->radius = r;
	m->center_x = 0.0f;
	m->center_y = 0.0f;
	m->center_z = 0.0f;
	if (n <= 0) {
		return;
	}
	max_v[0] = -1e10f;
	max_v[1] = -1e10f;
	max_v[2] = -1e10f;
	min_v[0] = 1e10f;
	min_v[1] = 1e10f;
	min_v[2] = 1e10f;
	v = m->verts;
	for (i = n; i > 0; i--) {
		if (!(min_v[0] < v->px)) {
			min_v[0] = v->px;
		}
		if (!(v->py > min_v[1])) {
			min_v[1] = (i, v->py);
		}
		if (!(v->pz > min_v[2])) {
			min_v[2] = (i, v->pz);
		}
		if (!(max_v[0] > v->px)) {
			max_v[0] = v->px;
		}
		if (!(v->py < max_v[1])) {
			max_v[1] = (i, v->py);
		}
		if (!(max_v[2] > (i, v->pz))) {
			max_v[2] = v->pz;
		}
		v++;
	}
	m->verts[n].px = min_v[0];
	m->verts[m->vert_count].py = min_v[1];
	m->verts[m->vert_count].pz = min_v[2];
	m->verts[m->vert_count + 1].px = max_v[0];
	m->verts[m->vert_count + 1].py = min_v[1];
	m->verts[m->vert_count + 1].pz = min_v[2];
	m->verts[m->vert_count + 2].px = min_v[0];
	m->verts[m->vert_count + 2].py = max_v[1];
	m->verts[m->vert_count + 2].pz = min_v[2];
	m->verts[m->vert_count + 3].px = max_v[0];
	m->verts[m->vert_count + 3].py = max_v[1];
	m->verts[m->vert_count + 3].pz = min_v[2];
	m->verts[m->vert_count + 4].px = min_v[0];
	m->verts[m->vert_count + 4].py = min_v[1];
	m->verts[m->vert_count + 4].pz = max_v[2];
	m->verts[m->vert_count + 5].px = max_v[0];
	m->verts[m->vert_count + 5].py = min_v[1];
	m->verts[m->vert_count + 5].pz = max_v[2];
	m->verts[m->vert_count + 6].px = min_v[0];
	m->verts[m->vert_count + 6].py = max_v[1];
	m->verts[m->vert_count + 6].pz = max_v[2];
	m->verts[m->vert_count + 7].px = max_v[0];
	m->verts[m->vert_count + 7].py = max_v[1];
	m->verts[m->vert_count + 7].pz = max_v[2];
	max_v[0] -= min_v[0];
	max_v[1] -= min_v[1];
	max_v[2] -= min_v[2];
	m->diagonal = max_v[2] = sqrt(max_v[2] * max_v[2] + max_v[1] * max_v[1] + max_v[0] * max_v[0]);
	min_v[0] = 0.0f;
	min_v[1] = 0.0f;
	min_v[2] = 0.0f;
	v = &m->verts[m->vert_count];
	for (i = 8; i > 0; i--) {
		min_v[0] += v->px;
		min_v[1] += v->py;
		min_v[2] += v->pz;
		v++;
	}
	m->center_x = min_v[0] * 0.125f;
	m->center_y = min_v[1] * 0.125f;
	m->center_z = min_v[2] * 0.125f;
}
#else
/* ADDRESS: GOLDTL 0x0044a390 */
/* ADDRESS: GOLDDETL 0x00440970 */
void d3_RecalculateObjectBounds(void* mArg)
{
	MeshBox* m = (MeshBox*) mArg;
	Vert* v;
	int i;
	int n;
	float r;
	float d;
	float cx;
	float cy;
	float cz;
	float min_v[4];
	float max_v[4];
	float dx;
	float dy;
	float dz;

	n = m->vert_count;
	r = 0.0f;
	for (i = 0; i < n; i++) {
		v = &m->verts[i];
		d = v->px * v->px + v->py * v->py + v->pz * v->pz;
		if (d > r) {
			r = d;
		}
	}
	m->center_x = 0.0f;
	m->center_y = 0.0f;
	m->center_z = 0.0f;
	m->radius = m->diagonal = sqrt(d); /* Native reloads the last squared distance. */
	if (0 < n) {
		max_v[0] = -1e10f;
		max_v[1] = -1e10f;
		max_v[2] = -1e10f;
		min_v[0] = 1e10f;
		min_v[1] = 1e10f;
		min_v[2] = 1e10f;
		v = m->verts;
		for (i = n; i > 0; i--) {
			if (!(min_v[0] < v->px)) {
				min_v[0] = v->px;
			}
			if (!(v->py > min_v[1])) {
				min_v[1] = (i, v->py);
			}
			if (!(v->pz > min_v[2])) {
				min_v[2] = (i, v->pz);
			}
			if (!(max_v[0] > v->px)) {
				max_v[0] = v->px;
			}
			if (!(v->py < max_v[1])) {
				max_v[1] = (i, v->py);
			}
			if (!(max_v[2] > (i, v->pz))) {
				max_v[2] = v->pz;
			}
			v++;
		}
		m->verts[n].px = min_v[0];
		m->verts[m->vert_count].py = min_v[1];
		m->verts[m->vert_count].pz = min_v[2];
		m->verts[m->vert_count + 1].px = max_v[0];
		m->verts[m->vert_count + 1].py = min_v[1];
		m->verts[m->vert_count + 1].pz = min_v[2];
		m->verts[m->vert_count + 2].px = min_v[0];
		m->verts[m->vert_count + 2].py = max_v[1];
		m->verts[m->vert_count + 2].pz = min_v[2];
		m->verts[m->vert_count + 3].px = max_v[0];
		m->verts[m->vert_count + 3].py = max_v[1];
		m->verts[m->vert_count + 3].pz = min_v[2];
		m->verts[m->vert_count + 4].px = min_v[0];
		m->verts[m->vert_count + 4].py = min_v[1];
		m->verts[m->vert_count + 4].pz = max_v[2];
		m->verts[m->vert_count + 5].px = max_v[0];
		m->verts[m->vert_count + 5].py = min_v[1];
		m->verts[m->vert_count + 5].pz = max_v[2];
		m->verts[m->vert_count + 6].px = min_v[0];
		m->verts[m->vert_count + 6].py = max_v[1];
		m->verts[m->vert_count + 6].pz = max_v[2];
		m->verts[m->vert_count + 7].px = max_v[0];
		m->verts[m->vert_count + 7].py = max_v[1];
		m->verts[m->vert_count + 7].pz = max_v[2];
		max_v[0] -= min_v[0];
		max_v[1] -= min_v[1];
		max_v[2] -= min_v[2];
		m->diagonal = max_v[2] = sqrt(max_v[2] * max_v[2] + max_v[1] * max_v[1] + max_v[0] * max_v[0]);
		min_v[0] = 0.0f;
		min_v[1] = 0.0f;
		min_v[2] = 0.0f;
		v = &m->verts[m->vert_count];
		for (i = 8; i > 0; i--) {
			min_v[0] += v->px;
			min_v[1] += v->py;
			min_v[2] += v->pz;
			v++;
		}
		m->center_x = min_v[0] * 0.125f;
		m->center_y = min_v[1] * 0.125f;
		m->center_z = min_v[2] * 0.125f;
	}
	r = 0.0f;
	n = m->vert_count;
	if (n > 0) {
		v = m->verts;
		for (i = n; i > 0; i--) {
			dx = v->px - m->center_x;
			dy = v->py - m->center_y;
			dz = v->pz - m->center_z;
			d = dz * dz + dy * dy + dx * dx;
			if (d > r) {
				r = d;
			}
			v++;
		}
	}
	m->spread = sqrt(r);
}
#endif
