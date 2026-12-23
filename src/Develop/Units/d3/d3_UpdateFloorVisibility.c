#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>

extern unsigned int d3_ProjectFloorCellBounds(int, int, int, int);
extern unsigned char d3_TestBoxAgainstFrustum(void*, char*, char*);

typedef int(__stdcall* D3_MESH_QUERY_FN)(void*);

extern float d3_FloorCellAxisYX;
extern float d3_FloorCellAxisYY;
extern float d3_FloorCellAxisYZ;
extern float d3_FloorCellOriginX;
extern float d3_FloorCellOriginY;
extern float d3_FloorCellOriginZ;
extern float d3_FloorCellAxisXX;
extern float d3_FloorCellAxisXY;
extern float d3_FloorCellAxisXZ;
/* ADDRESS: GOLDTL 0x00441050 */
/* Recomputes the two cached shadow boxes of an entity from the eight
 * surrounding placements and sums the visibility/occupancy callbacks of the
 * 8x8 cell grid. Returns the number of lit cells. */
/* ADDRESS: GOLDDETL 0x00439a10 */
int d3_UpdateFloorVisibility(D3_FLOOR_TL* floor)
{
	typedef struct {
		unsigned char lo : 6;
		unsigned char b6 : 1;
		unsigned char b7 : 1;
	} ClipResult;
	typedef struct {
		void* pad_0[4];
		D3_MESH_QUERY_FN getNumFaces;    /* +0x10 */
		D3_MESH_QUERY_FN getNumVertices; /* +0x14 */
	} MeshVtbl;
	typedef struct {
		MeshVtbl* v;
	} Mesh;
	typedef struct {
		Mesh* a;
		Mesh* b;
		unsigned char pad_8[0x2c];
	} CellPart;
	typedef struct {
		unsigned char pad_0[0x14];
		CellPart parts[8]; /* +0x014 */
		unsigned char pad_1b4[0xc];
		float center[3]; /* +0x1c0 */
		unsigned char pad_1cc[0x10];
		float distance; /* +0x1dc */
		float minDepth; /* +0x1e0 */
		float maxDepth; /* +0x1e4 */
		unsigned char pad_1e8[0x6];
		unsigned char visible; /* +0x1ee */
		unsigned char pad_1ef[0x2];
		ClipResult clip; /* +0x1f1 */
		unsigned char pad_1f2[0x2];
	} VisCell;
	typedef struct {
		unsigned char pad_0[0xa0];
		VisCell cells[8][8]; /* +0x0a0 */
	} FloorCells;
#define CELL cell
#define TESTBOX ((ClipResult (*)(float*, float*, float*)) d3_TestBoxAgainstFrustum)
#define PROJECT ((float* (*) (D3_FLOOR_TL*, VisCell*, int, int)) d3_ProjectFloorCellBounds)
	float* m;
	float* p;
	VisCell* cell;
	int count;
	float center[4];
	unsigned int i;
	unsigned int j;
	int k;


	m = (float*) d3_ActiveCamera;
	center[0] = floor->floorOriginX.f32 - m[0x13];
	center[1] = floor->floorOriginY.f32 - m[0x14];
	center[2] = floor->floorOriginZ.f32 - m[0x15];
	count = 0;
	d3_FloorCellOriginX = center[1] * m[0x67] + center[2] * m[0x6b] + center[0] * m[0x63];
	d3_FloorCellOriginY = center[0] * m[0x64] + center[1] * m[0x68] + center[2] * m[0x6c];
	d3_FloorCellOriginZ = center[1] * m[0x69] + center[2] * m[0x6d] + center[0] * m[0x65];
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
			cell = &((FloorCells*) floor)->cells[i][j];
			p = PROJECT(floor, CELL, j, i);
			CELL->clip = TESTBOX(p, &CELL->minDepth, &CELL->maxDepth);
			if (CELL->clip.b6) {
				CELL->visible = 0;
			}
			else {
				CELL->visible = 1;
				center[0] = p[0];
				center[1] = p[1];
				center[2] = p[2];
				for (k = 1; k < 8; k++) {
					center[0] += p[k * 20];
					center[1] += p[k * 20 + 1];
					center[2] += p[k * 20 + 2];
				}
				center[0] *= 0.125f;
				count++;
				center[1] *= 0.125f;
				center[2] *= 0.125f;
				CELL->center[0] = center[0];
				CELL->center[1] = center[1];
				CELL->center[2] = center[2];
				center[3] = sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				CELL->distance = center[3];
			}
			for (k = 0; k < 8; k++) {
				if (CELL->parts[k].b != 0) {
					if (CELL->visible > 0) {
						d3_RenderedVertexCount += CELL->parts[k].b->v->getNumVertices(CELL->parts[k].b);
						d3_RenderedFaceCount += CELL->parts[k].b->v->getNumFaces(CELL->parts[k].b);
					}
					d3_FrameFaceCount += CELL->parts[k].b->v->getNumFaces(CELL->parts[k].b);
					d3_FrameVertexCount += CELL->parts[k].b->v->getNumVertices(CELL->parts[k].b);
				}
				if (CELL->parts[k].a != 0) {
					if (CELL->visible > 0) {
						d3_RenderedVertexCount += CELL->parts[k].a->v->getNumVertices(CELL->parts[k].a);
						d3_RenderedFaceCount += CELL->parts[k].a->v->getNumFaces(CELL->parts[k].a);
					}
					d3_FrameFaceCount += CELL->parts[k].a->v->getNumFaces(CELL->parts[k].a);
					d3_FrameVertexCount += CELL->parts[k].a->v->getNumVertices(CELL->parts[k].a);
				}
			}
		}
	}
	return count;
}
