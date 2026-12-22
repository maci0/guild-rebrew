extern int d3_ScreenHeight;
extern int d3_ScreenWidth;
extern float d3_ProjectionDist;
extern float d3_ViewportCenterX;
extern float d3_ViewportCenterY;

typedef struct {
	int p0;
	int p1;
	int p2;
	int p3;
	float sx;
	float sy;
} CornerVert;

typedef struct {
	int u;
	int v;
} CornerUv;

typedef struct {
	CornerVert* verts[3];
	int p0c;
	CornerUv* uv;
	int tex;
	char pad18[0x0c];
	unsigned char flags24;
	char pad25;
	unsigned char flags26;
	char pad27;
} CornerPoly;

typedef struct {
	int target_tex;
	int topLeftVertex[3];
	int p10;
	int topRightVertex[3];
	int p20;
	int bottomLeftVertex[3];
	int p30;
	int bottomRightVertex[3];
	int p40;
	int topLeftUv[2];
	int topRightUv[2];
	int bottomLeftUv[2];
	int bottomRightUv[2];
	int tl_x;
	int tl_y;
	int tr_x;
	int tr_y;
	int bl_x;
	int bl_y;
	int br_x;
	int br_y;
	char found;
	char pad85[3];
} D3_TEXTURE_CORNER_BOUNDS;

/* ADDRESS: GOLDDE 0x00448c20 */
char d3_CollectPolyScreenCorners(char* node, D3_TEXTURE_CORNER_BOUNDS* out)
{
	int result;
	D3_TEXTURE_CORNER_BOUNDS* out_local = out;
	char* obj;
	char* mesh;
	int* texs;
	int count;
	int target;
	int i;
	int n;
	CornerPoly* poly;
	int k;
	int x;
	int y;
	volatile int saved;

	obj = *(char**) (node + 0x1cc);
	if (obj == 0) {
		result = 1;
		goto done;
	}
	mesh = *(char**) (obj + 0x10);
	texs = *(int**) (obj + 0x14);
	count = *(int*) (mesh + 0x1e0);
	target = out_local->target_tex;
	saved = target;
	for (i = 0; i < count; i++) {
		if (texs[i] == target) {
			break;
		}
	}
	if (i >= count) {
		result = 1;
		goto done;
	}
	n = *(int*) (obj + 0x0c);
	poly = *(CornerPoly**) (obj + 0x04);
	if (n <= 0) {
		result = 1;
		goto done;
	}
	for (; n != 0; n--, poly++) {
		if ((poly->flags24 & 0x80) != 0 && (poly->flags26 & 2) == 0 && poly->tex == target) {
			out_local->found = 1;
			for (k = 0; k < 3; k++) {
				x = poly->verts[k]->sx;
				y = poly->verts[k]->sy;
				if (x + y < out_local->tl_y + out_local->tl_x) {
					out_local->tl_x = x;
					out_local->tl_y = y;
					out_local->topLeftUv[0] = poly->uv[k].u;
					out_local->topLeftUv[1] = poly->uv[k].v;
					out_local->topLeftVertex[0] = poly->verts[k]->p0;
					out_local->topLeftVertex[1] = poly->verts[k]->p1;
					out_local->topLeftVertex[2] = poly->verts[k]->p2;
				}
				if ((d3_ScreenWidth - 1 - x) + y < (d3_ScreenWidth - 1 - out_local->tr_x) + out_local->tr_y) {
					out_local->tr_x = x;
					out_local->tr_y = y;
					out_local->topRightUv[0] = poly->uv[k].u;
					out_local->topRightUv[1] = poly->uv[k].v;
					out_local->topRightVertex[0] = poly->verts[k]->p0;
					out_local->topRightVertex[1] = poly->verts[k]->p1;
					out_local->topRightVertex[2] = poly->verts[k]->p2;
				}
				if (d3_ScreenHeight - y + x - 1 < out_local->bl_x - out_local->bl_y + d3_ScreenHeight - 1) {
					out_local->bl_x = x;
					out_local->bl_y = y;
					out_local->bottomLeftUv[0] = poly->uv[k].u;
					out_local->bottomLeftUv[1] = poly->uv[k].v;
					out_local->bottomLeftVertex[0] = poly->verts[k]->p0;
					out_local->bottomLeftVertex[1] = poly->verts[k]->p1;
					out_local->bottomLeftVertex[2] = poly->verts[k]->p2;
				}
				/* NOLINTNEXTLINE(misc-redundant-expression) */
				if (d3_ScreenHeight - y - x + d3_ScreenWidth - 2 < d3_ScreenHeight - y - x + d3_ScreenWidth - 2) {
					out_local->br_x = x;
					out_local->br_y = y;
					out_local->bottomRightUv[0] = poly->uv[k].u;
					out_local->bottomRightUv[1] = poly->uv[k].v;
					out_local->bottomRightVertex[0] = poly->verts[k]->p0;
					out_local->bottomRightVertex[1] = poly->verts[k]->p1;
					out_local->bottomRightVertex[2] = poly->verts[k]->p2;
				}
			}
			target = saved;
		}
	}
	result = 1;
done:
	return result;
}

#include <math.h>
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);

extern char* d3_ActiveScene;
