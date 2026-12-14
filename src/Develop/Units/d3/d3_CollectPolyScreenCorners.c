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

char d3_CollectPolyScreenCorners(char* node, CornerBoundsOut* out)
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
	int t;
	volatile int saved;

	obj = *(char**) (node + 0x1cc);
	if (obj == 0) {
		return 1;
	}
	mesh = *(char**) (obj + 0x10);
	texs = *(int**) (obj + 0x14);
	count = *(int*) (mesh + 0x1e0);
	target = out->target_tex;
	saved = target;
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
		if ((poly->flags24 & 0x80) != 0 && (poly->flags26 & 2) == 0 && poly->tex == target) {
			out->found = 1;
			for (k = 0; k < 3; k++) {
				x = poly->verts[k]->sx;
				y = poly->verts[k]->sy;
				if (x + y < out->tl_y + out->tl_x) {
					out->tl_x = x;
					out->tl_y = y;
					out->uv44[0] = poly->uv[k].u;
					out->uv44[1] = poly->uv[k].v;
					out->v04[0] = poly->verts[k]->p0;
					out->v04[1] = poly->verts[k]->p1;
					out->v04[2] = poly->verts[k]->p2;
				}
				if ((*(int*) 0x1463598 - 1 - x) + y < (*(int*) 0x1463598 - 1 - out->tr_x) + out->tr_y) {
					out->tr_x = x;
					out->tr_y = y;
					out->uv4c[0] = poly->uv[k].u;
					out->uv4c[1] = poly->uv[k].v;
					out->v14[0] = poly->verts[k]->p0;
					out->v14[1] = poly->verts[k]->p1;
					out->v14[2] = poly->verts[k]->p2;
				}
				if (*(int*) 0x1463594 - y + x - 1 < out->bl_x - out->bl_y + *(int*) 0x1463594 - 1) {
					out->bl_x = x;
					out->uv54[1] = poly->uv[k].v;
					out->uv54[0] = poly->uv[k].u;
					out->bl_y = y;
					out->v24[0] = poly->verts[k]->p0;
					out->v24[1] = poly->verts[k]->p1;
					out->v24[2] = poly->verts[k]->p2;
				}
				if (*(int*) 0x1463594 - y - x + *(int*) 0x1463598 - 2 <
					*(int*) 0x1463594 - y - x + *(int*) 0x1463598 - 2) {
					out->br_x = x;
					out->br_y = y;
					out->uv5c[0] = poly->uv[k].u;
					out->uv5c[1] = poly->uv[k].v;
					out->v34[0] = poly->verts[k]->p0;
					out->v34[1] = poly->verts[k]->p1;
					out->v34[2] = poly->verts[k]->p2;
				}
			}
			target = saved;
		}
	}
	return 1;
}

#include <math.h>
char d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (*)(char*, void*), void*);

