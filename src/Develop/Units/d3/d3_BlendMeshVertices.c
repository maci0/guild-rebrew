/*
 * Terrain route vertex builder.
 *
 * Walks the three 0x7c-byte route layers that hang off the entity at +0x32c,
 * blends both frame records of every visible layer into per-layer weights,
 * then expands a per-cell vertex count from a1: the six blended floats per
 * vertex plus two ids per vertex, and widens the layer height bound through a3.
 *
 * Reconstructed from the native range 0x435910..0x43692e. Hex offsets are
 * native field offsets; the names are local to this file.
 *
 * Shape notes:
 *   - the body needs address-taken aggregates, so the frame is
 *     `sub esp,0x154` before the four callee-saved pushes;
 *   - every visible layer with a non-zero blend index bumps the layer counter,
 *     and the counter selects one of three unrolled emission blocks, so the
 *     source duplicates the emission per layer count as well;
 *   - each 0xc0-byte frame record carries two 3-float vectors (+0x08, +0x14)
 *     and two byte-grid taps (+0xb4, +0xb8). The first record's weights are
 *     scaled by m[ei][0], the second record's by m[ei][1];
 *   - the byte taps are lane grids: the three vertex components read bytes
 *     o+0, o+1 and o+2 with o = 3 * cell;
 *   - the ids come from layout+0x294, two ints per vertex; the per-cell vertex
 *     count comes from the int array at a1, one int per cell;
 *   - the heights come from layout+0x27c, three floats per cell.
 *
 * Native facts: the layer walk compares the layer against local slot
 * [esp+0x64], which d3_SelectBaseMorphSlot's return value fills at 0x435927 (the store
 * runs before the argument pop, so it is [esp+0x68] there); `first` holds it.
 */

extern float flt_0_007843138;
extern float flt_128_0;
#if defined(REBREW_GOLDDE)
#define F_STEP_BIAS flt_128_0
#define F_STEP_K flt_0_007843138
#else
#define F_STEP_BIAS (*(float*) 0x662a7c)
#define F_STEP_K    (*(float*) 0x662c78)
#endif

#define LAYER_BASE   0x32c
#define LAYER_STRIDE 0x7c
#define REC_STRIDE   0xc0
#define CELL_STRIDE  3
#define VERTEX_STRIDE 0x20

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* 0xc0-byte frame record: two 3-float vectors plus two byte-grid taps. */
typedef struct Rec {
	unsigned char pad00[0x08];
	float b[3];		/* +0x08 */
	float a[3];		/* +0x14 */
	unsigned char pad20[0x94];
	unsigned char* p0;	/* +0xb4 */
	unsigned char* p1;	/* +0xb8 */
	unsigned char padbc[4];
} Rec;

/* 0x20-byte output vertex: six floats plus two ids. */
typedef struct Vertex {
	float f[6];
	int id[2];
} Vertex;

int* __cdecl d3_SelectBaseMorphSlot(int entity);
void __cdecl d3_CalcMorphFrameWeights(unsigned char* blend, float* w1, float* w0);

