/*
 * Terrain route vertex builder.
 *
 * Walks the three 0x7c-byte route schicht_zahl that hang off the entity at +0x32c,
 * blends both frame records of every visible layer into per-layer weights,
 * then expands a per-cell vertex vertex_zahl from a1: the six blended floats per
 * vertex plus two id_paare per vertex, and widens the layer height bound through a3.
 *
 * Reconstructed from the native range 0x435910..0x43692e. Hex offsets are
 * native field offsets; the names are local to this file.
 *
 * Shape notes:
 *   - the body needs address-taken aggregates, so the frame is
 *     `sub esp,0x154` before the four callee-saved pushes;
 *   - every visible layer with a non-zero blend index bumps the layer counter,
 *     and the counter selects one of three unrolled emission blocks, so the
 *     source duplicates the emission per layer vertex_zahl as well;
 *   - each 0xc0-byte frame record carries two 3-float vectors (+0x08, +0x14)
 *     and two byte-grid taps (+0xb4, +0xb8). The first record's weights are
 *     scaled by m[ei][0], the second record's by m[entity_i][1];
 *   - the byte taps are lane grids: the three vertex components read bytes
 *     o+0, o+1 and o+2 with o = 3 * cell;
 *   - the id_paare come from layout+0x294, two ints per vertex; the per-cell vertex
 *     vertex_zahl comes from the int array at a1, one int per cell;
 *   - the heights come from layout+0x27c, three floats per cell.
 *
 * Native facts: the layer walk compares the layer against local slot
 * [esp+0x64], which d3_SelectBaseMorphSlot's return value fills at 0x435927 (the store
 * runs before the argument pop, so it is [esp+0x68] there); `first` holds it.
 */

#include "Develop/Units/d3/d3_mesh.h"

extern float flt_0_007843138;
extern float flt_128_0;
#if defined(REBREW_GOLDDETL)
#define F_STEP_BIAS flt_128_0
#define F_STEP_K flt_0_007843138
#else
#define F_STEP_BIAS (flt_128_0)
#define F_STEP_K (*(float*) 0x662c78)
#endif

#define LAYER_BASE 0x32c
#define LAYER_STRIDE 0x7c
#define REC_STRIDE 0xc0
#define CELL_STRIDE 3
#define VERTEX_STRIDE 0x20

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* 0xc0-byte frame record: two 3-float vectors plus two byte-grid taps. */
typedef struct Rec {
	unsigned char pad00[0x08];
	float b[3]; /* +0x08 */
	float a[3]; /* +0x14 */
	unsigned char pad20[0x94];
	unsigned char* p0; /* +0xb4 */
	unsigned char* p1; /* +0xb8 */
	unsigned char padbc[4];
} Rec;

/* 0x20-byte output vertex: six floats plus two id_paare. */
typedef struct Vertex {
	float f[6];
	int id[2];
} Vertex;

int* d3_SelectBaseMorphSlot(int entity);
void d3_CalcMorphFrameWeights(unsigned char* blend, float* w1, float* w0);

