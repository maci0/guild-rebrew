#include "Develop/Units/d3/d3_object.h"
void d3_CalcMorphFrameWeights(char*, float*, float*);

/* Inferred name: blend position deltas, transform, then generate environment UVs. */
/* ADDRESS: GOLD 0x004592f0 */
void d3_BlendObjectMorphVertices(char* object, char* mesh, float* matrix)
{
	char* slot;
	char* frames;
	char* current;
	char* next;
	unsigned char* currentBytes;
	unsigned char* nextBytes;
	char* vertex;
	float* base;
	float scale0[4];
	float bias0[4];
	float scale1[4];
	float bias1[4];
	float currentWeight;
	float nextWeight;
	int byteValue;

	float currentX;
	float currentY;
	float currentZ;
	float nextX;
	float nextY;
	float nextZ;
	float x;
	float y;
	float z;
	float depth;
	char first;
	int layer;
	int i;

	if (mesh[0x194] != 0) {
		first = 1;
		slot = mesh + 0x5c;
		for (layer = 3; layer; slot += 0x7c, layer--) {
			if (*(char**) (slot + 0x28) != 0 && *(float*) slot != 0.0f) {
				current = *(char**) (*(char**) (slot + 0x28) + 0x15c) + *(int*) (slot - 0x40) * 0xc0;
				next = *(char**) (*(char**) (slot + 0x28) + 0x15c) + *(int*) (slot - 0x3c) * 0xc0;
				currentBytes = *(unsigned char**) (current + 0xb4);
				nextBytes = *(unsigned char**) (next + 0xb4);
				scale0[0] = *(float*) (current + 0x14) * *(float*) slot;
				scale0[1] = *(float*) (current + 0x18) * *(float*) slot;
				scale0[2] = *(float*) (current + 0x1c) * *(float*) slot;
				bias0[0] = *(float*) (current + 8) * *(float*) slot;
				bias0[1] = *(float*) (current + 0xc) * *(float*) slot;
				bias0[2] = *(float*) (current + 0x10) * *(float*) slot;
				scale1[0] = *(float*) (next + 0x14) * *(float*) slot;
				scale1[1] = *(float*) (next + 0x18) * *(float*) slot;
				scale1[2] = *(float*) (next + 0x1c) * *(float*) slot;
				bias1[0] = *(float*) (next + 8) * *(float*) slot;
				bias1[1] = *(float*) (next + 0xc) * *(float*) slot;
				bias1[2] = *(float*) (next + 0x10) * *(float*) slot;
				d3_CalcMorphFrameWeights(slot - 0x40, &nextWeight, &currentWeight);
				vertex = *(char**) mesh;
				if (first) {
					for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						byteValue = currentBytes[0];
						currentX = (byteValue * scale0[0] + bias0[0]) * currentWeight;
						byteValue = currentBytes[1];
						currentY = (byteValue * scale0[1] + bias0[1]) * currentWeight;
						byteValue = currentBytes[2];
						currentZ = (byteValue * scale0[2] + bias0[2]) * currentWeight;
						byteValue = nextBytes[0];
						nextX = (byteValue * scale1[0] + bias1[0]) * nextWeight;
						byteValue = nextBytes[1];
						nextY = (byteValue * scale1[1] + bias1[1]) * nextWeight;
						byteValue = nextBytes[2];
						nextZ = (byteValue * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						*(float*) vertex = currentX + nextX;
						*(float*) (vertex + 4) = currentY + nextY;
						*(float*) (vertex + 8) = currentZ + nextZ;
					}
				}
				else {
					for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						byteValue = currentBytes[0];
						currentX = (byteValue * scale0[0] + bias0[0]) * currentWeight;
						byteValue = currentBytes[1];
						currentY = (byteValue * scale0[1] + bias0[1]) * currentWeight;
						byteValue = currentBytes[2];
						currentZ = (byteValue * scale0[2] + bias0[2]) * currentWeight;
						byteValue = nextBytes[0];
						nextX = (byteValue * scale1[0] + bias1[0]) * nextWeight;
						byteValue = nextBytes[1];
						nextY = (byteValue * scale1[1] + bias1[1]) * nextWeight;
						byteValue = nextBytes[2];
						nextZ = (byteValue * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						*(float*) vertex += (currentX + nextX);
						*(float*) (vertex + 4) += (currentY + nextY);
						*(float*) (vertex + 8) += (currentZ + nextZ);
					}
				}
				first = 0;
			}
		}
		vertex = *(char**) mesh;
		if (object[0x211] & 0x20) {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				x = base[0] + *(float*) vertex;
				y = base[1] + *(float*) (vertex + 4);
				z = base[2] + *(float*) (vertex + 8);
				*(float*) vertex = x * matrix[0] + z * matrix[8] + y * matrix[4] + matrix[12];
				*(float*) (vertex + 4) = z * matrix[9] + y * matrix[5] + x * matrix[1] + matrix[13];
				*(float*) (vertex + 8) = depth = z * matrix[10] + y * matrix[6] + x * matrix[2] + matrix[14];
				if (d3_FrameMinDepth <= depth) {
					d3_FrameMinDepth = depth;
				}
				if (*(float*) (vertex + 8) <= *(float*) 0xfc5338) {
					*(float*) 0xfc5338 = *(float*) (vertex + 8);
				}
			}
		}
		else {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				x = base[0] + *(float*) vertex;
				y = base[1] + *(float*) (vertex + 4);
				z = base[2] + *(float*) (vertex + 8);
				*(float*) vertex = x * matrix[0] + z * matrix[8] + y * matrix[4] + matrix[12];
				*(float*) (vertex + 4) = z * matrix[9] + y * matrix[5] + x * matrix[1] + matrix[13];
				depth = z * matrix[10] + y * matrix[6] + x * matrix[2] + matrix[14];
				*(float*) (vertex + 8) = depth;
			}
		}
	}
	else {
		vertex = *(char**) mesh;
		if (object[0x211] & 0x20) {
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				*(float*) vertex = base[2] * matrix[8] + base[1] * matrix[4] + base[0] * matrix[0] + matrix[12];
				*(float*) (vertex + 4) = base[0] * matrix[1] + matrix[5] * base[1] + base[2] * matrix[9] + matrix[13];
				*(float*) (vertex + 8) = depth =
					matrix[10] * base[2] + matrix[6] * base[1] + base[0] * matrix[2] + matrix[14];
				if (d3_FrameMinDepth <= depth) {
					d3_FrameMinDepth = depth;
				}
				if (*(float*) (vertex + 8) <= *(float*) 0xfc5338) {
					*(float*) 0xfc5338 = *(float*) (vertex + 8);
				}
			}
		}
		else {
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				*(float*) vertex = base[2] * matrix[8] + base[1] * matrix[4] + base[0] * matrix[0] + matrix[12];
				*(float*) (vertex + 4) = base[0] * matrix[1] + matrix[5] * base[1] + base[2] * matrix[9] + matrix[13];
				depth = matrix[10] * base[2] + matrix[6] * base[1] + base[0] * matrix[2] + matrix[14];
				*(float*) (vertex + 8) = depth;
			}
		}
	}
	d3_GenerateEnvironmentTexCoords(object, mesh);
}
