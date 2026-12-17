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

typedef struct D3_MESH_POINT {
	float x;
	float y;
	float z;
} D3_MESH_POINT;
typedef struct D3_MESH_BOUND_CORNER {
	float x;
	float y;
	float z;
	char pad[4];
} D3_MESH_BOUND_CORNER;

typedef struct D3_MESH_VERTEX {
	float x;
	float y;
	float z;
	char pad[0x44];
} D3_MESH_VERTEX;

typedef struct D3_MESH_TRANSFORM {
	char pad[8];
	float matrix[16];
} D3_MESH_TRANSFORM;

typedef struct D3_MESH_CONTEXT {
	char pad0[0x318];
	struct D3_MESH_INTERFACE* mesh_interface;
} D3_MESH_CONTEXT;

typedef struct D3_MESH_INTERFACE {
	char pad0[0x44];
	int element_count;
	char pad1[0x1f0 - 0x48];
	void* (*get_bounds_vertices)(void*, void*, float*);
	char pad2[0x27c - 0x1f4];
	D3_MESH_POINT* points;
	unsigned short* triangle_indices;
} D3_MESH_INTERFACE;

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object.h"
typedef D3_OBJECT D3_MESH_HIERARCHY_NODE;
#else
typedef struct D3_MESH_HIERARCHY_NODE {
	char pad0[0x1cc];
	D3_MESH_CONTEXT* mesh_context;
	char pad1[0x1c];
	D3_MESH_TRANSFORM* transform;
	char pad2[4];
	struct D3_MESH_HIERARCHY_NODE* next;
	char pad3[8];
	struct D3_MESH_HIERARCHY_NODE* child;
	char pad4[0x12];
	unsigned char flags;
	char pad5[1];
	int type;
} D3_MESH_HIERARCHY_NODE;
#endif

typedef struct D3_MESH_HEIGHT_BOUNDS {
	char pad0[0x10];
	float min_hit_y;
	float max_hit_y;
	char pad1[0x40];
	float min_x;
	char pad2[4];
	float min_z;
	char pad3[4];
	float max_x;
	float max_y;
	float max_z;
} D3_MESH_HEIGHT_BOUNDS;

#if defined(REBREW_GOLD)
void d3_UpdateObjectLodMesh(void*);
void d3_InvalidateSubTreeFlags(int, int);

