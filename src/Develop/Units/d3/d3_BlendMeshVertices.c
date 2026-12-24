/*
 * Blend the visible morph layers of an object into its vertex buffer.
 *
 * Each of the three layers contributes its current and its next frame. A frame
 * stores byte positions with a scale and an offset, and byte normals. The
 * layer returned by d3_SelectBaseMorphSlot takes entry 0; its normals are the
 * ones that reach the vertices. Every mesh point is repeated once per texture
 * coordinate pair that uses it.
 *
 * d3_CalcMorphFrameWeights stands above its caller, as in the binary: the
 * compiler sees that the call leaves the layer unchanged and keeps its fields.
 */

#include "Develop/Units/d3/d3_mesh.h"

#include <math.h>

/* SIZE 0xc0 */
typedef struct MORPH_FRAME {
	char unbekannt_00[4];
	int length;      /* 0x04 */
	float offset[3]; /* 0x08 */
	float scale[3];  /* 0x14 */
	char unbekannt_20[0x18];
	float radius; /* 0x38 */
	char unbekannt_3c[0x78];
	unsigned char* positions; /* 0xb4 */
	unsigned char* normals;   /* 0xb8 */
	char unbekannt_bc[4];
} MORPH_FRAME;

typedef struct MORPH_ANIM {
	char unbekannt_000[0x148];
	int count; /* 0x148 */
	char unbekannt_14c[0x10];
	MORPH_FRAME* frames; /* 0x15c */
} MORPH_ANIM;

/* SIZE 0x7c */
typedef struct MORPH_LAYER {
	int frame;      /* 0x00 */
	int next_frame; /* 0x04 */
	int time;       /* 0x08 */
	char unbekannt_0c[0x34];
	float weight; /* 0x40 */
	char unbekannt_44[0x20];
	float time_rest;  /* 0x64 */
	MORPH_ANIM* anim; /* 0x68 */
	char unbekannt_6c;
	unsigned char flags; /* 0x6d */
	char unbekannt_6e[0xe];
} MORPH_LAYER;

/* SIZE 0x20 */
typedef struct MORPH_VERTEX {
	float x;
	float y;
	float z;
	float nx;
	float ny;
	float nz;
	int u;
	int v;
} MORPH_VERTEX;

typedef struct MORPH_POINT {
	float x;
	float y;
	float z;
} MORPH_POINT;

#define OBJ_POINT_COUNT(o) (*(int*) ((char*) (o) + 0x310))
#define OBJ_MESH(o) (*(D3_MESH**) ((char*) (o) + 0x318))
#define OBJ_LAYERS(o) ((MORPH_LAYER*) ((char*) (o) + 0x328))

/* Scale vector v by f into o. */
#define SCALE_VEC(o, v, f) ((o)[0] = (v)[0] * (f), (o)[1] = (v)[1] * (f), (o)[2] = (v)[2] * (f))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#if !defined(REBREW_GOLD)
MORPH_LAYER* d3_SelectBaseMorphSlot(int object);
#endif

