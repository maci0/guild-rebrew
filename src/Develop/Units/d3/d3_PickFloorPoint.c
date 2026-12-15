#include "Develop/Units/d3/d3_floor_tl.h"
typedef struct D3_PICK_VIEWPORT {
	unsigned long x;
	unsigned long y;
	unsigned long width;
	unsigned long height;
	float min_z;
	float max_z;
} D3_PICK_VIEWPORT;
typedef struct D3_FLOOR_PICK_CELL {
	char pad[0x1ee];
	unsigned char active;
	char pad2[5];
} D3_FLOOR_PICK_CELL;

extern char* d3_ActiveCamera;
extern char d3_D3DViewport[];
extern float d3_ProjectionMatrix[16];
extern float d3_FrameMaxDepth;

double sqrt(double);
float* __stdcall D3DXMatrixTranslationDispatch(float*, float, float, float);
float* __stdcall D3DXMatrixMultiplyDispatch(float*, float*, float*);
float* __stdcall D3DXVec3ProjectDispatch(float*, float*, D3_PICK_VIEWPORT*, float*, float*, float*);

/* ADDRESS: GOLDTL 0x00441ab0 */
/* ADDRESS: GOLDDE 0x0043a430 */
int d3_PickFloorPoint(D3_FLOOR_TL* floor, int mx, int my, float radius, float* out)
{
	float world[16];
	float view[16];
	float v[3];
	float r2;
	int packed;
	float cur[4];
	float best;
	float pos[4];
	int a;
	int b;
	int row;
	int col;
	float dx;
	float dy;
	float z;
	float p[3];
	unsigned char* height;

	if (floor == 0) {
		return -1;
	}
	D3DXMatrixTranslationDispatch(
		world,
		floor->floorOriginX.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x4c),
		floor->floorOriginY.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x50),
		floor->floorOriginZ.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x54)
	);
	D3DXMatrixMultiplyDispatch(world, world, (float*) (((char*) d3_ActiveCamera) + 0x18c));
	r2 = radius * radius;
	view[14] = 0.0f;
	view[13] = 0.0f;
	view[12] = 0.0f;
	view[11] = 0.0f;
	view[9] = 0.0f;
	view[8] = 0.0f;
	view[7] = 0.0f;
	view[6] = 0.0f;
	view[4] = 0.0f;
	view[3] = 0.0f;
	view[2] = 0.0f;
	view[1] = 0.0f;
	view[15] = 1.0f;
	view[10] = 1.0f;
	view[5] = 1.0f;
	view[0] = 1.0f;
	best = 1.0f;
	packed = -1;

	for (b = 0; b < 8; b++) {
		for (a = 0; a < 8; a++) {
			if (((D3_FLOOR_PICK_CELL*) (((char*) floor) + 0xa0))[b * 8 + a].active > 0) {
				pos[0] = (float) (floor->floorCellSpan * b) * floor->cellYAxisX;
				pos[1] = (float) (floor->floorCellSpan * b) * floor->cellYAxisY;
				pos[2] = (float) (floor->floorCellSpan * b) * floor->cellYAxisZ.f32;
				pos[0] += (float) (floor->floorCellSpan * a) * floor->cellXAxisX.f32;
				pos[1] += (float) (floor->floorCellSpan * a) * floor->cellXAxisY;
				pos[2] += (float) (floor->floorCellSpan * a) * floor->cellXAxisZ;
				for (row = 0; row < floor->floorCellSpan; row++) {
					height = floor->heightMap.up + (floor->floorCellSpan * b + row) * floor->heightGridSide +
							 floor->floorCellSpan * a;
					cur[0] = pos[0];
					cur[1] = pos[1];
					cur[2] = pos[2];
					for (col = 0; col < floor->floorCellSpan; height++, col++) {
						v[0] = cur[0];
						v[1] = (float) *height * floor->cellZAxisY.f32 + cur[1];
						v[2] = cur[2];
						D3DXVec3ProjectDispatch(
							p,
							v,
							(D3_PICK_VIEWPORT*) d3_D3DViewport,
							d3_ProjectionMatrix,
							view,
							world
						);
						if (p[0] >= (float) ((D3_PICK_VIEWPORT*) d3_D3DViewport)->x &&
							p[0] <= (float) (((D3_PICK_VIEWPORT*) d3_D3DViewport)->x +
											 ((D3_PICK_VIEWPORT*) d3_D3DViewport)->width) &&
							p[1] >= (float) ((D3_PICK_VIEWPORT*) d3_D3DViewport)->y &&
							p[1] <= (float) (((D3_PICK_VIEWPORT*) d3_D3DViewport)->y +
											 ((D3_PICK_VIEWPORT*) d3_D3DViewport)->height) &&
							p[2] >= 0.0f && p[2] < 1.0f) {
							dy = (float) my - p[1];
							dx = (float) mx - p[0];
							if (dx * dx + dy * dy < r2) {
								z = (float) sqrt(dx * dx + dy * dy) / radius * (p[2] / d3_FrameMaxDepth);
								if (z < best && (floor->floorCellSpan * b + row) < floor->heightGridSide &&
									(floor->floorCellSpan * a + col) < floor->heightGridSide) {
									best = z;
									packed =
										((floor->floorCellSpan * b + row) << 16) | (floor->floorCellSpan * a + col);
									out[0] = p[0];
									out[1] = p[1];
									out[2] = p[2];
								}
							}
						}
						cur[0] += floor->cellXAxisX.f32;
						cur[1] += floor->cellXAxisY;
						cur[2] += floor->cellXAxisZ;
					}
					pos[0] += floor->cellYAxisX;
					pos[1] += floor->cellYAxisY;
					pos[2] += floor->cellYAxisZ.f32;
				}
			}
		}
	}
	return packed;
}
