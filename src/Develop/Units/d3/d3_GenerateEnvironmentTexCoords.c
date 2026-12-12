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

	if (object == 0) {
		return;
	}
	if (mesh == 0) {
		return;
	}
	model = *(char**) (mesh + 0x10);
	if (model == 0) {
		return;
	}
	count = *(int*) (model + 0x1e0);
	if (count <= 0) {
		return;
	}
	texture = *(char*) mesh;
	for (i = 0; i < count; i++) {
		texture = (*(char***) (mesh + 0x14))[i];
		if (texture != 0 && (texture[0x68] & 1)) {
			break;
		}
	}
	if (i >= count) {
		return;
	}
	d3_BuildViewMatrix(object, (object[0x210] & 0x80) ? 0 : *(char**) 0xfc2dec, 1, matrix);
	slot = d3_SelectBaseMorphSlot(mesh);
	frame = 0;
	if (slot != 0) {
		frame = *(char**) (*(char**) (slot + 0x68) + 0x15c) + *(int*) slot * 0xc0;
	}
	if (frame != 0) {
		n = *(int*) (mesh + 8);
		if (n <= 0) {
			return;
		}
		vertex = *(char**) mesh;
		packed = *(unsigned char**) (frame + 0xb8);
		for (i = 0; i < *(int*) (mesh + 8); i++) {
			if (vertex[0x4d] != 0) {
				nx = ((float) (int) packed[0] - 128.0f) * 0.007843138f;
				ny = ((float) (int) packed[1] - 128.0f) * 0.007843138f;
				nz = ((float) (int) packed[2] - 128.0f) * 0.007843138f;
				factor = (nx * *(float*) vertex + ny * *(float*) (vertex + 4) + nz * *(float*) (vertex + 8)) * -2.0f;
				reflected[0] = factor * nx + *(float*) vertex;
				reflected[1] = factor * ny + *(float*) (vertex + 4);
				reflected[2] = factor * nz + *(float*) (vertex + 8);
				d3_NormalizeVector(reflected);
				*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
				*(float*) (vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
			}
			packed += 3;
			vertex += 0x50;
		}
		return;
	}
	n = *(int*) (mesh + 8);
	if (n <= 0) {
		return;
	}
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++) {
		if (vertex[0x4d] != 0) {
			normal = *(float**) (vertex + 0x48);
			nx = matrix[0] * normal[3] + matrix[4] * normal[4] + matrix[8] * normal[5];
			ny = matrix[1] * normal[3] + matrix[5] * normal[4] + matrix[9] * normal[5];
			nz = matrix[2] * normal[3] + matrix[6] * normal[4] + matrix[10] * normal[5];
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