/* ADDRESS: GOLDTL 0x00435910 */
/* ADDRESS: GOLDDE 0x0042ee30 */
void __cdecl d3_BlendMeshVertices(int entity, int* vertexCounts, Vertex* vertices, float* bounds)
{
	unsigned char* layout;
	unsigned char* grid;
	int* ids;
	unsigned char* layer;
	unsigned char* b;
	unsigned char* first;
	unsigned char* recs;
	Rec* r0;
	Rec* r1;
	float wC[3][2][3];
	float wA[3][2][3];
	unsigned char* tapB[3][2];
	unsigned char* tapA[3][2];
	float m[3][2];
	float t0, t1, t2, t3, t4, t5;
	float t6, t7, t8, t9, t10, t11;
	int count;
	int layers;
	int ei;
	int n;
	int item;
	int k;
	int c;
	int o;
	Vertex* v;
	float *p0, *p1, *p2, *p3, *p4, *p5;

	first = (unsigned char*) d3_SelectBaseMorphSlot(entity);
	layout = (unsigned char*) *(int*) ((unsigned char*) entity + 0x318);
	grid = (unsigned char*) *(int*) (layout + 0x294);
	ids = (int*) grid;
	count = 1;
	layer = (unsigned char*) entity + LAYER_BASE;
	layers = 3;

	/* ---- layer walk: blend both records of every visible layer ---- */
	do {
		if (*(unsigned char**) (layer + 0x64) != 0 &&
		    *(float*) (layer + 0x3c) != 0.0f) {
			b = layer - 4;
			ei = (b == first) ? 0 : count;
			recs = (unsigned char*) *(int*) (*(int*) (layer + 0x64) + 0x15c);
			r0 = (Rec*) (recs + *(int*) (layer - 4) * REC_STRIDE);
			r1 = (Rec*) (recs + *(int*) (layer) * REC_STRIDE);

			t0 = *(float*) (layer + 0x3c) * r0->a[0];
			wA[ei][0][0] = t0;
			t1 = *(float*) (layer + 0x3c) * r0->a[1];
			wA[ei][0][1] = t1;
			t2 = *(float*) (layer + 0x3c) * r0->a[2];
			wA[ei][0][2] = t2;
			t3 = *(float*) (layer + 0x3c) * r0->b[0];
			wC[ei][0][0] = t3;
			t4 = *(float*) (layer + 0x3c) * r0->b[1];
			wC[ei][0][1] = t4;
			t5 = *(float*) (layer + 0x3c) * r0->b[2];
			wC[ei][0][2] = t5;
			t6 = *(float*) (layer + 0x3c) * r1->a[0];
			wA[ei][1][0] = t6;
			t7 = *(float*) (layer + 0x3c) * r1->a[1];
			wA[ei][1][1] = t7;
			t8 = *(float*) (layer + 0x3c) * r1->a[2];
			wA[ei][1][2] = t8;
			t9 = *(float*) (layer + 0x3c) * r1->b[0];
			wC[ei][1][0] = t9;
			t10 = *(float*) (layer + 0x3c) * r1->b[1];
			wC[ei][1][1] = t10;
			t11 = *(float*) (layer + 0x3c) * r1->b[2];
			wC[ei][1][2] = t11;

			d3_CalcMorphFrameWeights(b, &m[ei][1], &m[ei][0]);

			wA[ei][0][0] = m[ei][0] * t0;
			wA[ei][0][1] = m[ei][0] * t1;
			wA[ei][0][2] = m[ei][0] * t2;
			wC[ei][0][0] = m[ei][0] * t3;
			wC[ei][0][1] = m[ei][0] * t4;
			wC[ei][0][2] = m[ei][0] * t5;
			wA[ei][1][0] = m[ei][1] * t6;
			wA[ei][1][1] = m[ei][1] * t7;
			wA[ei][1][2] = m[ei][1] * t8;
			wC[ei][1][0] = m[ei][1] * t9;
			wC[ei][1][1] = m[ei][1] * t10;
			wC[ei][1][2] = m[ei][1] * t11;

			tapA[ei][0] = r0->p0;
			tapA[ei][1] = r1->p0;
			tapB[ei][1] = r1->p1;
			tapB[ei][0] = r0->p1;

			/* the macro expands MIN twice, so the native re-reads the
			   two +0x38 fields for the second MIN */
			if (bounds != 0) {
				*bounds = MAX(*bounds, MIN(*(float*) ((char*) r0 + 0x38),
					*(float*) ((char*) r1 + 0x38)));
			}
			if (ei > 0) {
				count++;
			}
		}
		layer += LAYER_STRIDE;
	} while (--layers);

	/* ---- emission: one unrolled block per visible layer count ---- */
	switch (count) {
	case 3:
		n = *(int*) ((unsigned char*) entity + 0x310);
		if (n <= 0) {
			return;
		}
		v = vertices;
		for (item = 0; n > item; item++) {
			o = item * CELL_STRIDE;
			p0 = &v->f[0];
			*p0 = (float) tapA[2][1][o] * wA[2][1][0] +
				(float) tapA[1][0][o] * wA[1][0][0] +
				(float) tapA[0][0][o] * wA[0][0][0] +
				(float) tapA[0][1][o] * wA[0][1][0] +
				(float) tapA[2][0][o] * wA[2][0][0] +
				(float) tapA[1][1][o] * wA[1][1][0] +
				((float*) *(int*) (layout + 0x27c))[o] + wC[2][1][0] + wC[2][0][0] +
				wC[1][1][0] + wC[1][0][0] + wC[0][1][0] + wC[0][0][0];
			p1 = &v->f[1];
			*p1 = (float) tapA[2][1][o + 1] * wA[2][1][1] +
				(float) tapA[1][0][o + 1] * wA[1][0][1] +
				(float) tapA[0][0][o + 1] * wA[0][0][1] +
				(float) tapA[0][1][o + 1] * wA[0][1][1] +
				(float) tapA[2][0][o + 1] * wA[2][0][1] +
				(float) tapA[1][1][o + 1] * wA[1][1][1] +
				((float*) *(int*) (layout + 0x27c))[o + 1] + wC[2][1][1] + wC[2][0][1] +
				wC[1][1][1] + wC[1][0][1] + wC[0][1][1] + wC[0][0][1];
			p2 = &v->f[2];
			*p2 = (float) tapA[2][1][o + 2] * wA[2][1][2] +
				(float) tapA[1][0][o + 2] * wA[1][0][2] +
				(float) tapA[0][0][o + 2] * wA[0][0][2] +
				(float) tapA[0][1][o + 2] * wA[0][1][2] +
				(float) tapA[2][0][o + 2] * wA[2][0][2] +
				(float) tapA[1][1][o + 2] * wA[1][1][2] +
				((float*) *(int*) (layout + 0x27c))[o + 2] + wC[2][1][2] + wC[2][0][2] +
				wC[1][1][2] + wC[1][0][2] + wC[0][1][2] + wC[0][0][2];
			p3 = &v->f[3];
			*p3 = (((float) tapB[0][0][o] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			p4 = &v->f[4];
			*p4 = (((float) tapB[0][0][o + 1] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o + 1] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			p5 = &v->f[5];
			*p5 = (((float) tapB[0][0][o + 2] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o + 2] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			c = *vertexCounts;
			if (c > 0) {
				v->id[0] = ids[0];
				v->id[1] = ids[1];
				ids += 2;
			}
			v++;
			for (k = 1; k < c; k++) {
				v->f[0] = *p0;
				v->f[1] = *p1;
				v->f[2] = *p2;
				v->f[3] = *p3;
				v->f[4] = *p4;
				v->f[5] = *p5;
				v->id[0] = ids[0];
				v->id[1] = ids[1];
				ids += 2;
				v++;
			}
			vertexCounts++;
		}
		return;

	case 2:
		n = *(int*) ((unsigned char*) entity + 0x310);
		if (n <= 0) {
			return;
		}
		v = vertices;
		for (item = 0; item < n; item++) {
			o = item * CELL_STRIDE;
			p0 = &v->f[0];
			*p0 = (float) tapA[1][1][o] * wA[1][1][0] +
				(float) tapA[1][0][o] * wA[1][0][0] +
				(float) tapA[0][1][o] * wA[0][1][0] +
				(float) tapA[0][0][o] * wA[0][0][0] +
				((float*) *(int*) (layout + 0x27c))[o] + wC[1][1][0] + wC[1][0][0] +
				wC[0][1][0] + wC[0][0][0];
			p1 = &v->f[1];
			*p1 = (float) tapA[1][1][o + 1] * wA[1][1][1] +
				(float) tapA[1][0][o + 1] * wA[1][0][1] +
				(float) tapA[0][1][o + 1] * wA[0][1][1] +
				(float) tapA[0][0][o + 1] * wA[0][0][1] +
				((float*) *(int*) (layout + 0x27c))[o + 1] + wC[1][1][1] + wC[1][0][1] +
				wC[0][1][1] + wC[0][0][1];
			p2 = &v->f[2];
			*p2 = (float) tapA[1][1][o + 2] * wA[1][1][2] +
				(float) tapA[1][0][o + 2] * wA[1][0][2] +
				(float) tapA[0][1][o + 2] * wA[0][1][2] +
				(float) tapA[0][0][o + 2] * wA[0][0][2] +
				((float*) *(int*) (layout + 0x27c))[o + 2] + wC[1][1][2] + wC[1][0][2] +
				wC[0][1][2] + wC[0][0][2];
			p3 = &v->f[3];
			*p3 = (((float) tapB[0][0][o] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			p4 = &v->f[4];
			*p4 = (((float) tapB[0][0][o + 1] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o + 1] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			p5 = &v->f[5];
			*p5 = (((float) tapB[0][0][o + 2] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o + 2] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			c = *vertexCounts;
			if (c > 0) {
				v->id[0] = ids[0];
				v->id[1] = ids[1];
				ids += 2;
			}
			v++;
			for (k = 1; k < c; k++) {
				v->f[0] = *p0;
				v->f[1] = *p1;
				v->f[2] = *p2;
				v->f[3] = *p3;
				v->f[4] = *p4;
				v->f[5] = *p5;
				v->id[0] = ids[0];
				v->id[1] = ids[1];
				ids += 2;
				v++;
			}
			vertexCounts++;
		}
		return;

	case 1:
		n = *(int*) ((unsigned char*) entity + 0x310);
		if (n <= 0) {
			return;
		}
		v = vertices;
		for (item = 0; item < n; item++) {
			o = item * CELL_STRIDE;
			p0 = &v->f[0];
			*p0 = (float) tapA[0][1][o] * wA[0][1][0] +
				(float) tapA[0][0][o] * wA[0][0][0] +
				((float*) *(int*) (layout + 0x27c))[o] + wC[0][1][0] + wC[0][0][0];
			p1 = &v->f[1];
			*p1 = (float) tapA[0][1][o + 1] * wA[0][1][1] +
				(float) tapA[0][0][o + 1] * wA[0][0][1] +
				((float*) *(int*) (layout + 0x27c))[o + 1] + wC[0][1][1] + wC[0][0][1];
			p2 = &v->f[2];
			*p2 = (float) tapA[0][1][o + 2] * wA[0][1][2] +
				(float) tapA[0][0][o + 2] * wA[0][0][2] +
				((float*) *(int*) (layout + 0x27c))[o + 2] + wC[0][1][2] + wC[0][0][2];
			p3 = &v->f[3];
			*p3 = (((float) tapB[0][0][o] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			p4 = &v->f[4];
			*p4 = (((float) tapB[0][0][o + 1] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o + 1] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			p5 = &v->f[5];
			*p5 = (((float) tapB[0][0][o + 2] - F_STEP_BIAS) * m[0][0] +
				((float) tapB[0][1][o + 2] - F_STEP_BIAS) * m[0][1]) * F_STEP_K;
			c = *vertexCounts;
			if (c > 0) {
				v->id[0] = ids[0];
				v->id[1] = ids[1];
				ids += 2;
			}
			v++;
			for (k = 1; k < c; k++) {
				v->f[0] = *p0;
				v->f[1] = *p1;
				v->f[2] = *p2;
				v->f[3] = *p3;
				v->f[4] = *p4;
				v->f[5] = *p5;
				v->id[0] = ids[0];
				v->id[1] = ids[1];
				ids += 2;
				v++;
			}
			vertexCounts++;
		}
		return;
	}
}