/* ADDRESS: GOLDTL 0x004357b0 */
/* ADDRESS: GOLDDETL 0x0042ecd0 */
/* ADDRESS: GOLDDE 0x004591a0 */
void d3_CalcMorphFrameWeights(MORPH_LAYER* layer, float* next_weight, float* weight)
{
	MORPH_ANIM* an;
	float step;
	float f;
	float a;
	float c;

	an = layer->anim;
	if (layer->flags & 2) {
		step = 1.0f / an->frames[layer->next_frame].length;
		f = layer->time * step;
		if (layer->flags & 4) {
			if (an->count <= 2) {
				if (layer->next_frame <= 0) {
					f = 1.0f - ((float) cos(f * 3.1415927f) + 1.0f) * 0.5f;
				}
				else if (layer->frame >= an->count - 1) {
					f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
				}
			}
			else {
				if (layer->next_frame <= 0) {
					f = 1.0f - (float) cos(f * 1.5707964f);
				}
				else if (layer->frame >= an->count - 1) {
					f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
				}
			}
		}
		c = f - step * layer->time_rest;
		a = 1.0f - c;
	}
	else {
		step = 1.0f / an->frames[layer->frame].length;
		f = layer->time * step;
		if (layer->flags & 4) {
			if (an->count <= 2 && layer->frame + 1 >= an->count - 1) {
				f = 1.0f - ((float) cos(f * 3.1415927f) + 1.0f) * 0.5f;
			}
			else if (layer->next_frame >= an->count - 1) {
				f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
			}
			else if (layer->frame <= 0) {
				f = 1.0f - (float) cos(f * 1.5707964f);
			}
		}
		a = f + step * layer->time_rest;
		c = 1.0f - a;
	}
	*next_weight = a;
	*weight = c;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00435910 */
/* ADDRESS: GOLDDETL 0x0042ee30 */
void d3_BlendMeshVertices(int object, int* copies, MORPH_VERTEX* vertex, float* radius)
{
	float offset[3][2][3];
	float scale[3][2][3];
	unsigned char* normal[3][2];
	float weight[3][2];
	unsigned char* position[3][2];
	MORPH_LAYER* base;
	MORPH_LAYER* layer;
	D3_MESH* mesh;
	int* uv;
	int count;
	int i;

	base = d3_SelectBaseMorphSlot(object);
	mesh = OBJ_MESH(object);
	uv = (int*) mesh->vertexIdPairs;
	count = 1;
	/*
	 * The binary shows that the layer is read both through the object and through
	 * the pointer. Which field takes which path is inferred: several mixtures give
	 * the same bytes.
	 */
	for (i = 0; i < 3; i++) {
		layer = &OBJ_LAYERS(object)[i];
		if (OBJ_LAYERS(object)[i].anim != 0 && OBJ_LAYERS(object)[i].weight != 0.0f) {
			int index;
			MORPH_ANIM* anim;
			int n;

			index = base == layer ? 0 : count;
			anim = OBJ_LAYERS(object)[i].anim;
			n = OBJ_LAYERS(object)[i].frame;
			SCALE_VEC(scale[index][0], anim->frames[n].scale, OBJ_LAYERS(object)[i].weight);
			SCALE_VEC(offset[index][0], anim->frames[n].offset, OBJ_LAYERS(object)[i].weight);
			SCALE_VEC(scale[index][1], anim->frames[layer->next_frame].scale, layer->weight);
			SCALE_VEC(offset[index][1], anim->frames[layer->next_frame].offset, layer->weight);
			d3_CalcMorphFrameWeights(layer, &weight[index][1], &weight[index][0]);
			SCALE_VEC(scale[index][0], scale[index][0], weight[index][0]);
			SCALE_VEC(offset[index][0], offset[index][0], weight[index][0]);
			SCALE_VEC(scale[index][1], scale[index][1], weight[index][1]);
			SCALE_VEC(offset[index][1], offset[index][1], weight[index][1]);
			position[index][0] = anim->frames[n].positions;
			position[index][1] = anim->frames[layer->next_frame].positions;
			normal[index][0] = anim->frames[n].normals;
			normal[index][1] = anim->frames[layer->next_frame].normals;
			if (radius != 0) {
				*radius = MAX(*radius, MAX(anim->frames[n].radius, anim->frames[layer->next_frame].radius));
			}
			if (index > 0) {
				count++;
			}
		}
	}

	switch (count) {
	case 1:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			MORPH_VERTEX* first;
			int k;

			first = vertex;
			vertex->x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
						offset[0][0][0] + scale[0][1][0] * (float) position[0][1][i * 3] + offset[0][1][0];
			vertex->y = ((MORPH_POINT*) mesh->vertexPositions)[i].y +
						scale[0][0][1] * (float) position[0][0][i * 3 + 1] + offset[0][0][1] +
						scale[0][1][1] * (float) position[0][1][i * 3 + 1] + offset[0][1][1];
			vertex->z = ((MORPH_POINT*) mesh->vertexPositions)[i].z +
						scale[0][0][2] * (float) position[0][0][i * 3 + 2] + offset[0][0][2] +
						scale[0][1][2] * (float) position[0][1][i * 3 + 2] + offset[0][1][2];
			vertex->nx = ((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1];
			vertex->nx *= 0.007843138f;
			vertex->ny = ((float) normal[0][0][i * 3 + 1] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 1] - 128.0f) * weight[0][1];
			vertex->ny *= 0.007843138f;
			vertex->nz = ((float) normal[0][0][i * 3 + 2] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 2] - 128.0f) * weight[0][1];
			vertex->nz *= 0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = first->x;
				vertex->y = first->y;
				vertex->z = first->z;
				vertex->nx = first->nx;
				vertex->ny = first->ny;
				vertex->nz = first->nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	case 2:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			MORPH_VERTEX* first;
			int k;

			first = vertex;
			vertex->x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
						offset[0][0][0] + scale[0][1][0] * (float) position[0][1][i * 3] + offset[0][1][0] +
						scale[1][0][0] * (float) position[1][0][i * 3] + offset[1][0][0] +
						scale[1][1][0] * (float) position[1][1][i * 3] + offset[1][1][0];
			vertex->y = ((MORPH_POINT*) mesh->vertexPositions)[i].y +
						scale[0][0][1] * (float) position[0][0][i * 3 + 1] + offset[0][0][1] +
						scale[0][1][1] * (float) position[0][1][i * 3 + 1] + offset[0][1][1] +
						scale[1][0][1] * (float) position[1][0][i * 3 + 1] + offset[1][0][1] +
						scale[1][1][1] * (float) position[1][1][i * 3 + 1] + offset[1][1][1];
			vertex->z = ((MORPH_POINT*) mesh->vertexPositions)[i].z +
						scale[0][0][2] * (float) position[0][0][i * 3 + 2] + offset[0][0][2] +
						scale[0][1][2] * (float) position[0][1][i * 3 + 2] + offset[0][1][2] +
						scale[1][0][2] * (float) position[1][0][i * 3 + 2] + offset[1][0][2] +
						scale[1][1][2] * (float) position[1][1][i * 3 + 2] + offset[1][1][2];
			vertex->nx = ((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1];
			vertex->nx *= 0.007843138f;
			vertex->ny = ((float) normal[0][0][i * 3 + 1] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 1] - 128.0f) * weight[0][1];
			vertex->ny *= 0.007843138f;
			vertex->nz = ((float) normal[0][0][i * 3 + 2] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 2] - 128.0f) * weight[0][1];
			vertex->nz *= 0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = first->x;
				vertex->y = first->y;
				vertex->z = first->z;
				vertex->nx = first->nx;
				vertex->ny = first->ny;
				vertex->nz = first->nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	case 3:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			MORPH_VERTEX* first;
			int k;

			first = vertex;
			vertex->x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
						offset[0][0][0] + scale[0][1][0] * (float) position[0][1][i * 3] + offset[0][1][0] +
						scale[1][0][0] * (float) position[1][0][i * 3] + offset[1][0][0] +
						scale[1][1][0] * (float) position[1][1][i * 3] + offset[1][1][0] +
						scale[2][0][0] * (float) position[2][0][i * 3] + offset[2][0][0] +
						scale[2][1][0] * (float) position[2][1][i * 3] + offset[2][1][0];
			vertex->y = ((MORPH_POINT*) mesh->vertexPositions)[i].y +
						scale[0][0][1] * (float) position[0][0][i * 3 + 1] + offset[0][0][1] +
						scale[0][1][1] * (float) position[0][1][i * 3 + 1] + offset[0][1][1] +
						scale[1][0][1] * (float) position[1][0][i * 3 + 1] + offset[1][0][1] +
						scale[1][1][1] * (float) position[1][1][i * 3 + 1] + offset[1][1][1] +
						scale[2][0][1] * (float) position[2][0][i * 3 + 1] + offset[2][0][1] +
						scale[2][1][1] * (float) position[2][1][i * 3 + 1] + offset[2][1][1];
			vertex->z = ((MORPH_POINT*) mesh->vertexPositions)[i].z +
						scale[0][0][2] * (float) position[0][0][i * 3 + 2] + offset[0][0][2] +
						scale[0][1][2] * (float) position[0][1][i * 3 + 2] + offset[0][1][2] +
						scale[1][0][2] * (float) position[1][0][i * 3 + 2] + offset[1][0][2] +
						scale[1][1][2] * (float) position[1][1][i * 3 + 2] + offset[1][1][2] +
						scale[2][0][2] * (float) position[2][0][i * 3 + 2] + offset[2][0][2] +
						scale[2][1][2] * (float) position[2][1][i * 3 + 2] + offset[2][1][2];
			vertex->nx = ((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1];
			vertex->nx *= 0.007843138f;
			vertex->ny = ((float) normal[0][0][i * 3 + 1] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 1] - 128.0f) * weight[0][1];
			vertex->ny *= 0.007843138f;
			vertex->nz = ((float) normal[0][0][i * 3 + 2] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 2] - 128.0f) * weight[0][1];
			vertex->nz *= 0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = first->x;
				vertex->y = first->y;
				vertex->z = first->z;
				vertex->nx = first->nx;
				vertex->ny = first->ny;
				vertex->nz = first->nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	}
}
#endif
