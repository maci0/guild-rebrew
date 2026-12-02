


#include <math.h>

// SIZE 0x10
typedef struct {
	float x;
	float y;
	float z;
	float w;
} V4353b0;



/* ADDRESS: GOLDDE 0x0042e970 */
float __cdecl d3_GetMaxVertexDistance(V4353b0* v, int n)
{
	float best;
	float d;
	int i;

	best = (-1.0f);
	for (i = 0; i < n; i++) {
		d = v[i].x * v[i].x + v[i].z * v[i].z + v[i].y * v[i].y;
		if (!(best > d)) {
			best = d;
		}
	}
	return (float) sqrt(best);
}

#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl d3_NormalizeVector(float*);
void __cdecl d3_CalculateTriangleNormal(float*, float*, float*, float*);
/* Inferred name; native Gold mesh layout uses full-width face indices. */
/* ADDRESS: GOLD 0x00434d60 */
void __cdecl d3_BuildMorphFrameNormals(char* anim, char* mesh)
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

	points = (float*) m_alloc(*(int*) (mesh + 0x44) << 4, (char*)0x5f9404);
	normals = (float*) m_alloc(*(int*) (mesh + 0x4c) << 4, (char*)0x5f93dc);
	for (i = 0; i < *(int*) (anim + 0x148); i++) {
		frame = *(char**) (anim + 0x15c) + i * 0xc0;
		*(int*) (frame + 0xb8) = (int) m_alloc(*(int*) (mesh + 0x44) * 3, (char*)0x5f93bc);
		if (*(int*) (frame + 0xbc) != 0) {
			for (j = 0; j < *(int*) (anim + 0x140); j++) {
				points[j * 4 + 0] = *(float*) (*(int*) (mesh + 0x40) + j * 0x18)
					+ *(float*) (*(int*) (frame + 0xbc) + j * 12);
				points[j * 4 + 1] = *(float*) (*(int*) (mesh + 0x40) + j * 0x18 + 4)
					+ *(float*) (*(int*) (frame + 0xbc) + j * 12 + 4);
				points[j * 4 + 2] = *(float*) (*(int*) (mesh + 0x40) + j * 0x18 + 8)
					+ *(float*) (*(int*) (frame + 0xbc) + j * 12 + 8);
			}
		}
		else {
			for (j = 0; j < *(int*) (anim + 0x140); j++) {
				sum[0] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + j * 3)
					* *(float*) (frame + 0x14) + *(float*) (frame + 0x08);
				sum[1] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + j * 3 + 1)
					* *(float*) (frame + 0x18) + *(float*) (frame + 0x0c);
				sum[2] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + j * 3 + 2)
					* *(float*) (frame + 0x1c) + *(float*) (frame + 0x10);
				points[j * 4 + 0] = sum[0] + *(float*) (*(int*) (mesh + 0x40) + j * 0x18);
				points[j * 4 + 1] = sum[1] + *(float*) (*(int*) (mesh + 0x40) + j * 0x18 + 4);
				points[j * 4 + 2] = sum[2] + *(float*) (*(int*) (mesh + 0x40) + j * 0x18 + 8);
			}
		}
		*(float*) (frame + 0x38) = *(float*) (mesh + 0x1d4)
			- d3_GetMaxVertexDistance((V4353b0*)points, *(int*) (mesh + 0x44));
		for (j = 0; j < *(int*) (mesh + 0x4c); j++) {
			d3_CalculateTriangleNormal(
				points + *(int*) (*(int*) (mesh + 0x48) + j * 0x38 + 0x18) * 4,
				points + *(int*) (*(int*) (mesh + 0x48) + j * 0x38 + 0x1c) * 4,
				points + *(int*) (*(int*) (mesh + 0x48) + j * 0x38 + 0x20) * 4,
				normals + j * 4);
		}
		pmin[0] = 1e+10f;
		pmin[1] = 1e+10f;
		pmin[2] = 1e+10f;
		pmax[0] = -1e+10f;
		pmax[1] = -1e+10f;
		pmax[2] = -1e+10f;
		for (j = 0; j < *(int*) (anim + 0x140); j++) {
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
			for (k = 0; k < *(int*) (mesh + 0x4c); k++) {
				int* tri = (int*) (*(int*) (mesh + 0x48) + k * 0x38 + 0x18);

				if (tri[0] == j || tri[1] == j || tri[2] == j) {
					sum[0] = sum[0] + normals[k * 4 + 0];
					sum[1] = sum[1] + normals[k * 4 + 1];
					sum[2] = sum[2] + normals[k * 4 + 2];
				}
			}
			d3_NormalizeVector(sum);
			sum[0] = sum[0] + (*(float*)0x5eb780);
			sum[1] = sum[1] + (*(float*)0x5eb780);
			sum[2] = sum[2] + (*(float*)0x5eb780);
			*(char*) (*(int*) (frame + 0xb8) + j * 3 + 0) = (char) (sum[0] * (*(double*)0x5eba78));
			*(char*) (*(int*) (frame + 0xb8) + j * 3 + 1) = (char) (sum[1] * (*(double*)0x5eba78));
			*(char*) (*(int*) (frame + 0xb8) + j * 3 + 2) = (char) (sum[2] * (*(double*)0x5eba78));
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
	bbox = (float*) m_alloc(*(int*) (anim + 0x148) << 5, (char*)0x5f9390);
	for (i = 0; i < *(int*) (anim + 0x148); i++) {
		bbox[i * 8 + 0] = *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x3c);
		bbox[i * 8 + 1] = *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x40);
		bbox[i * 8 + 2] = *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x44);
		bbox[i * 8 + 4] = *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x48);
		bbox[i * 8 + 5] = *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x4c);
		bbox[i * 8 + 6] = *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x50);
	}
	for (i = 0; i < *(int*) (anim + 0x148); i++) {
		if (i > 0) {
			bbox[i * 8 + 0] =
			    (double) bbox[i * 8 + 0] < (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x84) ?
			    bbox[i * 8 + 0] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x84);
			bbox[i * 8 + 1] =
			    (double) bbox[i * 8 + 1] < (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x80) ?
			    bbox[i * 8 + 1] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x80);
			bbox[i * 8 + 2] =
			    (double) bbox[i * 8 + 2] < (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x7c) ?
			    bbox[i * 8 + 2] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x7c);
			bbox[i * 8 + 4] =
			    (double) bbox[i * 8 + 4] > (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x78) ?
			    bbox[i * 8 + 4] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x78);
			bbox[i * 8 + 5] =
			    (double) bbox[i * 8 + 5] > (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x74) ?
			    bbox[i * 8 + 5] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x74);
			bbox[i * 8 + 6] =
			    (double) bbox[i * 8 + 6] > (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x70) ?
			    bbox[i * 8 + 6] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 - 0x70);
		}
		if (i < *(int*) (anim + 0x148) - 1) {
			bbox[i * 8 + 0] =
			    (double) bbox[i * 8 + 0] < (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0xfc) ?
			    bbox[i * 8 + 0] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0xfc);
			bbox[i * 8 + 1] =
			    (double) bbox[i * 8 + 1] < (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x100) ?
			    bbox[i * 8 + 1] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x100);
			bbox[i * 8 + 2] =
			    (double) bbox[i * 8 + 2] < (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x104) ?
			    bbox[i * 8 + 2] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x104);
			bbox[i * 8 + 4] =
			    (double) bbox[i * 8 + 4] > (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x108) ?
			    bbox[i * 8 + 4] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x108);
			bbox[i * 8 + 5] =
			    (double) bbox[i * 8 + 5] > (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x10c) ?
			    bbox[i * 8 + 5] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x10c);
			bbox[i * 8 + 6] =
			    (double) bbox[i * 8 + 6] > (double) *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x110) ?
			    bbox[i * 8 + 6] : *(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x110);
		}
	}
	for (i = 0; i < *(int*) (anim + 0x148); i++) {
		*(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x3c) = bbox[i * 8 + 0];
		*(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x40) = bbox[i * 8 + 1];
		*(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x44) = bbox[i * 8 + 2];
		*(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x48) = bbox[i * 8 + 4];
		*(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x4c) = bbox[i * 8 + 5];
		*(float*) (*(char**) (anim + 0x15c) + i * 0xc0 + 0x50) = bbox[i * 8 + 6];
	}

	m_FreeTracked(bbox);
}

#endif
