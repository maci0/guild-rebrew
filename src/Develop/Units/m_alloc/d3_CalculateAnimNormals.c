#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* Attested .data literals for the m_alloc tags below; no canonical header. */
extern char str_d3_anim_CalculateAnimNormals_bbox_points[];
extern char str_d3_anim_CalculateAnimNormals[];
extern char str_d3_anim_CalculateAnimNormals_normals[];
extern char str_d3_anim_CalculateAnimNormals_points[];
extern double dbl_127_5;

extern float d3_GetMaxVertexDistance(float* v, int n);

/* ADDRESS: GOLDTL 0x00434ba0 */
/* ADDRESS: GOLDDE 0x0042e160 */
void d3_CalculateAnimNormals(D3_ANIM* anim, D3_MESH* mesh)
{
	float* points;
	float* normals;
	float* bbox;
	char* frame;
	float pmin[4];
	float pmax[4];
	float sum[4];
	int i;
	int j;
	int k;
	unsigned short* tri;

	points = m_alloc(mesh->vertexCount << 4, str_d3_anim_CalculateAnimNormals_points);
	normals = m_alloc(mesh->triangleCount << 4, str_d3_anim_CalculateAnimNormals_normals);
	for (i = 0; i < anim->frame_count; i++) {
		frame = anim->frame_data + i * 0xc0;
		*(int*) (frame + 0xb8) = (int) m_alloc(mesh->vertexCount * 3, str_d3_anim_CalculateAnimNormals);
		if (*(int*) (frame + 0xbc) != 0) {
			for (j = 0; j < anim->vertex_count; j++) {
				points[j * 4 + 0] =
					*(float*) (mesh->vertexPositions + j * 12) + *(float*) (*(int*) (frame + 0xbc) + j * 12);
				points[j * 4 + 1] =
					*(float*) (mesh->vertexPositions + j * 12 + 4) + *(float*) (*(int*) (frame + 0xbc) + j * 12 + 4);
				points[j * 4 + 2] =
					*(float*) (mesh->vertexPositions + j * 12 + 8) + *(float*) (*(int*) (frame + 0xbc) + j * 12 + 8);
			}
		}
		else {
			for (j = 0; j < anim->vertex_count; j++) {
				sum[0] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + j * 3) * *(float*) (frame + 0x14) +
						 *(float*) (frame + 0x08);
				sum[1] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + j * 3 + 1) * *(float*) (frame + 0x18) +
						 *(float*) (frame + 0x0c);
				sum[2] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + j * 3 + 2) * *(float*) (frame + 0x1c) +
						 *(float*) (frame + 0x10);
				points[j * 4 + 0] = sum[0] + *(float*) (mesh->vertexPositions + j * 12);
				points[j * 4 + 1] = sum[1] + *(float*) (mesh->vertexPositions + j * 12 + 4);
				points[j * 4 + 2] = sum[2] + *(float*) (mesh->vertexPositions + j * 12 + 8);
			}
		}
		*(float*) (frame + 0x38) = mesh->f_1d4 - d3_GetMaxVertexDistance(points, mesh->vertexCount);
		for (j = 0; j < mesh->triangleCount; j++) {
			d3_CalculateTriangleNormal(
				points + *(unsigned short*) (mesh->triangleIndices + j * 6) * 4,
				points + *(unsigned short*) (mesh->triangleIndices + j * 6 + 2) * 4,
				points + *(unsigned short*) (mesh->triangleIndices + j * 6 + 4) * 4,
				normals + j * 4
			);
		}
		pmin[0] = 1e+10f;
		pmin[1] = 1e+10f;
		pmin[2] = 1e+10f;
		pmax[0] = -1e+10f;
		pmax[1] = -1e+10f;
		pmax[2] = -1e+10f;
		for (j = 0; j < anim->vertex_count; j++) {
			if (!(points[j * 4 + 0] > pmin[0])) {
				pmin[0] = points[j * 4 + 0];
			}
			if (!(points[j * 4 + 1] > pmin[1])) {
				pmin[1] = points[j * 4 + 1];
			}
			if (!(points[j * 4 + 2] > pmin[2])) {
				pmin[2] = points[j * 4 + 2];
			}
			if (!(points[j * 4 + 0] < pmax[0])) {
				pmax[0] = points[j * 4 + 0];
			}
			if (!(points[j * 4 + 1] < pmax[1])) {
				pmax[1] = points[j * 4 + 1];
			}
			if (!(points[j * 4 + 2] < pmax[2])) {
				pmax[2] = points[j * 4 + 2];
			}
			sum[0] = 0.0f;
			sum[1] = 0.0f;
			sum[2] = 0.0f;
			for (k = 0; k < mesh->triangleCount; k++) {
				tri = (unsigned short*) (mesh->triangleIndices + k * 6);
				if (tri[0] == j || tri[1] == j || tri[2] == j) {
					sum[0] = sum[0] + normals[k * 4 + 0];
					sum[1] = sum[1] + normals[k * 4 + 1];
					sum[2] = sum[2] + normals[k * 4 + 2];
				}
			}
			d3_NormalizeVector(sum);
			sum[0] = sum[0] + 1.0f;
			sum[1] = sum[1] + 1.0f;
			sum[2] = sum[2] + 1.0f;
			*(char*) (*(int*) (frame + 0xb8) + j * 3 + 0) = (sum[0] * dbl_127_5);
			*(char*) (*(int*) (frame + 0xb8) + j * 3 + 1) = (sum[1] * dbl_127_5);
			*(char*) (*(int*) (frame + 0xb8) + j * 3 + 2) = (sum[2] * dbl_127_5);
		}
		*(float*) (frame + 0x3c) = pmin[0];
		*(float*) (frame + 0x40) = pmin[1];
		*(float*) (frame + 0x44) = pmin[2];
		*(float*) (frame + 0x48) = pmax[0];
		*(float*) (frame + 0x4c) = pmax[1];
		*(float*) (frame + 0x50) = pmax[2];
	}
	m_FreeTracked(normals);
	m_FreeTracked(points);
	bbox = m_alloc(anim->frame_count << 5, str_d3_anim_CalculateAnimNormals_bbox_points);
	for (i = 0; i < anim->frame_count; i++) {
		bbox[i * 8 + 0] = *(float*) (anim->frame_data + i * 0xc0 + 0x3c);
		bbox[i * 8 + 1] = *(float*) (anim->frame_data + i * 0xc0 + 0x40);
		bbox[i * 8 + 2] = *(float*) (anim->frame_data + i * 0xc0 + 0x44);
		bbox[i * 8 + 4] = *(float*) (anim->frame_data + i * 0xc0 + 0x48);
		bbox[i * 8 + 5] = *(float*) (anim->frame_data + i * 0xc0 + 0x4c);
		bbox[i * 8 + 6] = *(float*) (anim->frame_data + i * 0xc0 + 0x50);
	}
	for (i = 0; i < anim->frame_count; i++) {
		if (i > 0) {
			bbox[i * 8 + 0] = (double) bbox[i * 8 + 0] < (double) *(float*) (anim->frame_data + i * 0xc0 - 0x84)
								  ? bbox[i * 8 + 0]
								  : *(float*) (anim->frame_data + i * 0xc0 - 0x84);
			bbox[i * 8 + 1] = (double) bbox[i * 8 + 1] < (double) *(float*) (anim->frame_data + i * 0xc0 - 0x80)
								  ? bbox[i * 8 + 1]
								  : *(float*) (anim->frame_data + i * 0xc0 - 0x80);
			bbox[i * 8 + 2] = (double) bbox[i * 8 + 2] < (double) *(float*) (anim->frame_data + i * 0xc0 - 0x7c)
								  ? bbox[i * 8 + 2]
								  : *(float*) (anim->frame_data + i * 0xc0 - 0x7c);
			bbox[i * 8 + 4] = (double) bbox[i * 8 + 4] > (double) *(float*) (anim->frame_data + i * 0xc0 - 0x78)
								  ? bbox[i * 8 + 4]
								  : *(float*) (anim->frame_data + i * 0xc0 - 0x78);
			bbox[i * 8 + 5] = (double) bbox[i * 8 + 5] > (double) *(float*) (anim->frame_data + i * 0xc0 - 0x74)
								  ? bbox[i * 8 + 5]
								  : *(float*) (anim->frame_data + i * 0xc0 - 0x74);
			bbox[i * 8 + 6] = (double) bbox[i * 8 + 6] > (double) *(float*) (anim->frame_data + i * 0xc0 - 0x70)
								  ? bbox[i * 8 + 6]
								  : *(float*) (anim->frame_data + i * 0xc0 - 0x70);
		}
		if (i < anim->frame_count - 1) {
			bbox[i * 8 + 0] = (double) bbox[i * 8 + 0] < (double) *(float*) (anim->frame_data + i * 0xc0 + 0xfc)
								  ? bbox[i * 8 + 0]
								  : *(float*) (anim->frame_data + i * 0xc0 + 0xfc);
			bbox[i * 8 + 1] = (double) bbox[i * 8 + 1] < (double) *(float*) (anim->frame_data + i * 0xc0 + 0x100)
								  ? bbox[i * 8 + 1]
								  : *(float*) (anim->frame_data + i * 0xc0 + 0x100);
			bbox[i * 8 + 2] = (double) bbox[i * 8 + 2] < (double) *(float*) (anim->frame_data + i * 0xc0 + 0x104)
								  ? bbox[i * 8 + 2]
								  : *(float*) (anim->frame_data + i * 0xc0 + 0x104);
			bbox[i * 8 + 4] = (double) bbox[i * 8 + 4] > (double) *(float*) (anim->frame_data + i * 0xc0 + 0x108)
								  ? bbox[i * 8 + 4]
								  : *(float*) (anim->frame_data + i * 0xc0 + 0x108);
			bbox[i * 8 + 5] = (double) bbox[i * 8 + 5] > (double) *(float*) (anim->frame_data + i * 0xc0 + 0x10c)
								  ? bbox[i * 8 + 5]
								  : *(float*) (anim->frame_data + i * 0xc0 + 0x10c);
			bbox[i * 8 + 6] = (double) bbox[i * 8 + 6] > (double) *(float*) (anim->frame_data + i * 0xc0 + 0x110)
								  ? bbox[i * 8 + 6]
								  : *(float*) (anim->frame_data + i * 0xc0 + 0x110);
		}
	}
	for (i = 0; i < anim->frame_count; i++) {
		*(float*) (anim->frame_data + i * 0xc0 + 0x3c) = bbox[i * 8 + 0];
		*(float*) (anim->frame_data + i * 0xc0 + 0x40) = bbox[i * 8 + 1];
		*(float*) (anim->frame_data + i * 0xc0 + 0x44) = bbox[i * 8 + 2];
		*(float*) (anim->frame_data + i * 0xc0 + 0x48) = bbox[i * 8 + 4];
		*(float*) (anim->frame_data + i * 0xc0 + 0x4c) = bbox[i * 8 + 5];
		*(float*) (anim->frame_data + i * 0xc0 + 0x50) = bbox[i * 8 + 6];
	}

	m_FreeTracked(bbox);
}
