#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

extern float d3_FloorCellAxisYX;
extern float d3_FloorCellAxisYY;
extern float d3_FloorCellAxisYZ;
extern float d3_FloorCellOriginX;
extern float d3_FloorCellOriginY;
extern float d3_FloorCellOriginZ;
extern float d3_FloorCellAxisXX;
extern float d3_FloorCellAxisXY;
extern float d3_FloorCellAxisXZ;
#include "Develop/DieGildeAddOn/game/game_data.h"

extern unsigned int d3_ProjectFloorCellBounds(int, int, int, int);
extern unsigned char d3_TestBoxAgainstFrustum(void*, char*, char*);

typedef int(__stdcall* D3_MESH_QUERY_FN)(void*);

/* ADDRESS: GOLDTL 0x00441050 */
/* Recomputes the two cached shadow boxes of an entity from the eight
 * surrounding placements and sums the visibility/occupancy callbacks of the
 * 8x8 cell grid. Returns the number of lit cells. */
/* ADDRESS: GOLDDETL 0x00439a10 */
int d3_UpdateFloorVisibility(D3_FLOOR_TL* floor)
{
	float* m;
	float dx;
	float dy;
	float dz;

	float* f;
	float* p;
	char* w;
	void** objects;
	D3_MESH_QUERY_FN fn;
	int count;

	float center[4];
	unsigned int i;
	unsigned int j;
	int k;
	unsigned char res;

	m = (float*) d3_ActiveCamera;
	dx = floor->floorOriginX.f32 - m[0x13];
	dy = floor->floorOriginY.f32 - m[0x14];
	dz = floor->floorOriginZ.f32 - m[0x15];
	count = 0;
	d3_FloorCellOriginX = dy * m[0x67] + dz * m[0x6b] + dx * m[0x63];
	d3_FloorCellOriginY = dx * m[0x64] + dy * m[0x68] + dz * m[0x6c];
	d3_FloorCellOriginZ = dy * m[0x69] + dz * m[0x6d] + dx * m[0x65];
	d3_FloorCellAxisXX = floor->cellXAxisY * m[0x67] + floor->cellXAxisZ * m[0x6b] + m[0x63] * floor->cellXAxisX.f32;
	d3_FloorCellAxisXY = m[0x64] * floor->cellXAxisX.f32 + m[0x68] * floor->cellXAxisY + m[0x6c] * floor->cellXAxisZ;
	d3_FloorCellAxisXZ = floor->cellXAxisY * m[0x69] + floor->cellXAxisZ * m[0x6d] + m[0x65] * floor->cellXAxisX.f32;
	d3_FloorCellAxisYX = floor->cellYAxisY * m[0x67] + floor->cellYAxisZ.f32 * m[0x6b] + m[0x63] * floor->cellYAxisX;
	d3_FloorCellAxisYY = m[0x64] * floor->cellYAxisX + m[0x68] * floor->cellYAxisY + m[0x6c] * floor->cellYAxisZ.f32;
	d3_FloorCellAxisYZ = floor->cellYAxisY * m[0x69] + floor->cellYAxisZ.f32 * m[0x6d] + m[0x65] * floor->cellYAxisX;
	d3_FloorCellAxisZ[0] = floor->cellZAxisY.f32 * m[0x67] + floor->cellZAxisZ * m[0x6b] + m[0x63] * floor->cellZAxisX;
	d3_FloorCellAxisZ[1] = m[0x64] * floor->cellZAxisX + m[0x68] * floor->cellZAxisY.f32 + m[0x6c] * floor->cellZAxisZ;
	d3_FloorCellAxisZ[2] = floor->cellZAxisY.f32 * m[0x69] + floor->cellZAxisZ * m[0x6d] + m[0x65] * floor->cellZAxisX;
	for (i = 0, w = ((char*) floor) + 0x280; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			p = (float*) d3_ProjectFloorCellBounds((int) floor, (int) (w - 0x1e0), j, i);
			res = d3_TestBoxAgainstFrustum(p, w, w + 4);
			*(unsigned char*) (w + 0x11) = res;
			if ((res & 0x40) != 0) {
				w[0xe] = 0;
			}
			else {
				w[0xe] = 1;
				f = p + 0x16;
				center[0] = p[0];
				center[1] = p[1];
				center[2] = p[2];
				k = 7;
				do {
					center[0] = center[0] + f[-2];
					center[1] = center[1] + f[-1];
					center[2] = center[2] + *f;
					f = f + 0x14;
					k -= 1;
				} while (k != 0);
				center[0] = center[0] * 0.125f;
				count += 1;
				center[1] = center[1] * 0.125f;
				center[2] = center[2] * 0.125f;
				*(float*) (w - 0x20) = center[0];
				*(float*) (w - 0x1c) = center[1];
				*(float*) (w - 0x18) = center[2];
				center[3] = sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				*(float*) (w - 4) = center[3];
			}
			objects = (void**) (w - 0x1cc);
			k = 8;
			do {
				if (objects[1] != 0) {
					if (*(unsigned char*) (w + 0xe) > 0) {
						d3_RenderedVertexCount +=
							(*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x14))(objects[1]);
						d3_RenderedFaceCount +=
							(*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x10))(objects[1]);
					}
					d3_FrameFaceCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x10))(objects[1]);
					d3_FrameVertexCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x14))(objects[1]);
				}
				if (objects[0] != 0) {
					if (*(unsigned char*) (w + 0xe) > 0) {
						d3_RenderedVertexCount +=
							(*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x14))(objects[0]);
						d3_RenderedFaceCount +=
							(*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x10))(objects[0]);
					}
					d3_FrameFaceCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x10))(objects[0]);
					d3_FrameVertexCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x14))(objects[0]);
				}
				objects = (void**) ((char*) objects + 0x34);
				k -= 1;
			} while (k != 0);
			w += 0x1f4;
		}
	}
	return count;
}
