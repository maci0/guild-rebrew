#include "Develop/Units/d3/d3_object.h"
void d3_BuildViewMatrix(char*, char*, int, float*);

/* Inferred name: environment UVs from static or active morph normals. */
/* ADDRESS: GOLD 0x00458e60 */
void d3_GenerateEnvironmentTexCoords(char* object, char* mesh)
{
	float matrix[16];
	float reflected[4];
	float nx;
	float ny;
	float nz;
	float factor;
	char* model;
	char* slot;
	char* frame;
	char* vertex;
	float* normal;
	unsigned char* packed;
	char* texture;
	int count;
	int i;
	int n;
	int tmp;
	int off;

	if (object == 0 || mesh == 0 || (model = *(char**) (mesh + 0x10)) == 0) {
		return;
	}
	count = *(int*) (model + 0x1e0);
	if (count <= 0) {
		return;
	}
	for (i = 0; count > i; i++) {
		texture = (*(char***) (mesh + 0x14))[i];
		if (texture != 0 && (texture[0x68] & 1)) {
			break;
		}
	}
	if (count <= i) {
		return;
	}
	d3_BuildViewMatrix(object, (char*) (*(int*) 0xfc2dec & -(!(object[0x210] & 0x80))), 1, matrix);
	slot = d3_SelectBaseMorphSlot(mesh);
	frame = 0;
	if (slot != 0) {
		frame = *(char**) (*(char**) (slot + 0x68) + 0x15c) + *(int*) slot * 0xc0;
	}
	if (frame != 0) {
		if (*(int*) (mesh + 8) <= 0) {
			return;
		}
		vertex = *(char**) mesh;
		off = 0;
		for (i = 0; i < *(int*) (mesh + 8); i++) {
			if (vertex[0x4d] != 0) {
				tmp = *(unsigned char**) (frame + 0xb8)[off];
				nx = ((float) tmp - 128.0f) * 0.007843138f;
				tmp = *(unsigned char**) (frame + 0xb8)[off + 1];
				ny = ((float) tmp - 128.0f) * 0.007843138f;
				tmp = *(unsigned char**) (frame + 0xb8)[off + 2];
				nz = ((float) tmp - 128.0f) * 0.007843138f;
				nx = matrix[8] * nz + matrix[4] * ny + matrix[0] * nx;
				ny = matrix[9] * nz + matrix[5] * ny + matrix[1] * nx;
				nz = matrix[10] * nz + matrix[6] * ny + matrix[2] * nx;
				factor = (nx * *(float*) vertex + ny * *(float*) (vertex + 4) + nz * *(float*) (vertex + 8)) * -2.0f;
				reflected[0] = factor * nx + *(float*) vertex;
				reflected[1] = factor * ny + *(float*) (vertex + 4);
				reflected[2] = factor * nz + *(float*) (vertex + 8);
				d3_NormalizeVector(reflected);
				*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
				*(float*) (vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
			}
			off += 3;
			vertex += 0x50;
		}
		return;
	}
	if (*(int*) (mesh + 8) <= 0) {
		return;
	}
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++) {
		if (vertex[0x4d] != 0) {
			normal = *(float**) (vertex + 0x48);
			nx = matrix[0] * normal[3] + matrix[8] * normal[5] + matrix[4] * normal[4];
			ny = matrix[1] * normal[3] + matrix[9] * normal[5] + matrix[5] * normal[4];
			nz = matrix[2] * normal[3] + matrix[10] * normal[5] + matrix[6] * normal[4];
			factor = (nx * *(float*) vertex + ny * *(float*) (vertex + 4) + nz * *(float*) (vertex + 8)) * -2.0f;
			reflected[0] = factor * nx + *(float*) vertex;
			reflected[1] = factor * ny + *(float*) (vertex + 4);
			reflected[2] = factor * nz + *(float*) (vertex + 8);
			d3_NormalizeVector(reflected);
			*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
			*(float*) (vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
		}
		vertex += 0x50;
	}
}
