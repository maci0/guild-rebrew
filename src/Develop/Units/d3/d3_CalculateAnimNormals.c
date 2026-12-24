#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_mesh.h"

#include <math.h>

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} D3_DISTANCE_VERTEX;

float d3_GetMaxVertexDistance(D3_DISTANCE_VERTEX* vertices, int vertex_count);

#include "Develop/Units/m_alloc/m_alloc.h"
void d3_NormalizeVector(float*);
void d3_CalculateTriangleNormal(float*, float*, float*, float*);
/* Inferred name; native Gold mesh layout uses full-width face indices. */

/* ADDRESS: GOLD 0x00434d60 */
/* ADDRESS: GOLDDE 0x00434d60 */
void d3_CalculateAnimNormals(void* animArg, void* meshArg)
{
	float* points;
	float* normals;
	float* frame_bounds;
	char* frame;
	float bounds_min[4];
	float bounds_max[4];
	float working_vector[4];
	int frame_index;
	int vertex_or_face_index;
	int adjacent_face_index;
	int frame_size;

	points = m_alloc(((D3_MESH*) meshArg)->vertexCount << 4, "d3_anim:CalculateAnimNormals(points)");
	normals = m_alloc(((D3_MESH*) meshArg)->triangleCount << 4, "d3_anim:CalculateAnimNormals(normals)");
	frame_size = 0xc0;
	for (frame_index = 0; frame_index < ((D3_ANIM*) animArg)->frame_count; frame_index++) {
		frame = ((D3_ANIM*) animArg)->frame_data + frame_index * frame_size;
		*(int*) (frame + 0xb8) = (int) m_alloc(((D3_MESH*) meshArg)->vertexCount * 3, "d3_anim:CalculateAnimNormals");
		if (*(int*) (frame + 0xbc) != 0) {
			for (vertex_or_face_index = 0; vertex_or_face_index < ((D3_ANIM*) animArg)->vertex_count;
				 vertex_or_face_index++) {
				points[vertex_or_face_index * 4 + 0] =
					*(float*) (((D3_MESH*) meshArg)->f_40 + vertex_or_face_index * 0x18) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12);
				points[vertex_or_face_index * 4 + 1] =
					*(float*) (((D3_MESH*) meshArg)->f_40 + vertex_or_face_index * 0x18 + 4) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12 + 4);
				points[vertex_or_face_index * 4 + 2] =
					*(float*) (((D3_MESH*) meshArg)->f_40 + vertex_or_face_index * 0x18 + 8) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12 + 8);
			}
		}
		else {
			for (vertex_or_face_index = 0; vertex_or_face_index < ((D3_ANIM*) animArg)->vertex_count;
				 vertex_or_face_index++) {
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
					working_vector[0] + *(float*) (((D3_MESH*) meshArg)->f_40 + vertex_or_face_index * 0x18);
				points[vertex_or_face_index * 4 + 1] =
					working_vector[1] + *(float*) (((D3_MESH*) meshArg)->f_40 + vertex_or_face_index * 0x18 + 4);
				points[vertex_or_face_index * 4 + 2] =
					working_vector[2] + *(float*) (((D3_MESH*) meshArg)->f_40 + vertex_or_face_index * 0x18 + 8);
			}
		}
		*(float*) (frame + 0x38) =
			((D3_MESH*) meshArg)->f_1d4 -
			d3_GetMaxVertexDistance((D3_DISTANCE_VERTEX*) points, ((D3_MESH*) meshArg)->vertexCount);
		for (vertex_or_face_index = 0; vertex_or_face_index < ((D3_MESH*) meshArg)->triangleCount;
			 vertex_or_face_index++) {
			d3_CalculateTriangleNormal(
				points + *(int*) (((D3_MESH*) meshArg)->f_48 + vertex_or_face_index * 0x38 + 0x18) * 4,
				points + *(int*) (((D3_MESH*) meshArg)->f_48 + vertex_or_face_index * 0x38 + 0x1c) * 4,
				points + *(int*) (((D3_MESH*) meshArg)->f_48 + vertex_or_face_index * 0x38 + 0x20) * 4,
				normals + vertex_or_face_index * 4
			);
		}
		bounds_min[0] = 1e+10f;
		bounds_min[1] = 1e+10f;
		bounds_min[2] = 1e+10f;
		bounds_max[0] = -1e+10f;
		bounds_max[1] = -1e+10f;
		bounds_max[2] = -1e+10f;
		for (vertex_or_face_index = 0; vertex_or_face_index < ((D3_ANIM*) animArg)->vertex_count;
			 vertex_or_face_index++) {
			if (!(points[vertex_or_face_index * 4 + 0] > bounds_min[0])) {
				bounds_min[0] = (vertex_or_face_index, points[vertex_or_face_index * 4 + 0]);
			}
			if (!(points[vertex_or_face_index * 4 + 1] > bounds_min[1])) {
				bounds_min[1] = (vertex_or_face_index, points[vertex_or_face_index * 4 + 1]);
			}
			if (!(points[vertex_or_face_index * 4 + 2] > bounds_min[2])) {
				bounds_min[2] = (vertex_or_face_index, points[vertex_or_face_index * 4 + 2]);
			}
			if (!(points[vertex_or_face_index * 4 + 0] < bounds_max[0])) {
				bounds_max[0] = (vertex_or_face_index, points[vertex_or_face_index * 4 + 0]);
			}
			if (!(points[vertex_or_face_index * 4 + 1] < bounds_max[1])) {
				bounds_max[1] = (vertex_or_face_index, points[vertex_or_face_index * 4 + 1]);
			}
			if (!(points[vertex_or_face_index * 4 + 2] < bounds_max[2])) {
				bounds_max[2] = (vertex_or_face_index, points[vertex_or_face_index * 4 + 2]);
			}
			working_vector[0] = 0.0f;
			working_vector[1] = 0.0f;
			working_vector[2] = 0.0f;
			for (adjacent_face_index = 0; adjacent_face_index < ((D3_MESH*) meshArg)->triangleCount;
				 adjacent_face_index++) {
				if (*(int*) (((D3_MESH*) meshArg)->f_48 + adjacent_face_index * 0x38 + 0x18) == vertex_or_face_index ||
					*(int*) (((D3_MESH*) meshArg)->f_48 + adjacent_face_index * 0x38 + 0x1c) == vertex_or_face_index ||
					*(int*) (((D3_MESH*) meshArg)->f_48 + adjacent_face_index * 0x38 + 0x20) == vertex_or_face_index) {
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
		*(float*) (frame + 0x3c) = bounds_min[0];
		*(float*) (frame + 0x40) = bounds_min[1];
		*(float*) (frame + 0x44) = bounds_min[2];
		*(float*) (frame + 0x48) = bounds_max[0];
		*(float*) (frame + 0x4c) = bounds_max[1];
		*(float*) (frame + 0x50) = bounds_max[2];
	}
	m_FreeTracked(normals);
	m_FreeTracked(points);
	frame_bounds = m_alloc(((D3_ANIM*) animArg)->frame_count << 5, "d3_anim:CalculateAnimNormals(bbox_points)");
	for (frame_index = 0; frame_index < ((D3_ANIM*) animArg)->frame_count; frame_index++) {
		frame_bounds[frame_index * 8 + 0] = *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x3c);
		frame_bounds[frame_index * 8 + 1] = *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x40);
		frame_bounds[frame_index * 8 + 2] = *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x44);
		frame_bounds[frame_index * 8 + 4] = *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x48);
		frame_bounds[frame_index * 8 + 5] = *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x4c);
		frame_bounds[frame_index * 8 + 6] = *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x50);
	}
	for (frame_index = 0; frame_index < ((D3_ANIM*) animArg)->frame_count; frame_index++) {
		if (frame_index > 0) {
			frame_bounds[frame_index * 8 + 0] =
				(double) frame_bounds[frame_index * 8 + 0] <
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 - 0x84)
					? frame_bounds[frame_index * 8 + 0]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 - 0x84);
			frame_bounds[frame_index * 8 + 1] =
				(double) frame_bounds[frame_index * 8 + 1] <
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x80)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x80);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x7c)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x7c);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x78)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x78);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x74)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x74);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x70)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size - 0x70);
		}
		if (frame_index < ((D3_ANIM*) animArg)->frame_count - 1) {
			frame_bounds[frame_index * 8 + 0] =
				(double) frame_bounds[frame_index * 8 + 0] <
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0xfc)
					? frame_bounds[frame_index * 8 + 0]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0xfc);
			frame_bounds[frame_index * 8 + 1] =
				(double) frame_bounds[frame_index * 8 + 1] <
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x100)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x100);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x104)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x104);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x108)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x108);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x10c)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x10c);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x110)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * frame_size + 0x110);
		}
	}
	for (frame_index = 0; frame_index < ((D3_ANIM*) animArg)->frame_count; frame_index++) {
		*(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x3c) = frame_bounds[frame_index * 8 + 0];
		*(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x40) = frame_bounds[frame_index * 8 + 1];
		*(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x44) = frame_bounds[frame_index * 8 + 2];
		*(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x48) = frame_bounds[frame_index * 8 + 4];
		*(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x4c) = frame_bounds[frame_index * 8 + 5];
		*(float*) (((D3_ANIM*) animArg)->frame_data + frame_index * 0xc0 + 0x50) = frame_bounds[frame_index * 8 + 6];
	}

	m_FreeTracked(frame_bounds);
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* Attested .data literals for the m_alloc tags below; no canonical header. */

