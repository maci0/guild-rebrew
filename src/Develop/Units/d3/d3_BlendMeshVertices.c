/*
 * Blend the visible morph layers of an object into its vertex buffer.
 *
 * Each of the three layers contributes its current and its next frame. A frame
 * stores byte positions with a scale and an offset, and byte normals. The
 * layer returned by d3_SelectBaseMorphSlot takes entry 0; its normals are the
 * ones that reach the vertices. Every mesh point is repeated once per texture
 * coordinate pair that uses it.
 */

#include "Develop/Units/d3/d3_mesh.h"

#include <stddef.h>

/* SIZE 0xc0 */
typedef struct MORPH_FRAME {
	char unbekannt_00[8];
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
	char unbekannt_000[0x15c];
	MORPH_FRAME* frames; /* 0x15c */
} MORPH_ANIM;

/* SIZE 0x7c */
typedef struct MORPH_LAYER {
	int frame;      /* 0x00 */
	int next_frame; /* 0x04 */
	char unbekannt_08[0x38];
	float weight; /* 0x40 */
	char unbekannt_44[0x24];
	MORPH_ANIM* anim; /* 0x68 */
	char unbekannt_6c[0x10];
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

/* The native walk keeps its pointer at the next_frame field of the layer. */
#define LAYER ((MORPH_LAYER*) (next_frame - offsetof(MORPH_LAYER, next_frame)))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

MORPH_LAYER* d3_SelectBaseMorphSlot(int object);
void d3_CalcMorphFrameWeights(MORPH_LAYER* layer, float* next_weight, float* weight);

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
	char* next_frame;
	D3_MESH* mesh;
	int* uv;
	int count;
	int i;
	int k;
	int o0;
	int o1;
	int o2;
	float* y;
	float* z;
	float* nx;
	float* ny;
	float* nz;

	base = d3_SelectBaseMorphSlot(object);
	mesh = OBJ_MESH(object);
	uv = (int*) mesh->vertexIdPairs;
	count = 1;
	next_frame = (char*) &OBJ_LAYERS(object)->next_frame;
	for (i = 0; i < 3; i++, next_frame += sizeof(MORPH_LAYER)) {
		if (LAYER->anim != 0 && LAYER->weight != 0.0f) {
			int index;
			float f;
			float s0x, s0y, s0z;
			float o0x, o0y, o0z;
			float s1x, s1y, s1z;
			float o1x, o1y, o1z;
			MORPH_FRAME* frame;
			MORPH_FRAME* next;

			if (base == LAYER) {
				index = 0;
			}
			else {
				index = count;
			}
			frame = &LAYER->anim->frames[LAYER->frame];
			f = LAYER->weight;
			s0x = f * frame->scale[0];
			scale[index][0][0] = s0x;
			f = LAYER->weight;
			s0y = f * frame->scale[1];
			scale[index][0][1] = s0y;
			f = LAYER->weight;
			s0z = f * frame->scale[2];
			scale[index][0][2] = s0z;
			f = LAYER->weight;
			o0x = f * frame->offset[0];
			offset[index][0][0] = o0x;
			f = LAYER->weight;
			o0y = f * frame->offset[1];
			offset[index][0][1] = o0y;
			f = LAYER->weight;
			o0z = f * frame->offset[2];
			offset[index][0][2] = o0z;
			next = &LAYER->anim->frames[LAYER->next_frame];
			f = LAYER->weight;
			s1x = f * next->scale[0];
			scale[index][1][0] = s1x;
			f = LAYER->weight;
			s1y = f * next->scale[1];
			scale[index][1][1] = s1y;
			f = LAYER->weight;
			s1z = f * next->scale[2];
			scale[index][1][2] = s1z;
			f = LAYER->weight;
			o1x = f * next->offset[0];
			offset[index][1][0] = o1x;
			f = LAYER->weight;
			o1y = f * next->offset[1];
			offset[index][1][1] = o1y;
			f = LAYER->weight;
			o1z = f * next->offset[2];
			offset[index][1][2] = o1z;
			d3_CalcMorphFrameWeights(LAYER, &weight[index][1], &weight[index][0]);
			f = weight[index][0];
			scale[index][0][0] = f * s0x;
			f = weight[index][0];
			scale[index][0][1] = f * s0y;
			f = weight[index][0];
			scale[index][0][2] = f * s0z;
			f = weight[index][0];
			offset[index][0][0] = f * o0x;
			f = weight[index][0];
			offset[index][0][1] = f * o0y;
			f = weight[index][0];
			offset[index][0][2] = f * o0z;
			f = weight[index][1];
			scale[index][1][0] = f * s1x;
			f = weight[index][1];
			scale[index][1][1] = f * s1y;
			f = weight[index][1];
			scale[index][1][2] = f * s1z;
			f = weight[index][1];
			offset[index][1][0] = f * o1x;
			f = weight[index][1];
			offset[index][1][1] = f * o1y;
			f = weight[index][1];
			offset[index][1][2] = f * o1z;
			position[index][0] = frame->positions;
			position[index][1] = next->positions;
			normal[index][0] = frame->normals;
			normal[index][1] = next->normals;
			if (radius != 0) {
				*radius = MAX(*radius, MAX(frame->radius, next->radius));
			}
			if (index > 0) {
				count++;
			}
		}
	}

	switch (count) {
	case 3:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			float* x;

			o0 = i * 3;
			o1 = o0 + 1;
			o2 = o0 + 2;
			x = &vertex->x;
			*x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
				 scale[0][1][0] * (float) position[0][1][i * 3] + scale[1][0][0] * (float) position[1][0][i * 3] +
				 scale[1][1][0] * (float) position[1][1][i * 3] + scale[2][0][0] * (float) position[2][0][i * 3] +
				 scale[2][1][0] * (float) position[2][1][i * 3] + offset[0][0][0] + offset[0][1][0] + offset[1][0][0] +
				 offset[1][1][0] + offset[2][0][0] + offset[2][1][0];
			y = &vertex->y;
			*y = ((MORPH_POINT*) mesh->vertexPositions)[i].y + scale[0][0][1] * (float) position[0][0][o1] +
				 scale[0][1][1] * (float) position[0][1][o1] + scale[1][0][1] * (float) position[1][0][o1] +
				 scale[1][1][1] * (float) position[1][1][o1] + scale[2][0][1] * (float) position[2][0][o1] +
				 scale[2][1][1] * (float) position[2][1][o1] + offset[0][0][1] + offset[0][1][1] + offset[1][0][1] +
				 offset[1][1][1] + offset[2][0][1] + offset[2][1][1];
			z = &vertex->z;
			*z = ((MORPH_POINT*) mesh->vertexPositions)[i].z + scale[0][0][2] * (float) position[0][0][o2] +
				 scale[1][0][2] * (float) position[1][0][o2] + scale[1][1][2] * (float) position[1][1][o2] +
				 scale[2][0][2] * (float) position[2][0][o2] + scale[2][1][2] * (float) position[2][1][o2] +
				 scale[0][1][2] * (float) position[0][1][o2] + offset[0][0][2] + offset[0][1][2] + offset[1][0][2] +
				 offset[1][1][2] + offset[2][0][2] + offset[2][1][2];
			nx = &vertex->nx;
			*nx = (((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			ny = &vertex->ny;
			*ny = (((float) normal[0][0][o1] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][o1] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			nz = &vertex->nz;
			*nz = (((float) normal[0][0][o2] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][o2] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = *x;
				vertex->y = *y;
				vertex->z = *z;
				vertex->nx = *nx;
				vertex->ny = *ny;
				vertex->nz = *nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	case 2:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			float* x;

			o0 = i * 3;
			o1 = o0 + 1;
			o2 = o0 + 2;
			x = &vertex->x;
			*x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
				 scale[0][1][0] * (float) position[0][1][i * 3] + scale[1][0][0] * (float) position[1][0][i * 3] +
				 scale[1][1][0] * (float) position[1][1][i * 3] + offset[0][0][0] + offset[0][1][0] + offset[1][0][0] +
				 offset[1][1][0];
			y = &vertex->y;
			*y = ((MORPH_POINT*) mesh->vertexPositions)[i].y + scale[0][0][1] * (float) position[0][0][o1] +
				 scale[0][1][1] * (float) position[0][1][o1] + scale[1][0][1] * (float) position[1][0][o1] +
				 scale[1][1][1] * (float) position[1][1][o1] + offset[0][0][1] + offset[0][1][1] + offset[1][0][1] +
				 offset[1][1][1];
			z = &vertex->z;
			*z = ((MORPH_POINT*) mesh->vertexPositions)[i].z + scale[0][0][2] * (float) position[0][0][o2] +
				 scale[0][1][2] * (float) position[0][1][o2] + scale[1][0][2] * (float) position[1][0][o2] +
				 scale[1][1][2] * (float) position[1][1][o2] + offset[0][0][2] + offset[0][1][2] + offset[1][0][2] +
				 offset[1][1][2];
			nx = &vertex->nx;
			*nx = (((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			ny = &vertex->ny;
			*ny = (((float) normal[0][0][o1] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][o1] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			nz = &vertex->nz;
			*nz = (((float) normal[0][0][o2] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][o2] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = *x;
				vertex->y = *y;
				vertex->z = *z;
				vertex->nx = *nx;
				vertex->ny = *ny;
				vertex->nz = *nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	case 1:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			float* x;

			o0 = i * 3;
			o1 = o0 + 1;
			o2 = o0 + 2;
			x = &vertex->x;
			*x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
				 scale[0][1][0] * (float) position[0][1][i * 3] + offset[0][0][0] + offset[0][1][0];
			y = &vertex->y;
			*y = ((MORPH_POINT*) mesh->vertexPositions)[i].y + scale[0][0][1] * (float) position[0][0][o1] +
				 scale[0][1][1] * (float) position[0][1][o1] + offset[0][0][1] + offset[0][1][1];
			z = &vertex->z;
			*z = ((MORPH_POINT*) mesh->vertexPositions)[i].z + scale[0][0][2] * (float) position[0][0][o2] +
				 scale[0][1][2] * (float) position[0][1][o2] + offset[0][0][2] + offset[0][1][2];
			nx = &vertex->nx;
			*nx = (((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			ny = &vertex->ny;
			*ny = (((float) normal[0][0][o1] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][o1] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			nz = &vertex->nz;
			*nz = (((float) normal[0][0][o2] - 128.0f) * weight[0][0] +
				   ((float) normal[0][1][o2] - 128.0f) * weight[0][1]) *
				  0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = *x;
				vertex->y = *y;
				vertex->z = *z;
				vertex->nx = *nx;
				vertex->ny = *ny;
				vertex->nz = *nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	}
}
