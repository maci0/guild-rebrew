#include "Develop/Units/d3/d3_object.h"
extern char* d3_ActiveCamera;
void d3_BuildViewMatrix(char*, char*, int, float*);

/* Inferred name: environment UVs from static or active morph normals. */
/* ADDRESS: GOLD 0x00458e60 */
/* ADDRESS: GOLDDE 0x00458e70 */
void d3_GenerateEnvironmentTexCoords(char* object, char* mesh)
{
	float matrix[16];
	float viewNormal[4];
	char* frame;
	float factor;
	char* model;
	char* slot;
	float reflected[4];
	char* vertex;
	float* normal;
	char* texture;
	register int count;
	int i;

	if (object == 0 || mesh == 0 || (model = *(char**) (mesh + 0x10)) == 0) {
		return;
	}
	count = *(int*) (model + 0x1e0);
	if (count <= 0) {
		return;
	}
	for (i = 0; !(i >= count); i++) {
		texture = (*(char***) (mesh + 0x14))[i];
		if (texture != 0 && (texture[0x68] & 1)) {
			break;
		}
	}
	if (i >= count) {
		return;
	}
	d3_BuildViewMatrix(object, (char*) (object[0x210] & 0x80 ? 0 : d3_ActiveCamera), 1, matrix);
	slot = d3_SelectBaseMorphSlot(mesh);
	if (slot != 0) {
		frame = *(char**) (*(char**) (slot + 0x68) + 0x15c) + *(int*) slot * 0xc0;
		if (frame != 0) {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				if (vertex[0x4d] != 0) {
					reflected[0] = ((float) (*(unsigned char**) (frame + 0xb8))[i * 3] - 128.0f) * 0.007843138f;
					reflected[1] = ((float) (*(unsigned char**) (frame + 0xb8))[i * 3 + 1] - 128.0f) * 0.007843138f;
					reflected[2] = ((float) (*(unsigned char**) (frame + 0xb8))[i * 3 + 2] - 128.0f) * 0.007843138f;
					viewNormal[0] = (matrix[8] * reflected[2] + matrix[4] * reflected[1]) + matrix[0] * reflected[0];
					viewNormal[1] = matrix[9] * reflected[2] + matrix[5] * reflected[1] + matrix[1] * reflected[0];
					viewNormal[2] = matrix[10] * reflected[2] + matrix[6] * reflected[1] + matrix[2] * reflected[0];
					factor = ((viewNormal[1] * *(float*) (vertex + 4) + viewNormal[2] * *(float*) (8 + vertex)) +
							  (viewNormal[0] * *(float*) vertex)) *
							 -2.0f;
					reflected[0] = factor * viewNormal[0] + *(float*) vertex;
					reflected[1] = factor * viewNormal[1] + *(float*) (vertex + 4);
					reflected[2] = factor * viewNormal[2] + *(float*) (vertex + 8);
					d3_NormalizeVector(reflected);
					*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
					*(float*) (vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
				}
			}
			return;
		}
	}
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
		if (vertex[0x4d] != 0) {
			normal = *(float**) (vertex + 0x48);
			viewNormal[0] = (matrix[0] * normal[3] + matrix[8] * normal[5]) + matrix[4] * normal[4];
			viewNormal[1] = (matrix[1] * normal[3] + matrix[9] * normal[5]) + matrix[5] * normal[4];
			viewNormal[2] = matrix[2] * normal[3] + matrix[10] * normal[5] + matrix[6] * normal[4];
			factor = (viewNormal[0] * *(float*) vertex + viewNormal[1] * *(float*) (vertex + 4) +
					  viewNormal[2] * *(float*) (vertex + 8)) *
					 -2.0f;
			reflected[0] = factor * viewNormal[0] + *(float*) vertex;
			reflected[1] = factor * viewNormal[1] + *(float*) (vertex + 4);
			reflected[2] = factor * viewNormal[2] + *(float*) (vertex + 8);
			d3_NormalizeVector(reflected);
			*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
			*(float*) (vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
		}
	}
}