/* Inferred: recover a texture's coordinates at a screen point from its four corners. */
/* ADDRESS: GOLD 0x00448e60 */
char d3_PickTextureCoordinates(float screenX, float screenY, char* node, int texture, float* outU, float* outV)
{
	CornerBoundsOut corners;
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
	float ey;
	float ez;
	float fx;
	float fy;
	float fz;
	float mx;
	float my;
	float mz;
	float crossXY3;
	float crossXY4;
	volatile float distance2;
	float ix2;
	float iy2;
	float iz2;
	float dx;
	float dy;
	float dz;
	float denominator;
	volatile float distance;
	float ix;
	float iy;
	float iz;
	float cx;
	float cy;
	float cz;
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
	int alternate;

	if (!texture) {
		return 0;
	}

	corners.target_tex = texture;
	corners.tl_x = *(int*) 0x1463598 - 1;
	corners.bl_x = corners.tl_x;
	corners.tl_y = *(int*) 0x1463594 - 1;
	corners.tr_y = corners.tl_y;
	corners.tr_x = 0;
	corners.bl_y = 0;
	corners.br_x = 0;
	corners.br_y = 0;
	corners.found = 0;

	d3_VisitSceneObjectsUntilStopped(
		*(char**) 0x5fb5b0,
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
		if (minimum[0] > ((float*) corners.uv44)[i * 2]) {
			minimum[0] = ((float*) corners.uv44)[i * 2];
		}
		if (((float*) corners.uv44)[i * 2 + 1] < minimum[1]) {
			minimum[1] = ((float*) corners.uv44)[i * 2 + 1];
		}
	}

	for (i = 0; i < 4; ++i) {
		for (j = 0; j < 2; ++j) {
			((float*) corners.uv44)[i * 2 + j] -= minimum[j];
		}
		((float*) corners.uv44)[i * 2 + 1] = 1.0f - ((float*) corners.uv44)[i * 2 + 1];
	}

	minSum = 1.0e10f;
	maxSum = -1.0e10f;
	maxDifference = -1.0e10f;
	low = -1;
	high = -1;
	side = -1;

	for (i = 0; i < 4; ++i) {
		y = fabs(((float*) corners.uv44)[i * 2 + 1]);
		x = fabs(((float*) corners.uv44)[i * 2]);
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
		if (sum < minSum) {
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

	p[0] = ((float*) corners.v04)[side * 4];
	p[1] = ((float*) corners.v04)[side * 4 + 1];
	p[2] = ((float*) corners.v04)[side * 4 + 2];
	ax = p[0] - ((float*) corners.v04)[high * 4];
	ay = p[1] - ((float*) corners.v04)[high * 4 + 1];
	az = p[2] - ((float*) corners.v04)[high * 4 + 2];
	bx = p[0] - ((float*) corners.v04)[low * 4];
	by = p[1] - ((float*) corners.v04)[low * 4 + 1];
	bz = p[2] - ((float*) corners.v04)[low * 4 + 2];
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

	d[0] = screenX - *(float*) 0xfe75fc;
	d[1] = -(screenY - *(float*) 0xfe7604);
	d[2] = *(float*) 0xfc5348;

	if (!(*(double*) 0x5ebb38 < fabs((nz * d[2] + ny * d[1]) + nx * d[0]))) {
		return 0;
	}

	distance = (((nz * p[2] + ny * p[1]) + nx * p[0]) + ((nz + ny) + nx) * *(float*) 0x5eb788) /
			   ((nz * d[2] + ny * d[1]) + nx * d[0]);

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

	coefficientA = ((c[2] / az + c[1] / ay) + c[0] / ax) * *(float*) 0x5eb948;

	if (coefficientA + coefficientB > 1.0) {
		p[0] = ((float*) corners.v04)[remaining * 4];
		p[1] = ((float*) corners.v04)[remaining * 4 + 1];
		p[2] = ((float*) corners.v04)[remaining * 4 + 2];
		a[0] = p[0] - ((float*) corners.v04)[high * 4];
		a[1] = p[1] - ((float*) corners.v04)[high * 4 + 1];
		a[2] = p[2] - ((float*) corners.v04)[high * 4 + 2];
		b[0] = p[0] - ((float*) corners.v04)[low * 4];
		b[1] = p[1] - ((float*) corners.v04)[low * 4 + 1];
		b[2] = p[2] - ((float*) corners.v04)[low * 4 + 2];

		n[0] = a[1] * b[2] - b[1] * a[2];
		n[1] = b[0] * a[2] - b[2] * a[0];
		crossXY3 = a[0] * b[1];
		crossXY4 = b[0] * a[1];
		n[2] = crossXY3 - crossXY4;

		if (!(fabs((n[2] * d[2] + n[1] * d[1]) + n[0] * d[0]) > *(double*) 0x5ebb38)) {
			return 0;
		}

		distance2 = (((n[2] * p[2] + n[1] * p[1]) + n[0] * p[0]) + ((n[2] + n[1]) + n[0]) * *(float*) 0x5eb788) /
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

		coefficientA = ((c[2] / a[2] + c[1] / a[1]) + c[0] / a[0]) * *(float*) 0x5eb948;

		if (!(coefficientA >= 0.0f && coefficientA <= 1.0f && coefficientB >= 0.0f && coefficientB <= 1.0f)) {
			return 0;
		}

		*outU =
			((fabs(((float*) corners.uv44)[high * 2]) - fabs(((float*) corners.uv44)[side * 2])) *
				 (1.0f - coefficientA) +
			 fabs(((float*) corners.uv44)[side * 2]));
		*outV =
			(1.0 - ((fabs(((float*) corners.uv44)[low * 2 + 1]) - fabs(((float*) corners.uv44)[side * 2 + 1])) *
						(1.0f - coefficientB) +
					fabs(((float*) corners.uv44)[side * 2 + 1])));
		return 1;
	}

	if (!(coefficientA >= 0.0f && coefficientA <= 1.0f && coefficientB >= 0.0f && coefficientB <= 1.0f)) {
		return 0;
	}

	*outU =
		((fabs(((float*) corners.uv44)[high * 2]) - fabs(((float*) corners.uv44)[side * 2])) * coefficientA +
		 fabs(((float*) corners.uv44)[side * 2]));
	*outV =
		(1.0 -
		 ((fabs(((float*) corners.uv44)[low * 2 + 1]) - fabs(((float*) corners.uv44)[side * 2 + 1])) * coefficientB +
		  fabs(((float*) corners.uv44)[side * 2 + 1])));

	return 1;
}
