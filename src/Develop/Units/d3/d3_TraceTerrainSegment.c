#include <math.h>
#include <stdlib.h>

/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} D3_TERRAIN_VECTOR3;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} D3_TERRAIN_VECTOR4;

extern float d3_TerrainTraceClearance;
extern float flt_1_0;

void d3sm_3D2SuperMap(void*, D3_TERRAIN_VECTOR3*, int*, int*, float*);

/* ADDRESS: GOLDDETL 0x005cadf0 */
/* ADDRESS: GOLDDE 0x005dcf00 */
int d3_TraceTerrainSegment(
	void* map,
	D3_TERRAIN_VECTOR3* from,
	D3_TERRAIN_VECTOR3* to,
	int gx,
	int gy,
	int* ox,
	int* oy
)
{
	int cx;
	D3_TERRAIN_VECTOR4 d;
	D3_TERRAIN_VECTOR4 cur;
	int cy;
	float h;
	float t;
	float step;
	int dx;
	int dy;

	d3sm_3D2SuperMap(map, to, ox, oy, &h);
	dx = abs(*ox - gx);
	dy = abs(*oy - gy);
	if (dx <= 1 && dy <= 1) {
		if (d3_TerrainTraceClearance + h > to->y) {
			return 1;
		}
		return 0;
	}
	step = flt_1_0 / (float) sqrt((float) (dy * dy) + dx * dx);
	d.x = to->x - from->x;
	d.y = to->y - from->y;
	d.z = to->z - from->z;
	cur.x = from->x;
	cur.y = from->y;
	cur.z = from->z;
	d.x *= step;
	d.y *= step;
	d.z *= step;
	t = 0.0f;
	do {
		cur.x = d.x + cur.x;
		cur.y = d.y + cur.y;
		cur.z = d.z + cur.z;
		d3sm_3D2SuperMap(map, (D3_TERRAIN_VECTOR3*) &cur, &cx, &cy, &h);
		if (d3_TerrainTraceClearance + h > cur.y) {
			to->x = cur.x;
			to->y = cur.y;
			to->z = cur.z;
			return 1;
		}
		t += step;
	} while (t < flt_1_0);
	return 0;
}
