#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor_tl.h"
extern float d3_FloorCellAxisYX;
extern float d3_FloorCellAxisYY;
extern float d3_FloorCellAxisYZ;
extern float d3_FloorCellOriginX;
extern float d3_FloorCellOriginY;
extern float d3_FloorCellOriginZ;
extern float d3_FloorCellAxisXX;
extern float d3_FloorCellAxisXY;
extern float d3_FloorCellAxisXZ;

/* Eight projected corners, 0x50 bytes each, 0x6b8080..0x6b8300. */
float d3_FloorCellProjectedCorners[8][20];

/* Camera/projection matrix builder: combines a translation step with the
   basis rows from the constant block at 0x1042180 and stores the four
   resulting columns at 0x6b8080. */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} PROJECTED_VECTOR;

/* Project one corner of the cell box. */
#define PROJECT_CORNER(out, xs, ys)                                                                                    \
	q.x = d3_FloorCellAxisXX * (xs);                                                                                   \
	q.x += d3_FloorCellOriginX;                                                                                        \
	q.y = d3_FloorCellAxisXY * (xs);                                                                                   \
	q.y += d3_FloorCellOriginY;                                                                                        \
	q.z = d3_FloorCellAxisXZ * (xs);                                                                                   \
	q.z += d3_FloorCellOriginZ;                                                                                        \
	t.x = d3_FloorCellAxisYX * (ys) + q.x;                                                                             \
	t.y = d3_FloorCellAxisYY * (ys) + q.y;                                                                             \
	t.z = d3_FloorCellAxisYZ * (ys) + q.z;                                                                             \
	(out)[0] = d3_FloorCellAxisZ[0] * z + t.x;                                                                         \
	(out)[1] = d3_FloorCellAxisZ[1] * z + t.y;                                                                         \
	(out)[2] = d3_FloorCellAxisZ[2] * z + t.z

/* ADDRESS: GOLDTL 0x00440260 */
/* ADDRESS: GOLDDETL 0x00438c20 */
unsigned int d3_ProjectFloorCellBounds(D3_FLOOR_TL* floor, int cell, int gridX, int gridY)
{
	PROJECTED_VECTOR q;
	PROJECTED_VECTOR t;
	float x0;
	float x1;
	float y0;
	float y1;
	float z;

	x0 = (floor->floorCellSpan * gridX);
	x1 = ((gridX + 1) * floor->floorCellSpan);
	y0 = (floor->floorCellSpan * gridY);
	y1 = ((gridY + 1) * floor->floorCellSpan);
	z = *(unsigned char*) (cell + 0x1ec);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[0], x0, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[1], x1, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[2], x1, y1);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[3], x0, y1);
	z = *(unsigned char*) (((int) floor) + 0x28d + (gridX + gridY * 8) * 500);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[4], x0, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[5], x1, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[6], x1, y1);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[7], x0, y1);
	return (unsigned int) d3_FloorCellProjectedCorners;
}
