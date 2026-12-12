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
	char** alltex;
	char* camera;
	int count;
	int i;
	int n;

	if (object == 0 || mesh == 0 || (model = *(char**) (mesh + 0x10)) == 0) {
		return;
	}
	count = *(int*) (model + 0x1e0);
	if (count <= 0) {
		return;
	}
	alltex = *(char**) (mesh + 0x14);
	for (i = 0; i < count; i++) {
		texture = alltex[i];
		if (texture != 0 && (texture[0x68] & 1)) {
			break;
		}
		alltex++;
	}
	if (i == count) {
		return;
	}
	camera = (object[0x210] & 0x80) ? 0 : *(char**) 0xfc2dec;
	d3_BuildViewMatrix(object, camera, 1, matrix);
	slot = d3_SelectBaseMorphSlot(mesh);
	frame = 0;
	if (slot != 0) {
		frame = *(char**) (*(char**) (slot + 0x68) + 0x15c) + *(int*) slot * 0xc0;
	}
	if (frame != 0) {
		vertex = *(char**) mesh;
		packed = *(unsigned char**) (frame + 0xb8);
		for (i = 0; i < *(int*) (mesh + 8); i++) {
			if (vertex[0x4d] != 0) {
				nx = ((float) packed[0] - 128.0f) * 0.007843138f;
				ny = ((float) packed[1] - 128.0f) * 0.007843138f;
				nz = ((float) packed[2] - 128.0f) * 0.007843138f;
				nx = matrix[0] * nx + matrix[8] * nz + matrix[4] * ny;
				ny = matrix[1] * ((float) packed[0] - 128.0f) * 0.007843138f + matrix[9] * nz + matrix[5] * ny;
				nz = matrix[2] * ((float) packed[0] - 128.0f) * 0.007843138f + matrix[10] * nz + matrix[6] * ny;
				factor = (nz * *(float*) (vertex + 8) + ny * *(float*) (vertex + 4) + nx * *(float*) vertex) * -2.0f;
				reflected[0] = factor * nx + *(float*) vertex;
				reflected[1] = factor * ny + *(float*) (vertex + 4);
				reflected[2] = factor * nz + *(float*) (vertex + 8);
				d3_NormalizeVector(reflected);
				*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
				*(float*) (vertex + 0x24) = (reflected[0] + 1.0f) * 0.5f;
			}
			packed += 3;
			vertex += 0x50;
		}
		return;
	}
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++) {
		if (vertex[0x4d] != 0) {
			normal = *(float**) (vertex + 0x48);
			nx = matrix[0] * normal[3] + matrix[8] * normal[5] + matrix[4] * normal[4];
			ny = matrix[1] * normal[3] + matrix[9] * normal[5] + matrix[5] * normal[4];
			nz = matrix[2] * normal[3] + matrix[10] * normal[5] + matrix[6] * normal[4];
			factor = (nz * *(float*) (vertex + 8) + ny * *(float*) (vertex + 4) + nx * *(float*) vertex) * -2.0f;
			reflected[0] = factor * nx + *(float*) vertex;
			reflected[1] = factor * ny + *(float*) (vertex + 4);
			reflected[2] = factor * nz + *(float*) (vertex + 8);
			d3_NormalizeVector(reflected);
			*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
			*(float*) (vertex + 0x24) = (reflected[0] + 1.0f) * 0.5f;
		}
		vertex += 0x50;
	}
}
