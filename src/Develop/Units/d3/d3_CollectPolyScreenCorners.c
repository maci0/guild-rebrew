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
	signed char flags24;
	char pad25;
	unsigned char flags26;
	char pad27;
} CornerPoly;

typedef struct {
	int target_tex;
	int v04[3];
	int p10;
	int v14[3];
	int p20;
	int v24[3];
	int p30;
	int v34[3];
	int p40;
	int uv44[2];
	int uv4c[2];
	int uv54[2];
	int uv5c[2];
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
} CornerBoundsOut;

char __cdecl d3_CollectPolyScreenCorners(char* node, CornerBoundsOut* out)
{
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

	obj = *(char**) (node + 0x1cc);
	if (obj == 0) {
		return 1;
	}
	mesh = *(char**) (obj + 0x10);
	texs = *(int**) (obj + 0x14);
	count = *(int*) (mesh + 0x1e0);
	target = out->target_tex;
	if (count <= 0) {
		return 1;
	}
	for (i = 0; i < count; i++) {
		if (texs[i] == target) {
			break;
		}
	}
	if (i >= count) {
		return 1;
	}
	n = *(int*) (obj + 0x0c);
	poly = *(CornerPoly**) (obj + 0x04);
	if (n <= 0) {
		return 1;
	}
	for (; n != 0; n--, poly++) {
		if (poly->flags24 < 0 && (poly->flags26 & 2) == 0 && poly->tex == target) {
			out->found = 1;
			for (k = 0; k < 3; k++) {
				CornerVert* v = poly->verts[k];
				x = (int) v->sx;
				y = (int) v->sy;
				if (x + y < out->tl_x + out->tl_y) {
					out->tl_x = x;
					out->tl_y = y;
					out->uv44[0] = poly->uv[k].u;
					out->uv44[1] = poly->uv[k].v;
					out->v04[0] = v->p0;
					out->v04[1] = v->p1;
					out->v04[2] = v->p2;
				}
				if (*(int*) 0x1463598 - x + y - 1 < (out->tr_y - out->tr_x) + *(int*) 0x1463598 - 1) {
					out->tr_x = x;
					out->tr_y = y;
					out->uv4c[0] = poly->uv[k].u;
					out->uv4c[1] = poly->uv[k].v;
					out->v14[0] = v->p0;
					out->v14[1] = v->p1;
					out->v14[2] = v->p2;
				}
				if (*(int*) 0x1463594 - y + x - 1 < (out->bl_x - out->bl_y) + *(int*) 0x1463594 - 1) {
					out->bl_x = x;
					out->bl_y = y;
					out->uv54[0] = poly->uv[k].u;
					out->uv54[1] = poly->uv[k].v;
					out->v24[0] = v->p0;
					out->v24[1] = v->p1;
					out->v24[2] = v->p2;
				}
				if (*(int*) 0x1463594 - y - x + *(int*) 0x1463598 - 2
				    < *(int*) 0x1463594 - out->br_y - out->br_x + *(int*) 0x1463598 - 2) {
					out->br_x = x;
					out->br_y = y;
					out->uv5c[0] = poly->uv[k].u;
					out->uv5c[1] = poly->uv[k].v;
					out->v34[0] = v->p0;
					out->v34[1] = v->p1;
					out->v34[2] = v->p2;
				}
			}
		}
	}
	return 1;
}
