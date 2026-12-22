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
char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
);

extern char* d3_ActiveScene;
/* Inferred: recover a texture's coordinates at a screen point from its four corners. */
/* ADDRESS: GOLD 0x00448e60 */
/* ADDRESS: GOLDDE 0x00448e60 */
char d3_PickTextureCoordinates(float screenX, float screenY, char* node, int texture, float* outU, float* outV)
{
	D3_TEXTURE_CORNER_BOUNDS corners;
	float minimum[2];
	float minSum;
	float maxSum;
	float maxDifference;
	float x;
	float y;
	float sum;
	float difference;
	float ax;
	float ay;
	float az;
	float bx;
	float by;
	float bz;
	float nx;
	float ny;
	float nz;
	float crossXY1;
	float crossXY2;
	float ex;
	float crossXY3;
	float crossXY4;
	volatile float distance2;
	volatile float distance;
	float p[3];
	float a[3];
	float b[3];
	float n[3];
	float d[3];
	float inter[3];
	float c[3];
	volatile float coefficientA;
	volatile float coefficientB;
	int i;
	int j;
	int low;
	int high;
	int side;
	int remaining;

	if (!texture) {
		return 0;
	}

	corners.target_tex = texture;
	corners.tl_x = d3_ScreenWidth - 1;
	corners.bl_x = corners.tl_x;
	corners.tl_y = d3_ScreenHeight - 1;
	corners.tr_y = corners.tl_y;
	corners.tr_x = 0;
	corners.bl_y = 0;
	corners.br_x = 0;
	corners.br_y = 0;
	corners.found = 0;

	d3_VisitSceneObjectsUntilStopped(
		d3_ActiveScene,
		node,
		0x40,
		(char (*)(char*, void*)) d3_CollectPolyScreenCorners,
		&corners
	);

	if (!corners.found) {
		return 0;
	}

	minimum[0] = 1.0e10f;
	minimum[1] = minimum[0];

	for (i = 0; i < 4; ++i) {
		if (!(((float*) corners.topLeftUv)[i * 2] >= minimum[0])) {
			minimum[0] = ((float*) corners.topLeftUv)[i * 2];
		}
		if (!(((float*) corners.topLeftUv)[i * 2 + 1] >= minimum[1])) {
			minimum[1] = ((float*) corners.topLeftUv)[i * 2 + 1];
		}
	}

	for (i = 0; i < 4; ++i) {
		for (j = 0; j < 2; ++j) {
			((float*) corners.topLeftUv)[i * 2 + j] -= minimum[j];
		}
		((float*) corners.topLeftUv)[i * 2 + 1] = 1.0f - ((float*) corners.topLeftUv)[i * 2 + 1];
	}

	minSum = 1.0e10f;
	maxSum = -1.0e10f;
	maxDifference = -1.0e10f;
	low = -1;
	high = -1;
	side = -1;

	for (i = 0; i < 4; ++i) {
		y = fabs(((float*) corners.topLeftUv)[i * 2 + 1]);
		x = fabs(((float*) corners.topLeftUv)[i * 2]);
		difference = y - x;
		if (difference > maxDifference) {
			maxDifference = difference;
			side = i;
		}
		sum = x + y;
		if (sum > maxSum) {
			maxSum = sum;
			high = i;
		}
		if (!(sum >= minSum)) {
			minSum = sum;
			low = i;
		}
	}

	if (side == -1 || high == -1 || low == -1 || side == high || side == low || high == low) {
		return 0;
	}

	remaining = 0;
	while (remaining == high || remaining == side || remaining == low) {
		++remaining;
	}

	p[0] = ((float*) corners.topLeftVertex)[side * 4];
	p[1] = ((float*) corners.topLeftVertex)[side * 4 + 1];
	p[2] = ((float*) corners.topLeftVertex)[side * 4 + 2];
	ax = p[0] - ((float*) corners.topLeftVertex)[high * 4];
	ay = p[1] - ((float*) corners.topLeftVertex)[high * 4 + 1];
	az = p[2] - ((float*) corners.topLeftVertex)[high * 4 + 2];
	bx = p[0] - ((float*) corners.topLeftVertex)[low * 4];
	by = p[1] - ((float*) corners.topLeftVertex)[low * 4 + 1];
	bz = p[2] - ((float*) corners.topLeftVertex)[low * 4 + 2];
	a[0] = ax;
	a[1] = ay;
	a[2] = az;
	b[0] = bx;
	b[1] = by;
	b[2] = bz;

	nx = ay * bz - by * az;
	ny = bx * az - bz * ax;
	crossXY1 = ax * by;
	crossXY2 = bx * ay;
	nz = crossXY1 - crossXY2;
	n[0] = nx;
	n[1] = ny;
	n[2] = nz;

	d[0] = screenX - d3_ViewportCenterX;
	d[1] = -(screenY - d3_ViewportCenterY);
	d[2] = d3_ProjectionDist;

	if (!(1.0000000116860974e-07 < fabs((nz * d[2] + ny * d[1]) + nx * d[0]))) {
		return 0;
	}

	distance =
		(((nz * p[2] + ny * p[1]) + nx * p[0]) + ((nz + ny) + nx) * 0.0f) / ((nz * d[2] + ny * d[1]) + nx * d[0]);

	inter[0] = distance * d[0];
	inter[1] = distance * d[1];
	inter[2] = distance * d[2];
	c[0] = p[0] - inter[0];
	c[1] = p[1] - inter[1];
	c[2] = p[2] - inter[2];

	coefficientB = (c[0] * ay - c[1] * ax) / (crossXY2 - crossXY1);
	ex = -coefficientB;
	c[0] = c[0] + bx * ex;
	c[1] = c[1] + by * ex;
	c[2] = c[2] + bz * ex;

	coefficientA = ((c[2] / az + c[1] / ay) + c[0] / ax) * 0.33333334f;

	if (coefficientA + coefficientB > 1.0) {
		p[0] = ((float*) corners.topLeftVertex)[remaining * 4];
		p[1] = ((float*) corners.topLeftVertex)[remaining * 4 + 1];
		p[2] = ((float*) corners.topLeftVertex)[remaining * 4 + 2];
		a[0] = p[0] - ((float*) corners.topLeftVertex)[high * 4];
		a[1] = p[1] - ((float*) corners.topLeftVertex)[high * 4 + 1];
		a[2] = p[2] - ((float*) corners.topLeftVertex)[high * 4 + 2];
		b[0] = p[0] - ((float*) corners.topLeftVertex)[low * 4];
		b[1] = p[1] - ((float*) corners.topLeftVertex)[low * 4 + 1];
		b[2] = p[2] - ((float*) corners.topLeftVertex)[low * 4 + 2];

		n[0] = a[1] * b[2] - b[1] * a[2];
		n[1] = b[0] * a[2] - b[2] * a[0];
		crossXY3 = a[0] * b[1];
		crossXY4 = b[0] * a[1];
		n[2] = crossXY3 - crossXY4;

		if (!(fabs((n[2] * d[2] + n[1] * d[1]) + n[0] * d[0]) > 1.0000000116860974e-07)) {
			return 0;
		}

		distance2 = (((n[2] * p[2] + n[1] * p[1]) + n[0] * p[0]) + ((n[2] + n[1]) + n[0]) * 0.0f) /
					((n[2] * d[2] + n[1] * d[1]) + n[0] * d[0]);

		inter[0] = distance2 * d[0];
		inter[1] = distance2 * d[1];
		inter[2] = distance2 * d[2];
		c[0] = p[0] - inter[0];
		c[1] = p[1] - inter[1];
		c[2] = p[2] - inter[2];

		coefficientB = (c[0] * a[1] - c[1] * a[0]) / (crossXY4 - crossXY3);
		ex = -coefficientB;
		c[0] = c[0] + b[0] * ex;
		c[1] = c[1] + b[1] * ex;
		c[2] = c[2] + b[2] * ex;

		coefficientA = ((c[2] / a[2] + c[1] / a[1]) + c[0] / a[0]) * 0.33333334f;

		if (!(coefficientA >= 0.0f && coefficientA <= 1.0f && coefficientB >= 0.0f && coefficientB <= 1.0f)) {
			return 0;
		}

		*outU =
			((fabs(((float*) corners.topLeftUv)[high * 2]) - fabs(((float*) corners.topLeftUv)[side * 2])) *
				 (1.0f - coefficientA) +
			 fabs(((float*) corners.topLeftUv)[side * 2]));
		*outV =
			(1.0 -
			 ((fabs(((float*) corners.topLeftUv)[low * 2 + 1]) - fabs(((float*) corners.topLeftUv)[side * 2 + 1])) *
				  (1.0f - coefficientB) +
			  fabs(((float*) corners.topLeftUv)[side * 2 + 1])));
		return 1;
	}

	if (!(coefficientA >= 0.0f && coefficientA <= 1.0f && coefficientB >= 0.0f && coefficientB <= 1.0f)) {
		return 0;
	}

	*outU =
		((fabs(((float*) corners.topLeftUv)[high * 2]) - fabs(((float*) corners.topLeftUv)[side * 2])) * coefficientA +
		 fabs(((float*) corners.topLeftUv)[side * 2]));
	*outV =
		(1.0 - ((fabs(((float*) corners.topLeftUv)[low * 2 + 1]) - fabs(((float*) corners.topLeftUv)[side * 2 + 1])) *
					coefficientB +
				fabs(((float*) corners.topLeftUv)[side * 2 + 1])));

	return 1;
}
