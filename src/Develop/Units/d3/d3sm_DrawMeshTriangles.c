/*
 * D3SM point/triangle draw preparation for one mesh instance.
 *
 * Transforms the instance vertices by the active 4x4 matrix into a local point
 * buffer (stride 0x50: transformed xyz at +0x00, projected u/v at
 * +0x10/+0x14, depth byte at +0x42), then walks the triangle index list:
 * rejects triangles that fail the near-plane and viewport tests, clamps the
 * interpolated u/v against the viewport and emits the triangle through
 * d3_RasterizeHeightTriangle. The point buffer is released on exit.
 *
 * Native body: 0x0045a9d0, 2040 bytes, 624 instructions, no frame pointer,
 * frame sub esp,0x58, cdecl, two pointer arguments, char result.
 */

/* clang-format off */
#include <math.h>
/* clang-format on */

#define D3_MIN(a, b) ((b) < (a) ? (b) : (a))
#define D3_MAX(a, b) ((b) > (a) ? (b) : (a))

typedef struct {
	char pad0[0x1cc];
	void* mesh; /* +0x1cc */
	char pad1d0[0x1ec - 0x1d0];
	float* matrix; /* +0x1ec: 4x4 transform */
	char pad1f0[0x216 - 0x1f0];
	unsigned char flags; /* +0x216 */
} D3SM_MESH_OBJ;

typedef struct {
	char prefix[0x310];
	int count;    /* +0x310: point count */
	int ntris;    /* +0x314: triangle count */
	void* arrays; /* +0x318 */
} D3SM_MESH_DESC;

typedef struct {
	char pad0[0x27c];
	float* verts;          /* +0x27c: 3 floats per vertex */
	unsigned short* index; /* +0x280: 3 indices per triangle */
} D3SM_MESH_ARRAYS;

typedef struct {
	float x; /* +0x00 */
	float y; /* +0x04 */
	float z; /* +0x08 */
	char pad0c[4];
	float u; /* +0x10 */
	float v; /* +0x14 */
	char pad18[0x42 - 0x18];
	unsigned char depth; /* +0x42 */
	char pad43[0x50 - 0x43];
} D3SM_XFORM_POINT;

typedef struct {
	float x0; /* +0x00 */
	float y0; /* +0x04 */
	float z0; /* +0x08 */
	char pad0c[4];
	float ext[3]; /* +0x10: viewport extents */
	char pad1c[0x20 - 0x1c];
	int width; /* +0x20 */
	int f24;   /* +0x24 */
	int f28;   /* +0x28 */
	char pad2c[0x30 - 0x2c];
	char flags; /* +0x30 */
} D3SM_VIEWPORT_CTX;

/* clang-format off */
#include "Develop/Units/d3/d3_triangle_neighbors.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

int d3_CalculateTriangleNormal(D3SM_XFORM_POINT* a, D3SM_XFORM_POINT* b, D3SM_XFORM_POINT* c, float* plane);
int d3_RasterizeHeightTriangle(
	float* uvs,
	unsigned char* depths,
	int arg2,
	int width,
	unsigned char flags,
	int arg5,
	int steps
);