extern float d3_GetMaxVertexDistance(float* v, int n);

/* ADDRESS: GOLDTL 0x00434ba0 */
/* ADDRESS: GOLDDETL 0x0042e160 */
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
	unsigned short* triangle_vertex_indices;

	points = m_alloc(mesh->vertexCount << 4, "d3_anim:CalculateAnimNormals(points)");
	normals = m_alloc(mesh->triangleCount << 4, "d3_anim:CalculateAnimNormals(normals)");
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		frame = anim->frame_data + frame_index * 0xc0;
		*(int*) (frame + 0xb8) = (int) m_alloc(mesh->vertexCount * 3, "d3_anim:CalculateAnimNormals");
		if (*(int*) (frame + 0xbc) != 0) {
			for (vertex_or_face_index = 0; vertex_or_face_index < anim->vertex_count; vertex_or_face_index++) {
				points[vertex_or_face_index * 4 + 0] = *(float*) (mesh->vertexPositions + vertex_or_face_index * 12) +
													   *(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12);
				points[vertex_or_face_index * 4 + 1] =
					*(float*) (mesh->vertexPositions + vertex_or_face_index * 12 + 4) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12 + 4);
				points[vertex_or_face_index * 4 + 2] =
					*(float*) (mesh->vertexPositions + vertex_or_face_index * 12 + 8) +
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
					working_vector[0] + *(float*) (mesh->vertexPositions + vertex_or_face_index * 12);
				points[vertex_or_face_index * 4 + 1] =
					working_vector[1] + *(float*) (mesh->vertexPositions + vertex_or_face_index * 12 + 4);
				points[vertex_or_face_index * 4 + 2] =
					working_vector[2] + *(float*) (mesh->vertexPositions + vertex_or_face_index * 12 + 8);
			}
		}
		*(float*) (frame + 0x38) = mesh->f_1d4 - d3_GetMaxVertexDistance(points, mesh->vertexCount);
		for (vertex_or_face_index = 0; vertex_or_face_index < mesh->triangleCount; vertex_or_face_index++) {
			d3_CalculateTriangleNormal(
				points + *(unsigned short*) (mesh->triangleIndices + vertex_or_face_index * 6) * 4,
				points + *(unsigned short*) (mesh->triangleIndices + vertex_or_face_index * 6 + 2) * 4,
				points + *(unsigned short*) (mesh->triangleIndices + vertex_or_face_index * 6 + 4) * 4,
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
				triangle_vertex_indices = (unsigned short*) (mesh->triangleIndices + adjacent_face_index * 6);
				if (triangle_vertex_indices[0] == vertex_or_face_index ||
					triangle_vertex_indices[1] == vertex_or_face_index ||
					triangle_vertex_indices[2] == vertex_or_face_index) {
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
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 - 0x80)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (anim->frame_data + frame_index * 0xc0 - 0x80);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 - 0x7c)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (anim->frame_data + frame_index * 0xc0 - 0x7c);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 - 0x78)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (anim->frame_data + frame_index * 0xc0 - 0x78);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 - 0x74)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (anim->frame_data + frame_index * 0xc0 - 0x74);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 - 0x70)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (anim->frame_data + frame_index * 0xc0 - 0x70);
		}
		if (frame_index < anim->frame_count - 1) {
			frame_bounds[frame_index * 8 + 0] =
				(double) frame_bounds[frame_index * 8 + 0] <
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 + 0xfc)
					? frame_bounds[frame_index * 8 + 0]
					: *(float*) (anim->frame_data + frame_index * 0xc0 + 0xfc);
			frame_bounds[frame_index * 8 + 1] =
				(double) frame_bounds[frame_index * 8 + 1] <
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 + 0x100)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (anim->frame_data + frame_index * 0xc0 + 0x100);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 + 0x104)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (anim->frame_data + frame_index * 0xc0 + 0x104);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 + 0x108)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (anim->frame_data + frame_index * 0xc0 + 0x108);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 + 0x10c)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (anim->frame_data + frame_index * 0xc0 + 0x10c);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 + 0x110)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (anim->frame_data + frame_index * 0xc0 + 0x110);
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
#endif
