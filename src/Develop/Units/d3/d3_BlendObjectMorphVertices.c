#include "Develop/Units/d3/d3_object.h"
void d3_CalcMorphFrameWeights(char*, float*, float*);

/* SIZE 0x7c */
typedef struct MeshMorphSlot {
	int cur;        /* +0x00 */
	int next;       /* +0x04 */
	char pad08[0x38];
	float amount;   /* +0x40 */
	char pad44[0x24];
	char* anim;     /* +0x68 */
	char pad6c[0x10];
} MeshMorphSlot;

#define MORPH_SLOT ((MeshMorphSlot*) (mesh + 0x1c))

/* Inferred name: blend position deltas, transform, then generate environment UVs. */
/* ADDRESS: GOLD 0x004592f0 */
/* ADDRESS: GOLDDE 0x00459300 */
void d3_BlendObjectMorphVertices(char* object, char* mesh, float* matrix)
{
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
	float nxt[4];
	float cur[4];
	float x;
	float y;
	float depth;
	float tx;
	float ty;
	float tz;
	float tdepth;
	float depthCopy;
	float f;
	unsigned char first;
	int layer;
	int i;

	if (mesh[0x194] != 0) {
		first = 1;
		for (layer = 0; layer < 3; layer++) {
			if (MORPH_SLOT[layer].anim != 0 && MORPH_SLOT[layer].amount != 0.0f) {
				next = *(char**) (MORPH_SLOT[layer].anim + 0x15c);
				current = next + MORPH_SLOT[layer].cur * 0xc0;
				next += MORPH_SLOT[layer].next * 0xc0;
				currentBytes = *(unsigned char**) (current + 0xb4);
				nextBytes = *(unsigned char**) (next + 0xb4);
				scale0[0] = *(float*) (current + 0x14);
				scale0[1] = *(float*) (current + 0x18);
				scale0[2] = *(float*) (current + 0x1c);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					scale0[0] = f * scale0[0];
					f = MORPH_SLOT[layer].amount;
					scale0[1] = f * scale0[1];
					f = MORPH_SLOT[layer].amount;
					scale0[2] = f * scale0[2];
				}
				bias0[0] = *(float*) (current + 8);
				bias0[1] = *(float*) (current + 0xc);
				bias0[2] = *(float*) (current + 0x10);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					bias0[0] = f * bias0[0];
					f = MORPH_SLOT[layer].amount;
					bias0[1] = f * bias0[1];
					f = MORPH_SLOT[layer].amount;
					bias0[2] = f * bias0[2];
				}
				scale1[0] = *(float*) (next + 0x14);
				scale1[1] = *(float*) (next + 0x18);
				scale1[2] = *(float*) (next + 0x1c);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					scale1[0] = f * scale1[0];
					f = MORPH_SLOT[layer].amount;
					scale1[1] = f * scale1[1];
					f = MORPH_SLOT[layer].amount;
					scale1[2] = f * scale1[2];
				}
				bias1[0] = *(float*) (next + 8);
				bias1[1] = *(float*) (next + 0xc);
				bias1[2] = *(float*) (next + 0x10);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					bias1[0] = f * bias1[0];
					f = MORPH_SLOT[layer].amount;
					bias1[1] = f * bias1[1];
					f = MORPH_SLOT[layer].amount;
					bias1[2] = f * bias1[2];
				}
				d3_CalcMorphFrameWeights((char*) &MORPH_SLOT[layer], &nextWeight, &currentWeight);
				if (first) {
					vertex = *(char**) mesh;
					for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						cur[0] = (currentBytes[0] * scale0[0] + bias0[0]) * currentWeight;
						cur[1] = (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight;
						cur[2] = (currentBytes[2] * scale0[2] + bias0[2]) * currentWeight;
						nxt[0] = (nextBytes[0] * scale1[0] + bias1[0]) * nextWeight;
						nxt[1] = (nextBytes[1] * scale1[1] + bias1[1]) * nextWeight;
						nxt[2] = (nextBytes[2] * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						*(float*) vertex = nxt[0] + cur[0];
						*(float*) (vertex + 4) = nxt[1] + cur[1];
						*(float*) (vertex + 8) = nxt[2] + cur[2];
					}
					first = 0;
				}
				else {
					vertex = *(char**) mesh;
					for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						cur[0] = (currentBytes[0] * scale0[0] + bias0[0]) * currentWeight;
						cur[1] = (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight;
						cur[2] = (currentBytes[2] * scale0[2] + bias0[2]) * currentWeight;
						nxt[0] = (nextBytes[0] * scale1[0] + bias1[0]) * nextWeight;
						nxt[1] = (nextBytes[1] * scale1[1] + bias1[1]) * nextWeight;
						nxt[2] = (nextBytes[2] * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						cur[0] = nxt[0] + cur[0];
						cur[1] = nxt[1] + cur[1];
						cur[2] = nxt[2] + cur[2];
						*(float*) vertex = cur[0] + *(float*) vertex;
						*(float*) (vertex + 4) = cur[1] + *(float*) (vertex + 4);
						*(float*) (vertex + 8) = cur[2] + *(float*) (vertex + 8);
					}
				}
			}
		}
		if (object[0x211] & 0x20) {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				f = (*(float**) (vertex + 0x48))[0];
				tx = f + *(float*) vertex;
				ty = (*(float**) (vertex + 0x48))[1] + *(float*) (vertex + 4);
				tz = (*(float**) (vertex + 0x48))[2] + *(float*) (vertex + 8);
				x = tx * matrix[0];
				x += tz * matrix[8];
				x += ty * matrix[4];
				x += matrix[12];
				*(float*) vertex = x;
				y = tz * matrix[9];
				y += ty * matrix[5];
				y += tx * matrix[1];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				tdepth = tz * matrix[10];
				tdepth += ty * matrix[6];
				tdepth += tx * matrix[2];
				tdepth += matrix[14];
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
				f = (*(float**) (vertex + 0x48))[0];
				tx = f + *(float*) vertex;
				ty = (*(float**) (vertex + 0x48))[1] + *(float*) (vertex + 4);
				tz = (*(float**) (vertex + 0x48))[2] + *(float*) (vertex + 8);
				x = tx * matrix[0];
				x += tz * matrix[8];
				x += ty * matrix[4];
				x += matrix[12];
				*(float*) vertex = x;
				y = tz * matrix[9];
				y += ty * matrix[5];
				y += tx * matrix[1];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				tdepth = tz * matrix[10];
				tdepth += ty * matrix[6];
				tdepth += tx * matrix[2];
				tdepth += matrix[14];
				*(float*) (vertex + 8) = tdepth;
			}
		}
	}
	else {
		vertex = *(char**) mesh;
		if (object[0x211] & 0x20) {
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				f = base[2];
				x = f * matrix[8];
				f = base[1];
				x += f * matrix[4];
				f = base[0];
				x += f * matrix[0];
				x += matrix[12];
				*(float*) vertex = x;
				f = base[0];
				y = f * matrix[1];
				f = matrix[5];
				y += f * base[1];
				f = base[2];
				y += f * matrix[9];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				f = matrix[10];
				depth = f * base[2];
				f = matrix[6];
				depth += f * base[1];
				f = base[0];
				depth += f * matrix[2];
				depth += matrix[14];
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
				f = base[2];
				x = f * matrix[8];
				f = base[1];
				x += f * matrix[4];
				f = base[0];
				x += f * matrix[0];
				x += matrix[12];
				*(float*) vertex = x;
				f = base[0];
				y = f * matrix[1];
				f = matrix[5];
				y += f * base[1];
				f = base[2];
				y += f * matrix[9];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				f = matrix[10];
				depth = f * base[2];
				f = matrix[6];
				depth += f * base[1];
				f = base[0];
				depth += f * matrix[2];
				depth += matrix[14];
				*(float*) (vertex + 8) = depth;
			}
		}
	}
	d3_GenerateEnvironmentTexCoords(object, mesh);
}
