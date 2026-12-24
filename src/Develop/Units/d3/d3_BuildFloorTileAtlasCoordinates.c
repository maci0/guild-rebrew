/* clang-format off */
#include "Develop/Units/d3/d3_floor_chunk.h"
#include "Develop/Units/d3/d3_object.h"
#include <stdlib.h>
/* clang-format on */
extern float d3_TwoPi;

/* A fourth element pads each point to 16 bytes. */
typedef struct D3_ATLAS_POINT {
	float x;
	float y;
	float z;
	float w;
} D3_ATLAS_POINT;

/* Rotate a point of the tile plane; its height stays. */
__inline static D3_ATLAS_POINT d3_RotateAtlasPoint(float* m, D3_ATLAS_POINT* p)
{
	D3_ATLAS_POINT out;

	out.x = m[0] * p->x + m[4] * p->y + m[8] * p->z;
	out.y = m[1] * p->x + m[5] * p->y + m[9] * p->z;
	out.z = p->z;
	return out;
}

/* Fill the texture coordinates of 64 tile variants with four triangles each: variant 0 covers
 * the tile up to the inset, the others shift, scale and rotate every triangle at random. */
/* ADDRESS: GOLD 0x0043f300 */
/* ADDRESS: GOLDDE 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	D3_ATLAS_POINT rotated;
	D3_ATLAS_POINT right, corner, bottom;
	D3_ATLAS_POINT unit_right, unit_corner, unit_bottom;
	D3_ATLAS_POINT angles;
	float matrix[16];
	float x, y, scale, inset, turn;
	int record;
	D3_FLOOR_FACE_UV* tile;
	D3_FLOOR_FACE_UV* face;

	inset = 1.0f / (float) *(unsigned int*) &d3_FloorTileTexResolution;
	right.x = 1.0f - inset - inset;
	right.y = 0.0f;
	right.z = 0.0f;
	bottom.x = 0.0f;
	bottom.y = 1.0f - inset - inset;
	bottom.z = 0.0f;
	corner.x = right.x + bottom.x;
	corner.y = right.y + bottom.y;
	corner.z = right.z + bottom.z;

	tile = (D3_FLOOR_FACE_UV*) output;
	face = tile + 0;
	face->u1 = inset;
	face->v1 = inset;
	face->u0 = bottom.x + inset;
	face->v0 = bottom.y + inset;
	face->u2 = right.x + inset;
	face->v2 = right.y + inset;
	face = tile + 1;
	face->u0 = right.x + inset;
	face->v0 = right.y + inset;
	face->u1 = corner.x + inset;
	face->v1 = corner.y + inset;
	face->u2 = bottom.x + inset;
	face->v2 = bottom.y + inset;
	face = tile + 2;
	face->u0 = inset;
	face->v0 = inset;
	face->u1 = corner.x + inset;
	face->v1 = corner.y + inset;
	face->u2 = bottom.x + inset;
	face->v2 = bottom.y + inset;
	face = tile + 3;
	face->u0 = inset;
	face->v0 = inset;
	face->u1 = right.x + inset;
	face->v1 = right.y + inset;
	face->u2 = corner.x + inset;
	face->v2 = corner.y + inset;

	unit_right.x = 1.0f;
	unit_right.y = 0.0f;
	unit_right.z = 0.0f;
	unit_corner.x = 1.0f;
	unit_corner.y = 1.0f;
	unit_corner.z = 0.0f;
	unit_bottom.x = 0.0f;
	unit_bottom.y = 1.0f;
	unit_bottom.z = 0.0f;
	for (record = 0; record < 63; record++) {
		tile = ((D3_FLOOR_FACE_UV(*)[4]) output)[record + 1];

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 0;
		face->u1 = x;
		face->v1 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u0 = rotated.x * scale + x;
		face->v0 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 1;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u0 = rotated.x * scale + x;
		face->v0 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 2;
		face->u0 = x;
		face->v0 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 3;
		face->u0 = x;
		face->v0 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;
	}
}
