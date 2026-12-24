#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

extern float d3_GetMaxVertexDistance(float* v, int n);

/* Vertex and triangle records of a mesh. */
#ifdef REBREW_GOLD
typedef int MESH_INDEX;
#define MESH_VERTICES f_40
#define MESH_VERTEX_SIZE 0x18
#define MESH_TRIANGLES f_48
#define MESH_TRIANGLE_SIZE 0x38
#define MESH_TRIANGLE_INDEX(i) (0x18 + (i) * 4)
#else
typedef unsigned short MESH_INDEX;
#define MESH_VERTICES vertexPositions
#define MESH_VERTEX_SIZE 12
#define MESH_TRIANGLES triangleIndices
#define MESH_TRIANGLE_SIZE 6
#define MESH_TRIANGLE_INDEX(i) ((i) * 2)
#endif

/* ADDRESS: GOLD 0x00434d60 */
/* ADDRESS: GOLDTL 0x00434ba0 */
/* ADDRESS: GOLDDETL 0x0042e160 */
/* ADDRESS: GOLDDE 0x00434d60 */
void d3_CalculateAnimNormals(D3_ANIM* anim, D3_MESH* mesh)
{
	float* points;
	float* normals;
	float* frame_bounds;
	char* frame;
	struct {
		float x, y, z, w;
	} bounds_min;
	struct {
		float x, y, z, w;
	} bounds_max;
	float working_vector[4];
	int frame_index;
	int vertex_or_face_index;
	int adjacent_face_index;
	int frame_size;

	points = m_alloc(mesh->vertexCount << 4, "d3_anim:CalculateAnimNormals(points)");
	normals = m_alloc(mesh->triangleCount << 4, "d3_anim:CalculateAnimNormals(normals)");
	frame_size = 0xc0;
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		frame = anim->frame_data + frame_index * frame_size;
		*(int*) (frame + 0xb8) = (int) m_alloc(mesh->vertexCount * 3, "d3_anim:CalculateAnimNormals");
		if (*(int*) (frame + 0xbc) != 0) {
			for (vertex_or_face_index = 0; vertex_or_face_index < anim->vertex_count; vertex_or_face_index++) {
				points[vertex_or_face_index * 4 + 0] =
					*(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12);
				points[vertex_or_face_index * 4 + 1] =
					*(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 4) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12 + 4);
				points[vertex_or_face_index * 4 + 2] =
					*(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 8) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12 + 8);
			}
		}
		else {
			for (vertex_or_face_index = 0; vertex_or_face_index < anim->vertex_count; vertex_or_face_index++) {
				working_vector[0] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + vertex_or_face_index * 3) *
										*(float*) (frame + 0x14) +
									*(float*) (frame + 0x08);
				working_vector[1] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + vertex_or_face_index * 3 + 1) *
										*(float*) (frame + 0x18) +
									*(float*) (frame + 0x0c);
				working_vector[2] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + vertex_or_face_index * 3 + 2) *
										*(float*) (frame + 0x1c) +
									*(float*) (frame + 0x10);
				points[vertex_or_face_index * 4 + 0] =
					working_vector[0] + *(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE);
				points[vertex_or_face_index * 4 + 1] =
					working_vector[1] + *(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 4);
				points[vertex_or_face_index * 4 + 2] =
					working_vector[2] + *(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 8);
			}
		}
		*(float*) (frame + 0x38) = mesh->f_1d4 - d3_GetMaxVertexDistance(points, mesh->vertexCount);
		for (vertex_or_face_index = 0; vertex_or_face_index < mesh->triangleCount; vertex_or_face_index++) {
			d3_CalculateTriangleNormal(
				points + *(MESH_INDEX*) (mesh->MESH_TRIANGLES + vertex_or_face_index * MESH_TRIANGLE_SIZE +
										 MESH_TRIANGLE_INDEX(0)) *
							 4,
				points + *(MESH_INDEX*) (mesh->MESH_TRIANGLES + vertex_or_face_index * MESH_TRIANGLE_SIZE +
										 MESH_TRIANGLE_INDEX(1)) *
							 4,
				points + *(MESH_INDEX*) (mesh->MESH_TRIANGLES + vertex_or_face_index * MESH_TRIANGLE_SIZE +
										 MESH_TRIANGLE_INDEX(2)) *
							 4,
				normals + vertex_or_face_index * 4
			);
		}
		bounds_min.x = 1e+10f;
		bounds_min.y = 1e+10f;
		bounds_min.z = 1e+10f;
		bounds_max.x = -1e+10f;
		bounds_max.y = -1e+10f;
		bounds_max.z = -1e+10f;
		for (vertex_or_face_index = 0; vertex_or_face_index < anim->vertex_count; vertex_or_face_index++) {
			if (!(points[vertex_or_face_index * 4 + 0] > bounds_min.x)) {
				bounds_min.x = (points[vertex_or_face_index * 4 + 0]);
			}
			if (!(points[vertex_or_face_index * 4 + 1] > bounds_min.y)) {
				bounds_min.y = (points[vertex_or_face_index * 4 + 1]);
			}
			if (!(points[vertex_or_face_index * 4 + 2] > bounds_min.z)) {
				bounds_min.z = (points[vertex_or_face_index * 4 + 2]);
			}
			if (!(points[vertex_or_face_index * 4 + 0] < bounds_max.x)) {
				bounds_max.x = (points[vertex_or_face_index * 4 + 0]);
			}
			if (!(points[vertex_or_face_index * 4 + 1] < bounds_max.y)) {
				bounds_max.y = (points[vertex_or_face_index * 4 + 1]);
			}
			if (!(points[vertex_or_face_index * 4 + 2] < bounds_max.z)) {
				bounds_max.z = (points[vertex_or_face_index * 4 + 2]);
			}
			working_vector[0] = 0.0f;
			working_vector[1] = 0.0f;
			working_vector[2] = 0.0f;
			for (adjacent_face_index = 0; adjacent_face_index < mesh->triangleCount; adjacent_face_index++) {
				if (*(MESH_INDEX*) (mesh->MESH_TRIANGLES + adjacent_face_index * MESH_TRIANGLE_SIZE +
									MESH_TRIANGLE_INDEX(0)) == vertex_or_face_index ||
					*(MESH_INDEX*) (mesh->MESH_TRIANGLES + adjacent_face_index * MESH_TRIANGLE_SIZE +
									MESH_TRIANGLE_INDEX(1)) == vertex_or_face_index ||
					*(MESH_INDEX*) (mesh->MESH_TRIANGLES + adjacent_face_index * MESH_TRIANGLE_SIZE +
									MESH_TRIANGLE_INDEX(2)) == vertex_or_face_index) {
					working_vector[0] = working_vector[0] + normals[adjacent_face_index * 4 + 0];
					working_vector[1] = working_vector[1] + normals[adjacent_face_index * 4 + 1];
					working_vector[2] = working_vector[2] + normals[adjacent_face_index * 4 + 2];
				}
			}
			d3_NormalizeVector(working_vector);
			working_vector[0] = working_vector[0] + 1.0f;
			working_vector[1] = working_vector[1] + 1.0f;
			working_vector[2] = working_vector[2] + 1.0f;
			*(char*) (*(int*) (frame + 0xb8) + vertex_or_face_index * 3 + 0) = (working_vector[0] * 127.5);
			*(char*) (*(int*) (frame + 0xb8) + vertex_or_face_index * 3 + 1) = (working_vector[1] * 127.5);
			*(char*) (*(int*) (frame + 0xb8) + vertex_or_face_index * 3 + 2) = (working_vector[2] * 127.5);
		}
		*(float*) (frame + 0x3c) = bounds_min.x;
		*(float*) (frame + 0x40) = bounds_min.y;
		*(float*) (frame + 0x44) = bounds_min.z;
		*(float*) (frame + 0x48) = bounds_max.x;
		*(float*) (frame + 0x4c) = bounds_max.y;
		*(float*) (frame + 0x50) = bounds_max.z;
	}
	m_FreeTracked(normals);
	m_FreeTracked(points);
	frame_bounds = m_alloc(anim->frame_count << 5, "d3_anim:CalculateAnimNormals(bbox_points)");
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		frame_bounds[frame_index * 8 + 0] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x3c);
		frame_bounds[frame_index * 8 + 1] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x40);
		frame_bounds[frame_index * 8 + 2] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x44);
		frame_bounds[frame_index * 8 + 4] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x48);
		frame_bounds[frame_index * 8 + 5] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x4c);
		frame_bounds[frame_index * 8 + 6] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x50);
	}
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		if (frame_index > 0) {
			frame_bounds[frame_index * 8 + 0] =
				(double) frame_bounds[frame_index * 8 + 0] <
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 - 0x84)
					? frame_bounds[frame_index * 8 + 0]
					: *(float*) (anim->frame_data + frame_index * 0xc0 - 0x84);
			frame_bounds[frame_index * 8 + 1] =
				(double) frame_bounds[frame_index * 8 + 1] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x80)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x80);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x7c)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x7c);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x78)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x78);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x74)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x74);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x70)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x70);
		}
		if (frame_index < anim->frame_count - 1) {
			frame_bounds[frame_index * 8 + 0] =
				(double) frame_bounds[frame_index * 8 + 0] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0xfc)
					? frame_bounds[frame_index * 8 + 0]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0xfc);
			frame_bounds[frame_index * 8 + 1] =
				(double) frame_bounds[frame_index * 8 + 1] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x100)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x100);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x104)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x104);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x108)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x108);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x10c)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x10c);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x110)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x110);
		}
	}
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x3c) = frame_bounds[frame_index * 8 + 0];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x40) = frame_bounds[frame_index * 8 + 1];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x44) = frame_bounds[frame_index * 8 + 2];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x48) = frame_bounds[frame_index * 8 + 4];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x4c) = frame_bounds[frame_index * 8 + 5];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x50) = frame_bounds[frame_index * 8 + 6];
	}

	m_FreeTracked(frame_bounds);
}