/* ADDRESS: GOLDTL 0x00435910 */
/* ADDRESS: GOLDDETL 0x0042ee30 */
void d3_BlendMeshVertices(int entity, int* vertexCounts, Vertex* vertices, float* bounds)
{
	unsigned char* layer = 0;
	D3_MESH* layout;
	int* id_paare;
	int vertex_zahl;
	Rec* r0;
	Rec* r1;
	unsigned char* tapA[3][2];
	unsigned char* tapB[3][2];
	float m[3][2];
	float wC[3][2][3];
	float wA[3][2][3];
	unsigned char* first = 0;
	int schicht_zahl;
	int entity_i;
	int element;
	int k;
	int o;
	int o1;
	int o2;
	Vertex* v;
	float *p0, *p1, *p2, *p3, *p4, *p5;
	float t0, t1, t2, t3, t4, t5;
	float t6, t7, t8, t9, t10, t11;

	first = (unsigned char*) d3_SelectBaseMorphSlot(entity);
	layout = (D3_MESH*) *(int*) ((unsigned char*) entity + 0x318);
	id_paare = (int*) layout->vertexIdPairs;
	vertex_zahl = 1;
	layer = (unsigned char*) entity + LAYER_BASE;
	schicht_zahl = 3;

	/* ---- layer walk: blend both records of every visible layer ---- */
	do {
		if (*(unsigned char**) (layer + 0x64) != 0 && *(float*) (layer + 0x3c) != 0.0f) {
			entity_i = first != (unsigned char*) (layer - 4) ? vertex_zahl : 0;
			r0 = (Rec*) ((unsigned char*) *(int*) (*(int*) (layer + 0x64) + 0x15c) + *(int*) (layer - 4) * REC_STRIDE);

			t0 = *(float*) (layer + 0x3c);
			t0 *= r0->a[0];
			wA[entity_i][0][0] = t0;
			t1 = *(float*) (layer + 0x3c);
			t1 *= r0->a[1];
			wA[entity_i][0][1] = t1;
			t2 = *(float*) (layer + 0x3c);
			t2 *= r0->a[2];
			wA[entity_i][0][2] = t2;
			t3 = *(float*) (layer + 0x3c);
			t3 *= r0->b[0];
			wC[entity_i][0][0] = t3;
			t4 = *(float*) (layer + 0x3c);
			t4 *= r0->b[1];
			wC[entity_i][0][1] = t4;
			t5 = *(float*) (layer + 0x3c);
			t5 *= r0->b[2];
			wC[entity_i][0][2] = t5;
			r1 = (Rec*) ((unsigned char*) *(int*) (*(int*) (layer + 0x64) + 0x15c) + *(int*) (layer) *REC_STRIDE);
			t6 = *(float*) (layer + 0x3c);
			t6 *= r1->a[0];
			wA[entity_i][1][0] = t6;
			t7 = *(float*) (layer + 0x3c);
			t7 *= r1->a[1];
			wA[entity_i][1][1] = t7;
			t8 = *(float*) (layer + 0x3c);
			t8 *= r1->a[2];
			wA[entity_i][1][2] = t8;
			t9 = *(float*) (layer + 0x3c);
			t9 *= r1->b[0];
			wC[entity_i][1][0] = t9;
			t10 = *(float*) (layer + 0x3c);
			t10 *= r1->b[1];
			wC[entity_i][1][1] = t10;
			t11 = *(float*) (layer + 0x3c);
			t11 *= r1->b[2];
			wC[entity_i][1][2] = t11;

			d3_CalcMorphFrameWeights(layer - 4, &m[entity_i][1], &m[entity_i][0]);

			wA[entity_i][0][0] = m[entity_i][0] * t0;
			wA[entity_i][0][1] = m[entity_i][0] * t1;
			wA[entity_i][0][2] = m[entity_i][0] * t2;
			wC[entity_i][0][0] = m[entity_i][0] * t3;
			wC[entity_i][0][1] = m[entity_i][0] * t4;
			wC[entity_i][0][2] = m[entity_i][0] * t5;
			wC[entity_i][0][1] = m[entity_i][0] * t4;
			wA[entity_i][1][0] = m[entity_i][1] * t6;
			wA[entity_i][1][1] = m[entity_i][1] * t7;
			wA[entity_i][1][2] = m[entity_i][1] * t8;
			wC[entity_i][1][0] = m[entity_i][1] * t9;
			wA[entity_i][1][2] = m[entity_i][1] * t8;
			wC[entity_i][1][1] = m[entity_i][1] * t10;
			wC[entity_i][1][2] = m[entity_i][1] * t11;

			tapA[entity_i][1] = r1->p0;
			tapB[entity_i][0] = r0->p1;
			tapA[entity_i][0] = r0->p0;
			tapB[entity_i][1] = r1->p1;

			if (bounds != 0) {
				*bounds = MAX(*bounds, MAX(*(float*) ((char*) r0 + 0x38), *(float*) ((char*) r1 + 0x38)));
			}
			if (entity_i > 0) {
				vertex_zahl++;
			}
		}
		layer += LAYER_STRIDE;
	} while (--schicht_zahl);

	/* ---- emission: one unrolled block per visible layer vertex_zahl ---- */
	switch (vertex_zahl) {
	case 3:
		v = vertices;
		o = 0;
		for (schicht_zahl = 0; schicht_zahl < *(int*) ((unsigned char*) entity + 0x310); schicht_zahl++) {
			o2 = o + 2;
			o1 = o + 1;
			p0 = &v->f[0];
			*p0 = (float) tapA[2][1][o] * wA[2][1][0] + (float) tapA[1][0][o] * wA[1][0][0] +
				  (float) tapA[0][0][o] * wA[0][0][0] + (float) tapA[0][1][o] * wA[0][1][0] +
				  (float) tapA[2][0][o] * wA[2][0][0] + (float) tapA[1][1][o] * wA[1][1][0] +
				  ((float*) layout->vertexPositions)[o] + wC[2][1][0] + wC[2][0][0] + wC[1][1][0] + wC[1][0][0] +
				  wC[0][0][0] + wC[0][1][0];
			p1 = &v->f[1];
			*p1 = (float) tapA[2][1][o1] * wA[2][1][1] + (float) tapA[1][0][o1] * wA[1][0][1] +
				  (float) tapA[0][0][o1] * wA[0][0][1] + (float) tapA[0][1][o1] * wA[0][1][1] +
				  (float) tapA[2][0][o1] * wA[2][0][1] + (float) tapA[1][1][o1] * wA[1][1][1] +
				  ((float*) layout->vertexPositions)[o1] + wC[2][1][1] + wC[2][0][1] + wC[1][1][1] + wC[1][0][1] +
				  wC[0][1][1] + wC[0][0][1];
			p2 = &v->f[2];
			*p2 = (float) tapA[2][1][o2] * wA[2][1][2] + (float) tapA[1][0][o2] * wA[1][0][2] +
				  (float) tapA[0][0][o2] * wA[0][0][2] + (float) tapA[0][1][o2] * wA[0][1][2] +
				  (float) tapA[2][0][o2] * wA[2][0][2] + (float) tapA[1][1][o2] * wA[1][1][2] +
				  ((float*) layout->vertexPositions)[o2] + wC[2][1][2] + wC[2][0][2] + wC[1][1][2] + wC[1][0][2] +
				  wC[0][1][2] + wC[0][0][2];
			p3 = &v->f[3];
			*p3 = (((float) tapB[0][0][o] - F_STEP_BIAS) * m[0][0] + ((float) tapB[0][1][o] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			p4 = &v->f[4];
			*p4 = (((float) tapB[0][0][o + 1] - F_STEP_BIAS) * m[0][0] +
				   ((float) tapB[0][1][o + 1] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			p5 = &v->f[5];
			*p5 = (((float) tapB[0][0][o + 2] - F_STEP_BIAS) * m[0][0] +
				   ((float) tapB[0][1][o + 2] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			if (*vertexCounts > 0) {
				v->id[0] = id_paare[0];
				v->id[1] = id_paare[1];
				id_paare += 2;
			}
			v++;
			for (k = 1; k < *vertexCounts; k++) {
				v->f[0] = *p0;
				v->f[1] = *p1;
				v->f[2] = *p2;
				v->f[3] = *p3;
				v->f[4] = *p4;
				v->f[5] = *p5;
				v->id[0] = id_paare[0];
				v->id[1] = id_paare[1];
				v++;
				id_paare += 2;
			}
			o += CELL_STRIDE;
			vertexCounts++;
		}
		return;

	case 2:
		v = vertices;
		o = 0;
		for (schicht_zahl = 0; *(int*) ((unsigned char*) entity + 0x310) > schicht_zahl; schicht_zahl++) {
			o2 = o + 2;
			o1 = o + 1;
			p0 = &v->f[0];
			*p0 = (float) tapA[1][1][o] * wA[1][1][0] + (float) tapA[1][0][o] * wA[1][0][0] +
				  (float) tapA[0][1][o] * wA[0][1][0] + (float) tapA[0][0][o] * wA[0][0][0] +
				  ((float*) layout->vertexPositions)[o] + wC[1][1][0] + wC[1][0][0] + wC[0][1][0] + wC[0][0][0];
			p1 = &v->f[1];
			*p1 = (float) tapA[1][1][o1] * wA[1][1][1] + (float) tapA[1][0][o1] * wA[1][0][1] +
				  (float) tapA[0][1][o1] * wA[0][1][1] + (float) tapA[0][0][o1] * wA[0][0][1] +
				  ((float*) layout->vertexPositions)[o1] + wC[1][1][1] + wC[1][0][1] + wC[0][1][1] + wC[0][0][1];
			p2 = &v->f[2];
			*p2 = (float) tapA[1][1][o2] * wA[1][1][2] + (float) tapA[1][0][o2] * wA[1][0][2] +
				  (float) tapA[0][1][o2] * wA[0][1][2] + (float) tapA[0][0][o2] * wA[0][0][2] +
				  ((float*) layout->vertexPositions)[o2] + wC[1][1][2] + wC[1][0][2] + wC[0][1][2] + wC[0][0][2];
			p3 = &v->f[3];
			*p3 = (((float) tapB[0][0][o] - F_STEP_BIAS) * m[0][0] + ((float) tapB[0][1][o] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			p4 = &v->f[4];
			*p4 = (((float) tapB[0][0][o + 1] - F_STEP_BIAS) * m[0][0] +
				   ((float) tapB[0][1][o + 1] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			p5 = &v->f[5];
			*p5 = (((float) tapB[0][0][o + 2] - F_STEP_BIAS) * m[0][0] +
				   ((float) tapB[0][1][o + 2] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			if (*vertexCounts > 0) {
				v->id[0] = id_paare[0];
				v->id[1] = id_paare[1];
				id_paare += 2;
			}
			v++;
			for (k = 1; k < *vertexCounts; k++) {
				v->f[0] = *p0;
				v->f[1] = *p1;
				v->f[2] = *p2;
				v->f[3] = *p3;
				v->f[4] = *p4;
				v->f[5] = *p5;
				v->id[0] = id_paare[0];
				v->id[1] = id_paare[1];
				v++;
				id_paare += 2;
			}
			vertexCounts++;
			o += CELL_STRIDE;
		}
		return;

	case 1:
		v = vertices;
		o = 0;
		for (schicht_zahl = 0; schicht_zahl < *(int*) ((unsigned char*) entity + 0x310); schicht_zahl++) {
			o = (0) + schicht_zahl * CELL_STRIDE;
			o2 = o + 2;
			o1 = o + 1;
			p0 = &v->f[0];
			*p0 = (float) tapA[0][1][o] * wA[0][1][0] + (float) tapA[0][0][o] * wA[0][0][0] +
				  ((float*) layout->vertexPositions)[o] + wC[0][1][0] + wC[0][0][0];
			p1 = &v->f[1];
			*p1 = (float) tapA[0][1][o1] * wA[0][1][1] + (float) tapA[0][0][o1] * wA[0][0][1] +
				  ((float*) layout->vertexPositions)[o1] + wC[0][1][1] + wC[0][0][1];
			p2 = &v->f[2];
			*p2 = (float) tapA[0][1][o2] * wA[0][1][2] + (float) tapA[0][0][o2] * wA[0][0][2] +
				  ((float*) layout->vertexPositions)[o2] + wC[0][1][2] + wC[0][0][2];
			p3 = &v->f[3];
			*p3 = (((float) tapB[0][0][o] - F_STEP_BIAS) * m[0][0] + ((float) tapB[0][1][o] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			p4 = &v->f[4];
			*p4 = (((float) tapB[0][0][o + 1] - F_STEP_BIAS) * m[0][0] +
				   ((float) tapB[0][1][o + 1] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			p5 = &v->f[5];
			*p5 = (((float) tapB[0][0][o + 2] - F_STEP_BIAS) * m[0][0] +
				   ((float) tapB[0][1][o + 2] - F_STEP_BIAS) * m[0][1]) *
				  F_STEP_K;
			if (*vertexCounts > 0) {
				v->id[0] = id_paare[0];
				v->id[1] = id_paare[1];
				id_paare += 2;
			}
			v++;
			for (k = 1; k < *vertexCounts; k++) {
				v->f[0] = *p0;
				v->f[1] = *p1;
				v->f[2] = *p2;
				v->f[3] = *p3;
				v->f[5] = *p5;
				v->f[4] = *p4;
				v->id[0] = id_paare[0];
				v->id[1] = id_paare[1];
				v++;
				id_paare += 2;
			}
			vertexCounts++;
			o += CELL_STRIDE;
		}
		return;
	}
}
