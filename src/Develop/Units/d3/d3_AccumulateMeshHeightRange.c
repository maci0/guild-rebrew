#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_GOLD)
extern int d3_TestTriangleBoxOverlap(float**, float*, float*);
#else
extern int d3_TestTriangleBoxOverlap(float*, float*, float*, float*, float*);
#endif
extern int d3_UpdateObjectCameraTransform(void*, char*, char);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct V3 {
	float x;
	float y;
	float z;
} V3;
typedef struct VB {
	float x;
	float y;
	float z;
	char pad[4];
} VB;

typedef struct V {
	float x;
	float y;
	float z;
	char pad[0x44];
} V;

typedef struct M {
	char pad[8];
	float m[16];
} M;

typedef struct OBJ {
	char pad0[0x318];
	struct I* itf;
} OBJ;

typedef struct I {
	char pad0[0x44];
	int count;
	char pad1[0x1f0 - 0x48];
	void* (*getv)(void*, void*, float*);
	char pad2[0x27c - 0x1f4];
	V3* points;
	unsigned short* idx;
} I;

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object.h"
typedef D3_OBJECT B;
#else
typedef struct B {
	char pad0[0x1cc];
	OBJ* obj;
	char pad1[0x1c];
	M* mat;
	char pad2[4];
	struct B* next;
	char pad3[8];
	struct B* child;
	char pad4[0x12];
	unsigned char flags;
	char pad5[1];
	int type;
} B;
#endif

typedef struct D3_MESH_HEIGHT_BOUNDS {
	char pad0[0x10];
	float loAligned;
	float hiAligned;
	char pad1[0x40];
	float minX;
	char pad2[4];
	float minZ;
	char pad3[4];
	float maxX;
	float maxY;
	float maxZ;
} D3_MESH_HEIGHT_BOUNDS;

#if defined(REBREW_GOLD)
void d3_UpdateObjectLodMesh(void*);
void d3_InvalidateSubTreeFlags(int, int);