/* ADDRESS: GOLDTL 0x0045a9d0 */
/* ADDRESS: GOLDDETL 0x0044fa90 */
char d3sm_DrawMeshTriangles(D3SM_MESH_OBJ* o, D3SM_VIEWPORT_CTX* c)
{
	D3SM_VIEWPORT_CTX* c_local = c;
	D3SM_MESH_DESC* mesh;
	D3SM_MESH_ARRAYS* arrays;
	D3SM_XFORM_POINT* pts;
	D3SM_XFORM_POINT* p;
	D3SM_XFORM_POINT* p0;
	D3SM_XFORM_POINT* p1;
	D3SM_XFORM_POINT* p2;
	float* fp;
	float uvs[6];
	unsigned char depths[3];
	float scale[3];
	float depth;
	float area;
	float dmax;
	float dmin;

	unsigned char flagbyte;
	unsigned char ext;
	unsigned char visible;
	int steps;
	int k;

	int i;
	int maxi;
	int mini;

	mesh = o->mesh;
	if (mesh == 0) {
		return 1;
	}
	if (o->matrix == 0) {
		return 1;
	}
	if (c_local->flags & (o->flags & 3)) {
		if ((o->flags & 4) == 0) {
			return 1;
		}
	}

	pts = m_alloc(mesh->count * 0x50, "d3sm:Points");
	/* pack the draw flags for the renderer */
	visible = (c_local->flags & (o->flags & 3)) == 0;
	ext = (o->flags & 8) == 8;
	flagbyte = visible;
	flagbyte = flagbyte | (ext * 2);
	flagbyte = flagbyte * 2;
	flagbyte = flagbyte | ((o->flags & 4) == 4);
	steps = (int) (50.0f / c_local->ext[0] + 0.5f) / 4;
	steps = D3_MAX(D3_MIN(steps, 4), 1);
	for (k = 1; k <= 3; k++) {
		scale[k - 1] = 1.0f / c_local->ext[k - 1];
	}

	/* transform each instance vertex and project it into the viewport */
	i = 0;
	for (fp = &pts->y; i < mesh->count; i++, fp += 20) {
		fp[-1] = o->matrix[10] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3 + 2] +
				 o->matrix[6] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3 + 1] +
				 o->matrix[2] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3] + o->matrix[14];
		*fp = o->matrix[11] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3 + 2] +
			  o->matrix[7] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3 + 1] +
			  o->matrix[3] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3] + o->matrix[15];
		fp[1] = o->matrix[12] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3 + 2] +
				o->matrix[8] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3 + 1] +
				o->matrix[4] * ((D3SM_MESH_ARRAYS*) mesh->arrays)->verts[i * 3] + o->matrix[16];
		fp[3] = (fp[-1] - c_local->x0) * scale[0] + 0.875f;
		fp[4] = (fp[1] - c_local->z0) * scale[2] + 0.875f;
		depth = D3_MIN(D3_MAX((*fp - c_local->y0) * scale[1], 1.0f), 254.0f);
		((D3SM_XFORM_POINT*) ((char*) fp - 4))->depth = (int) depth;
	}

	/* walk the triangles; reject and clip against near plane and viewport */
	for (i = 0; i < mesh->ntris; i++) {
		float plane[4];
		p0 = &pts[((D3SM_MESH_ARRAYS*) mesh->arrays)->index[i * 3]];
		p1 = &pts[((D3SM_MESH_ARRAYS*) mesh->arrays)->index[i * 3 + 1]];
		p2 = &pts[((D3SM_MESH_ARRAYS*) mesh->arrays)->index[i * 3 + 2]];

		d3_CalculateTriangleNormal(p0, p1, p2, plane);

		if (fabs(plane[1]) < 0.05 && (o->flags & 0x10) == 0) {
			ext = 1;
		}
		else {
			area = p1->v * p2->u - p2->v * p1->u + p0->v * p1->u - p1->v * p0->u + p2->v * p0->u - p0->v * p2->u;
			visible = (area < 0.0f);
			ext = 0;
			if (!visible) {
				continue;
			}
		}
		if (!(p0->u >= 0.0f)) {
			continue;
		}
		if (!(p0->u < (float) c_local->width)) {
			continue;
		}
		if (!(p0->v >= 0.0f)) {
			continue;
		}
		if (!(p0->v < (float) c_local->width)) {
			continue;
		}
		if (!(p1->u >= 0.0f)) {
			continue;
		}
		if (!(p1->u < (float) c_local->width)) {
			continue;
		}
		if (!(p1->v >= 0.0f)) {
			continue;
		}
		if (!(p1->v < (float) c_local->width)) {
			continue;
		}
		if (!(p2->u >= 0.0f)) {
			continue;
		}
		if (!(p2->u < (float) c_local->width)) {
			continue;
		}
		if (!(p2->v >= 0.0f)) {
			continue;
		}
		if (!(p2->v < (float) c_local->width)) {
			continue;
		}

		if (ext != 0) {
			arrays = mesh->arrays;
			/* degenerate triangle: shift the extreme vertex and spread
			 * the plane offset over the two remaining vertices */
			dmax = -1.0e10f;
			dmin = 1.0e10f;
			for (k = 0; 3 > k; k++) {
				p = &pts[arrays->index[i * 3 + k]];
				depth = p->y;
				uvs[k * 2] = p->u;
				uvs[k * 2 + 1] = p->v;
				depths[k] = p->depth;
				if (depth > dmax) {
					dmax = depth;
					maxi = k;
				}
				if (depth < dmin) {
					dmin = depth;
					mini = k;
				}
			}
			if (fabs(
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[mini].next]].y +
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[mini].previous]].y - dmin * 2.0f
				) <
				fabs(
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[maxi].next]].y +
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[maxi].previous]].y - dmax * 2.0f
				)) {
				mini = maxi;
			}
			uvs[mini * 2] -= plane[0] * 0.875f;
			uvs[mini * 2 + 1] -= plane[2] * 0.875f;
			uvs[((mini + 1) % 3) * 2] += plane[0] * 0.875f;
			uvs[((mini + 1) % 3) * 2 + 1] += plane[2] * 0.875f;
			uvs[((mini + 2) % 3) * 2] += plane[0] * 0.875f;
			uvs[((mini + 2) % 3) * 2 + 1] += plane[2] * 0.875f;
			for (k = 0; k < 3; k++) {
				uvs[k * 2] = D3_MAX(D3_MIN(uvs[k * 2], (float) (c_local->width - 1)), 0.0f);
				uvs[k * 2 + 1] = D3_MAX(D3_MIN(uvs[k * 2 + 1], (float) (c_local->width - 1)), 0.0f);
				depths[k] = pts[arrays->index[i * 3 + k]].depth;
			}
		}
		else {
			arrays = mesh->arrays;
			for (k = 0; k < 3; k++) {
				uvs[k * 2] = D3_MAX(D3_MIN(pts[arrays->index[i * 3 + k]].u, (float) (c_local->width - 1)), 0.0f);
				uvs[k * 2 + 1] = D3_MAX(D3_MIN(pts[arrays->index[i * 3 + k]].v, (float) (c_local->width - 1)), 0.0f);
				depths[k] = pts[arrays->index[i * 3 + k]].depth;
			}
		}
		d3_RasterizeHeightTriangle(uvs, depths, c_local->f28, c_local->width, flagbyte, c_local->f24, steps);
	}

	m_FreeTracked(pts);
	return 1;
}
