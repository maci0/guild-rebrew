#include "Develop/Units/d3/d3_object.h"
void d3_CalcMorphFrameWeights(char*, float*, float*);

/* Inferred name: blend position deltas, transform, then generate environment UVs. */
/* ADDRESS: GOLD 0x004592f0 */
/* ADDRESS: GOLDDE 0x00459300 */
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
	float currentZ;
	float nextY;
	float nextZ;
	float sumX;
	float x;
	float y;
	float z;
	float depth;
	float tx;
	float ty;
	float tz;
	float tdepth;
	float depthCopy;
	unsigned char first;
	int layer;
	int i;

	if (mesh[0x194] != 0) {
		first = 1;
		slot = mesh + 0x5c;
		for (layer = 3; layer != 0; layer--, slot += 0x7c) {
			if (*(char**) (slot + 0x28) != 0 && *(float*) slot != 0.0f) {
				frames = *(char**) (*(char**) (slot + 0x28) + 0x15c);
				current = frames + *(int*) (slot - 0x40) * 0xc0;
				next = frames + *(int*) (slot - 0x3c) * 0xc0;
				currentBytes = *(unsigned char**) (current + 0xb4);
				nextBytes = *(unsigned char**) (next + 0xb4);
				scale0[0] = *(float*) (current + 0x14);
				scale0[1] = *(float*) (current + 0x18);
				scale0[2] = *(float*) (current + 0x1c);
				scale0[0] = scale0[0] * *(float*) slot;
				scale0[1] = scale0[1] * *(float*) slot;
				scale0[2] = scale0[2] * *(float*) slot;
				bias0[0] = *(float*) (current + 8);
				bias0[1] = *(float*) (current + 0xc);
				bias0[2] = *(float*) (current + 0x10);
				bias0[0] = bias0[0] * *(float*) slot;
				bias0[1] = bias0[1] * *(float*) slot;
				bias0[2] = bias0[2] * *(float*) slot;
				scale1[0] = *(float*) (next + 0x14);
				scale1[1] = *(float*) (next + 0x18);
				scale1[2] = *(float*) (next + 0x1c);
				scale1[0] = scale1[0] * *(float*) slot;
				scale1[1] = scale1[1] * *(float*) slot;
				scale1[2] = scale1[2] * *(float*) slot;
				bias1[0] = *(float*) (next + 8);
				bias1[1] = *(float*) (next + 0xc);
				bias1[2] = *(float*) (next + 0x10);
				bias1[0] = bias1[0] * *(float*) slot;
				bias1[1] = bias1[1] * *(float*) slot;
				bias1[2] = bias1[2] * *(float*) slot;
				d3_CalcMorphFrameWeights(slot - 0x40, &nextWeight, &currentWeight);
				vertex = *(char**) mesh;
				i = 0;
				if (first) {
					for (; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						sumX = (currentBytes[0] * scale0[0] + bias0[0]) * currentWeight;
						nextY = (nextBytes[1] * scale1[1] + bias1[1]) * nextWeight;
						currentZ = (currentBytes[2] * scale0[2] + bias0[2]) * currentWeight;
						z = (nextBytes[0] * scale1[0] + bias1[0]) * nextWeight;
						x = (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight;
						nextZ = (nextBytes[2] * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						*(float*) vertex = z + sumX;
						*(float*) (vertex + 4) = nextY + x;
						*(float*) (vertex + 8) = nextZ + currentZ;
					}
				}
				else {
					for (; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						sumX = (currentBytes[0] * scale0[0] + bias0[0]) * currentWeight;
						x = (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight;
						currentZ = (currentBytes[2] * scale0[2] + bias0[2]) * currentWeight;
						z = (nextBytes[0] * scale1[0] + bias1[0]) * nextWeight;
						nextY = (nextBytes[1] * scale1[1] + bias1[1]) * nextWeight;
						nextZ = (nextBytes[2] * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						*(float*) vertex += z + sumX;
						*(float*) (vertex + 4) += nextY + x;
						*(float*) (vertex + 8) += nextZ + currentZ;
					}
				}
				first = 0;
			}
		}
		if (object[0x211] & 0x20) {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				tx = base[0] + *(float*) vertex;
				ty = base[1] + *(float*) (vertex + 4);
				tz = base[2] + *(float*) (vertex + 8);
				*(float*) vertex = tx * matrix[0] + tz * matrix[8] + ty * matrix[4] + matrix[12];
				y = tz * matrix[9];
				y += ty * matrix[5];
				y += tx * matrix[1];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				tdepth = tz * matrix[10] + ty * matrix[6] + tx * matrix[2] + matrix[14];
				*(float*) (vertex + 8) = tdepth;
				if (!(d3_FrameMinDepth < tdepth)) {
					d3_FrameMinDepth = tdepth;
				}
				if (!(*(float*) (vertex + 8) < *(float*) 0xfc5338)) {
					depthCopy = *(float*) (vertex + 8);
					*(float*) 0xfc5338 = depthCopy;
				}
			}
		}
		else {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				tx = base[0] + *(float*) vertex;
				ty = base[1] + *(float*) (vertex + 4);
				tz = base[2] + *(float*) (vertex + 8);
				*(float*) vertex = tx * matrix[0] + tz * matrix[8] + ty * matrix[4] + matrix[12];
				y = tz * matrix[9];
				y += ty * matrix[5];
				y += tx * matrix[1];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				tdepth = tz * matrix[10] + ty * matrix[6] + tx * matrix[2] + matrix[14];
				*(float*) (vertex + 8) = tdepth;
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
				depth = matrix[10] * base[2] + matrix[6] * base[1] + base[0] * matrix[2] + matrix[14];
				*(float*) (vertex + 8) = depth;
				if (!(d3_FrameMinDepth < depth)) {
					d3_FrameMinDepth = depth;
				}
				if (!(*(float*) (vertex + 8) < *(float*) 0xfc5338)) {
					depthCopy = *(float*) (vertex + 8);
					*(float*) 0xfc5338 = depthCopy;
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