/* ADDRESS: GOLD 0x00412800 */
int d3_AccumulateMeshHeightRange(D3_MESH_HEIGHT_BOUNDS* bounds, D3_MESH_HIERARCHY_NODE* node)
{
	int no_eligible_mesh;
	int i;
	D3_MESH_BOUND_CORNER mesh_max;
	D3_MESH_BOUND_CORNER mesh_min;
	D3_MESH_VERTEX* vertex;
	char* mesh;
	char* triangle;
	float** points;
	D3_MESH_HIERARCHY_NODE* child;

	no_eligible_mesh = 1;
	if (node->art == 4) {
		if (node->kontext == 0) {
			return no_eligible_mesh;
		}
		d3_UpdateObjectLodMesh(node);
		d3_InvalidateSubTreeFlags((int) node, 1);
		mesh = node->kontext;
		vertex = *(D3_MESH_VERTEX**) mesh + *(int*) (mesh + 8);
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
		if (mesh_min.x < bounds->max_x && bounds->min_x < mesh_max.x && bounds->max_y > mesh_min.y &&
			bounds->max_z > mesh_min.z && bounds->min_z < mesh_max.z) {
			triangle = *(char**) (mesh + 4);
			for (i = 0; i < *(int*) ((char*) node->kontext + 0xc); triangle += 0x28, i++) {
				points = (float**) triangle;
				if (d3_TestTriangleBoxOverlap(points, &bounds->min_x, &bounds->max_x)) {
					bounds->min_hit_y = MIN(bounds->min_hit_y, points[0][1]);
					bounds->min_hit_y = MIN(bounds->min_hit_y, points[1][1]);
					bounds->min_hit_y = MIN(bounds->min_hit_y, points[2][1]);
					bounds->max_hit_y = MAX(bounds->max_hit_y, points[0][1]);
					bounds->max_hit_y = MAX(bounds->max_hit_y, points[1][1]);
					bounds->max_hit_y = MAX(bounds->max_hit_y, points[2][1]);
				}
			}
		}
		no_eligible_mesh = 0;
	}
	for (child = node->kinder; child != 0; child = child->naechstes) {
		no_eligible_mesh &= d3_AccumulateMeshHeightRange(bounds, child);
	}
	return no_eligible_mesh;
}
#else
/* ADDRESS: GOLDTL 0x00413fb0 */
/* ADDRESS: GOLDDETL 0x00412560 */
int d3_AccumulateMeshHeightRange(D3_MESH_HEIGHT_BOUNDS* bounds, D3_MESH_HIERARCHY_NODE* node)
{
	int no_eligible_mesh;
	int i;
	D3_MESH_BOUND_CORNER mesh_max;
	D3_MESH_BOUND_CORNER mesh_min;
	float* transformed_vertices;
	D3_MESH_VERTEX* vertex;
	D3_MESH_INTERFACE* mesh_interface;
	D3_MESH_HIERARCHY_NODE* child;

	no_eligible_mesh = 1;
	if (node->type == 4) {
		if (node->mesh_context == 0) {
			return no_eligible_mesh;
		}
		if ((node->flags & 0x20) == 0) {
			d3_UpdateObjectCameraTransform(node, d3_ActiveCamera, 0);
		}
		vertex =
			node->mesh_context->mesh_interface->get_bounds_vertices(node, node->mesh_context, node->transform->matrix);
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
		if (mesh_min.x < bounds->max_x && bounds->min_x < mesh_max.x && bounds->max_y > mesh_min.y &&
			bounds->max_z > mesh_min.z && bounds->min_z < mesh_max.z) {
			mesh_interface = node->mesh_context->mesh_interface;
			transformed_vertices = m_alloc(mesh_interface->element_count, "!d3t:Vertices");
			for (i = 0; i < mesh_interface->element_count; i++) {
				transformed_vertices[i * 3 + 0] = mesh_interface->points[i].z * node->transform->matrix[8] +
												  mesh_interface->points[i].y * node->transform->matrix[4] +
												  mesh_interface->points[i].x * node->transform->matrix[0] +
												  node->transform->matrix[12];
				transformed_vertices[i * 3 + 1] = mesh_interface->points[i].z * node->transform->matrix[9] +
												  mesh_interface->points[i].y * node->transform->matrix[5] +
												  node->transform->matrix[1] * mesh_interface->points[i].x +
												  node->transform->matrix[13];
				transformed_vertices[i * 3 + 2] = mesh_interface->points[i].z * node->transform->matrix[10] +
												  mesh_interface->points[i].y * node->transform->matrix[6] +
												  node->transform->matrix[2] * mesh_interface->points[i].x +
												  node->transform->matrix[14];
			}
			for (i = 0; i < mesh_interface->element_count; i++) {
				D3_MESH_POINT* point;
				point = (D3_MESH_POINT*) &transformed_vertices[mesh_interface->triangle_indices[i * 3 + 0] * 3];
				if (d3_TestTriangleBoxOverlap(
						(float*) point,
						&transformed_vertices[mesh_interface->triangle_indices[i * 3 + 1] * 3],
						&transformed_vertices[mesh_interface->triangle_indices[i * 3 + 2] * 3],
						&bounds->min_x,
						&bounds->max_x
					)) {
					bounds->min_hit_y = MIN(bounds->min_hit_y, point->y);
					bounds->min_hit_y =
						MIN(bounds->min_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 1] * 3 + 1]);
					bounds->min_hit_y =
						MIN(bounds->min_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 2] * 3 + 1]);
					bounds->max_hit_y =
						MAX(bounds->max_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 0] * 3 + 1]);
					bounds->max_hit_y =
						MAX(bounds->max_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 1] * 3 + 1]);
					bounds->max_hit_y =
						MAX(bounds->max_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 2] * 3 + 1]);
				}
			}
			m_FreeTracked(transformed_vertices);
		}
		no_eligible_mesh = 0;
	}
	for (child = node->child; child != 0; child = child->next) {
		no_eligible_mesh &= d3_AccumulateMeshHeightRange(bounds, child);
	}
	return no_eligible_mesh;
}
#endif