/* ADDRESS: GOLD 0x00412800 */
int d3_AccumulateMeshHeightRange(D3_MESH_HEIGHT_BOUNDS* bounds, B* b)
{
	int no_eligible_mesh;
	int i;
	VB mesh_max;
	VB mesh_min;
	V* vertex;
	char* mesh;
	char* triangle;
	float** points;
	B* child;

	no_eligible_mesh = 1;
	if (b->art == 4) {
		if (b->kontext == 0) {
			return no_eligible_mesh;
		}
		d3_UpdateObjectLodMesh(b);
		d3_InvalidateSubTreeFlags((int) b, 1);
		mesh = b->kontext;
		vertex = *(V**) mesh + *(int*) (mesh + 8);
		mesh_min.x = vertex->x;
		mesh_min.y = vertex->y;
		mesh_min.z = vertex->z;
		mesh_max.x = vertex->x;
		mesh_max.y = vertex->y;
		mesh_max.z = vertex->z;
		vertex++;
		for (i = 0; i < 7; i++, vertex++) {
			mesh_min.x = MIN(mesh_min.x, vertex->x);
			mesh_min.y = MIN(mesh_min.y, vertex->y);
			mesh_min.z = MIN(mesh_min.z, vertex->z);
			mesh_max.x = MAX(mesh_max.x, vertex->x);
			mesh_max.y = MAX(mesh_max.y, vertex->y);
			mesh_max.z = MAX(mesh_max.z, vertex->z);
		}
		if (mesh_min.x < bounds->maxX && bounds->minX < mesh_max.x && bounds->maxY > mesh_min.y &&
			bounds->maxZ > mesh_min.z && bounds->minZ < mesh_max.z) {
			triangle = *(char**) (mesh + 4);
			for (i = 0; i < *(int*) ((char*) b->kontext + 0xc); triangle += 0x28, i++) {
				points = (float**) triangle;
				if (d3_TestTriangleBoxOverlap(points, &bounds->minX, &bounds->maxX)) {
					bounds->loAligned = MIN(bounds->loAligned, points[0][1]);
					bounds->loAligned = MIN(bounds->loAligned, points[1][1]);
					bounds->loAligned = MIN(bounds->loAligned, points[2][1]);
					bounds->hiAligned = MAX(bounds->hiAligned, points[0][1]);
					bounds->hiAligned = MAX(bounds->hiAligned, points[1][1]);
					bounds->hiAligned = MAX(bounds->hiAligned, points[2][1]);
				}
			}
		}
		no_eligible_mesh = 0;
	}
	for (child = b->kinder; child != 0; child = child->naechstes) {
		no_eligible_mesh &= d3_AccumulateMeshHeightRange(bounds, child);
	}
	return no_eligible_mesh;
}
#else
/* ADDRESS: GOLDTL 0x00413fb0 */
/* ADDRESS: GOLDDE 0x00412560 */
int d3_AccumulateMeshHeightRange(D3_MESH_HEIGHT_BOUNDS* bounds, B* b)
{
	int no_eligible_mesh;
	int i;
	VB mesh_max;
	VB mesh_min;
	float* transformed_vertices;
	V* vertex;
	I* mesh_interface;
	B* child;

	no_eligible_mesh = 1;
	if (b->type == 4) {
		if (b->obj == 0) {
			return no_eligible_mesh;
		}
		if ((b->flags & 0x20) == 0) {
			d3_UpdateObjectCameraTransform(b, d3_ActiveCamera, 0);
		}
		vertex = b->obj->itf->getv(b, b->obj, b->mat->m);
		mesh_min.x = vertex->x;
		mesh_min.y = vertex->y;
		mesh_min.z = vertex->z;
		mesh_max.x = vertex->x;
		mesh_max.y = vertex->y;
		mesh_max.z = vertex->z;
		vertex++;
		/* reverse order: same folds, native register assignment */
		for (i = 6; i >= 0; i--) {
			mesh_min.x = MIN(mesh_min.x, vertex->x);
			mesh_min.y = MIN(mesh_min.y, vertex->y);
			mesh_min.z = MIN(mesh_min.z, vertex->z);
			mesh_max.x = MAX(mesh_max.x, vertex->x);
			mesh_max.y = MAX(mesh_max.y, vertex->y);
			mesh_max.z = MAX(mesh_max.z, vertex->z);
			vertex++;
		}
		if (mesh_min.x < bounds->maxX && bounds->minX < mesh_max.x && bounds->maxY > mesh_min.y &&
			bounds->maxZ > mesh_min.z && bounds->minZ < mesh_max.z) {
			mesh_interface = b->obj->itf;
			transformed_vertices = m_alloc(mesh_interface->count, "!d3t:Vertices");
			for (i = 0; i < mesh_interface->count; i++) {
				transformed_vertices[i * 3 + 0] = mesh_interface->points[i].z * b->mat->m[8] +
												  mesh_interface->points[i].y * b->mat->m[4] +
												  mesh_interface->points[i].x * b->mat->m[0] + b->mat->m[12];
				transformed_vertices[i * 3 + 1] = mesh_interface->points[i].z * b->mat->m[9] +
												  mesh_interface->points[i].y * b->mat->m[5] +
												  b->mat->m[1] * mesh_interface->points[i].x + b->mat->m[13];
				transformed_vertices[i * 3 + 2] = mesh_interface->points[i].z * b->mat->m[10] +
												  mesh_interface->points[i].y * b->mat->m[6] +
												  b->mat->m[2] * mesh_interface->points[i].x + b->mat->m[14];
			}
			for (i = 0; i < mesh_interface->count; i++) {
				V3* point;
				point = (V3*) &transformed_vertices[mesh_interface->idx[i * 3 + 0] * 3];
				if (d3_TestTriangleBoxOverlap(
						(float*) point,
						&transformed_vertices[mesh_interface->idx[i * 3 + 1] * 3],
						&transformed_vertices[mesh_interface->idx[i * 3 + 2] * 3],
						&bounds->minX,
						&bounds->maxX
					)) {
					bounds->loAligned = MIN(bounds->loAligned, point->y);
					bounds->loAligned =
						MIN(bounds->loAligned, transformed_vertices[mesh_interface->idx[i * 3 + 1] * 3 + 1]);
					bounds->loAligned =
						MIN(bounds->loAligned, transformed_vertices[mesh_interface->idx[i * 3 + 2] * 3 + 1]);
					bounds->hiAligned =
						MAX(bounds->hiAligned, transformed_vertices[mesh_interface->idx[i * 3 + 0] * 3 + 1]);
					bounds->hiAligned =
						MAX(bounds->hiAligned, transformed_vertices[mesh_interface->idx[i * 3 + 1] * 3 + 1]);
					bounds->hiAligned =
						MAX(bounds->hiAligned, transformed_vertices[mesh_interface->idx[i * 3 + 2] * 3 + 1]);
				}
			}
			m_FreeTracked(transformed_vertices);
		}
		no_eligible_mesh = 0;
	}
	for (child = b->child; child != 0; child = child->next) {
		no_eligible_mesh &= d3_AccumulateMeshHeightRange(bounds, child);
	}
	return no_eligible_mesh;
}
#endif
