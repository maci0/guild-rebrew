#include "Develop/Units/d3/d3_object.h"

typedef struct ClipVertex {
	float x;
	float y;
	float z;
	char pad[0x40];
	unsigned char outside_left : 1;
	unsigned char outside_right : 1;
	unsigned char outside_negative_y : 1;
	unsigned char outside_positive_y : 1;
	unsigned char outside_near : 1;
	unsigned char outside_far : 1;
	unsigned char unknown_bit_6 : 1;
	unsigned char accepted : 1;
	char pad2[3];
} ClipVertex;

typedef struct ClipVtx {
	char pad[0x4c];
	unsigned char flags;
	char pad2[3];
} ClipVtx;

typedef struct ClipFace {
	ClipVtx* vertices[3];
	char pad[0x18];
	unsigned char flags;
	char pad1;
	unsigned char flags2;
	char pad2;
} ClipFace;

/* ADDRESS: GOLD 0x00439a60 */
/* ADDRESS: GOLDDE 0x00439a60 */
void d3_ClassifyMeshClipFlags(unsigned char mask, char* vertices, int vertex_count, char* faces, int face_count)
{
	ClipVertex* vertex;
	ClipFace* face;
	ClipVtx* first_vertex;
	ClipVtx* second_vertex;
	ClipVtx* third_vertex;

	vertex = (ClipVertex*) vertices;
	while (vertex_count > 0) {
		*((char*) vertex + 0x4c) = 0;
		if (mask & 1) {
			vertex->outside_left =
				d3_FrustumPlanes[0] * vertex->x + d3_FrustumPlanes[2] * vertex->z < d3_FrustumPlanes[3];
		}
		if ((mask >> 1) & 1) {
			vertex->outside_right =
				d3_FrustumPlanes[4] * vertex->x + d3_FrustumPlanes[6] * vertex->z < d3_FrustumPlanes[7];
		}
		if ((mask >> 2) & 1) {
			vertex->outside_negative_y =
				d3_FrustumPlanes[9] * vertex->y + d3_FrustumPlanes[10] * vertex->z < d3_FrustumPlanes[11];
		}
		if ((mask >> 3) & 1) {
			vertex->outside_positive_y =
				d3_FrustumPlanes[13] * vertex->y + d3_FrustumPlanes[14] * vertex->z < d3_FrustumPlanes[15];
		}
		if ((mask >> 4) & 1) {
			vertex->outside_near = vertex->z < d3_ViewportZNear;
		}
		if ((mask >> 5) & 1) {
			vertex->outside_far = vertex->z > d3_ViewportZFar;
		}
		vertex++;
		vertex_count--;
	}
	face = (ClipFace*) faces;
	while (face_count > 0) {
		first_vertex = face->vertices[0];
		face->flags = 0;
		if (first_vertex != 0 && !(face->flags2 & 2)) {
			second_vertex = face->vertices[1];
			third_vertex = face->vertices[2];
			if (!(first_vertex->flags & second_vertex->flags & third_vertex->flags & 0x3f)) {
				face->flags = ((first_vertex->flags | second_vertex->flags | third_vertex->flags) & 0x3f) | 0x80;
				first_vertex->flags |= 0x80;
				second_vertex->flags |= 0x80;
				third_vertex->flags |= 0x80;
			}
		}
		face++;
		face_count--;
	}
}
