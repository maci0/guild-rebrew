#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

extern float* d3_ProjectFloorCellBounds(D3_FLOOR_TL* floor, D3_FLOOR_CELL* cell, int gridX, int gridY);
extern unsigned char d3_TestBoxAgainstFrustum(float* box, float* pmin, float* pmax);

/* ADDRESS: GOLDTL 0x00441050 */
/* Moves the floor's origin and axes into view space, tests each of the 8 by 8 cells against the view frustum and adds
 * the cell meshes to the frame statistics. Returns the number of visible cells. */
/* ADDRESS: GOLDDETL 0x00439a10 */
int d3_UpdateFloorVisibility(D3_FLOOR_TL* floor)
{
	float* m;
	float offset[3];
	float* corners;
	D3_FLOOR_CELL* cell;
	int count;
	float center[4];
	unsigned int i;
	unsigned int j;
	int k;
	unsigned char clip;

	count = 0;
	m = (float*) d3_ActiveCamera;
	offset[0] = floor->floorOriginX.f32 - m[0x13];
	offset[1] = floor->floorOriginY.f32 - m[0x14];
	offset[2] = floor->floorOriginZ.f32 - m[0x15];
	d3_FloorCellOriginX = offset[0] * m[0x63] + offset[1] * m[0x67] + offset[2] * m[0x6b];
	d3_FloorCellOriginY = offset[0] * m[0x64] + offset[1] * m[0x68] + offset[2] * m[0x6c];
	d3_FloorCellOriginZ = offset[0] * m[0x65] + offset[1] * m[0x69] + offset[2] * m[0x6d];
	d3_FloorCellAxisXX = floor->cellXAxisY * m[0x67] + floor->cellXAxisZ * m[0x6b] + m[0x63] * floor->cellXAxisX.f32;
	d3_FloorCellAxisXY = m[0x64] * floor->cellXAxisX.f32 + m[0x68] * floor->cellXAxisY + m[0x6c] * floor->cellXAxisZ;
	d3_FloorCellAxisXZ = floor->cellXAxisY * m[0x69] + floor->cellXAxisZ * m[0x6d] + m[0x65] * floor->cellXAxisX.f32;
	d3_FloorCellAxisYX = floor->cellYAxisY * m[0x67] + floor->cellYAxisZ.f32 * m[0x6b] + m[0x63] * floor->cellYAxisX;
	d3_FloorCellAxisYY = m[0x64] * floor->cellYAxisX + m[0x68] * floor->cellYAxisY + m[0x6c] * floor->cellYAxisZ.f32;
	d3_FloorCellAxisYZ = floor->cellYAxisY * m[0x69] + floor->cellYAxisZ.f32 * m[0x6d] + m[0x65] * floor->cellYAxisX;
	d3_FloorCellAxisZ[0] = floor->cellZAxisY.f32 * m[0x67] + floor->cellZAxisZ * m[0x6b] + m[0x63] * floor->cellZAxisX;
	d3_FloorCellAxisZ[1] = m[0x64] * floor->cellZAxisX + m[0x68] * floor->cellZAxisY.f32 + m[0x6c] * floor->cellZAxisZ;
	d3_FloorCellAxisZ[2] = floor->cellZAxisY.f32 * m[0x69] + floor->cellZAxisZ * m[0x6d] + m[0x65] * floor->cellZAxisX;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			cell = &floor->cells[i][j];
			corners = d3_ProjectFloorCellBounds(floor, cell, j, i);
			clip = d3_TestBoxAgainstFrustum(corners, &cell->nearestDepth, &cell->farthestDepth);
			cell->clipFlags = clip;
			if (clip & 0x40) {
				cell->visible = 0;
			}
			else {
				cell->visible = 1;
				center[0] = corners[0];
				center[1] = corners[1];
				center[2] = corners[2];
				for (k = 1; k < 8; k++) {
					center[0] += corners[k * 20 + 0];
					center[1] += corners[k * 20 + 1];
					center[2] += corners[k * 20 + 2];
				}
				count++;
				center[0] *= 0.125f;
				center[1] *= 0.125f;
				center[2] *= 0.125f;
				cell->viewCenter[0] = center[0];
				cell->viewCenter[1] = center[1];
				cell->viewCenter[2] = center[2];
				center[3] = sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				cell->viewDistance = center[3];
			}
			for (k = 0; k < 8; k++) {
				if (cell->meshes[k].blendMesh != 0) {
					if (cell->visible > 0) {
						d3_RenderedVertexCount +=
							cell->meshes[k].blendMesh->vtbl->GetNumVertices(cell->meshes[k].blendMesh);
						d3_RenderedFaceCount += cell->meshes[k].blendMesh->vtbl->GetNumFaces(cell->meshes[k].blendMesh);
					}
					d3_FrameFaceCount += cell->meshes[k].blendMesh->vtbl->GetNumFaces(cell->meshes[k].blendMesh);
					d3_FrameVertexCount += cell->meshes[k].blendMesh->vtbl->GetNumVertices(cell->meshes[k].blendMesh);
				}
				if (cell->meshes[k].uniqueMesh != 0) {
					if (cell->visible > 0) {
						d3_RenderedVertexCount +=
							cell->meshes[k].uniqueMesh->vtbl->GetNumVertices(cell->meshes[k].uniqueMesh);
						d3_RenderedFaceCount +=
							cell->meshes[k].uniqueMesh->vtbl->GetNumFaces(cell->meshes[k].uniqueMesh);
					}
					d3_FrameFaceCount += cell->meshes[k].uniqueMesh->vtbl->GetNumFaces(cell->meshes[k].uniqueMesh);
					d3_FrameVertexCount += cell->meshes[k].uniqueMesh->vtbl->GetNumVertices(cell->meshes[k].uniqueMesh);
				}
			}
		}
	}
	return count;
}
