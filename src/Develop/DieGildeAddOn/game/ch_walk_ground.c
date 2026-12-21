/* clang-format off */
#include "Develop/Units/d3/d3sm_map_record.h"
/* clang-format on */
char* d3sm_GetObjectSuperMap(char*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
void d3_GetFloorHeight(int, float*, int, int*, int*, float*);
int d3_GetContextIndex(int);
void d3_SetNodePosition(char*, float*);

/* Eases a character's height towards the ground of its map cell; returns
 * the cell type. */
/* ADDRESS: GOLDTL 0x00407610 */
/* ADDRESS: GOLDDETL 0x004067b0 */
/* ADDRESS: GOLDDE 0x00406a70 */
int ch_AdjustHeightToGround(char* ev)
{
	char* map;
	char* obj;
	char* node;
	int cell;
	int row;
	int col;
	float ground;
	float height;
	float pos[4];

	map = d3sm_GetObjectSuperMap(*(char**) (ev + 0x14));
	obj = *(char**) (ev + 0x14);
	cell = 0;
	node = *(char**) (obj + 0x34);
	if (map != 0) {
		pos[0] = *(float*) (node + 0x4c);
		pos[1] = *(float*) (node + 0x50);
		pos[2] = *(float*) (node + 0x54);
		if (d3sm_3D2SuperMap(map, pos, &col, &row, &height)) {
			cell = *(int*) (((D3SM_MAP_RECORD*) map)->f_24.p + (((D3SM_MAP_RECORD*) map)->f_20 * row + col) * 0x1c);
			if ((cell != 0 && cell != 0xd) || *(int*) (*(char**) (obj + 0x88) + 0xac) != 0) {
				node = *(char**) (obj + 0x34);
				if (*(int*) (*(char**) (obj + 0x88) + 0xac) != 0) {
					d3_GetFloorHeight(
						*(int*) (*(char**) (obj + 0x88) + 0xac),
						(float*) (node + 0x4c),
						1,
						&col,
						&row,
						&ground
					);
					if (cell == 0 || cell == 0xd || !(ground - height < -5.0)) {
						height = ground;
					}
				}
				if (d3_GetContextIndex(*(int*) (obj + 0x88)) == 0) {
					height += 3.0f;
				}
				*(float*) (node + 0x50) = (height - *(float*) (node + 0x50)) * 0.25f + *(float*) (node + 0x50);
				d3_SetNodePosition(node, (float*) (node + 0x4c));
			}
		}
	}
	return cell;
}

/* Pair list walked by ch_DownsamplePath. count at +0, bytes at +8. */
/* SIZE 0xc */
typedef struct PathPt {
	unsigned char x;
	unsigned char y;
} PathPt;

typedef struct PairRun {
	int count;
	int pad4;
	PathPt* pts;
} PairRun;

/* ADDRESS: GOLD 0x00406bc0 */
/* ADDRESS: GOLDTL 0x00407760 */
/* ADDRESS: GOLDDETL 0x00406900 */
/* ADDRESS: GOLDDE 0x00406bc0 */
int ch_DownsamplePath(char* flags, PairRun* src, PathPt* dst, char* scale)
{
	int n;
	int i;
	int step;
	PathPt* p;
	int y;

	n = 0;
	i = 1;
	if (flags != 0 && (flags[4] & 0x10) != 0) {
		step = 2;
	}
	else {
		step = (12.0f / *(float*) (scale + 0x10) + 0.5f);
		if (step < i) {
			step = i;
		}
	}
	while (i < src->count) {
		p = &src->pts[i];
		y = p->y;
		dst[n].x = p->x;
		dst[n].y = y;
		n++;
		i += step;
	}
	if (i != src->count - 1) {
		n++;
		dst[n - 1].x = src->pts[src->count - 1].x;
		dst[n - 1].y = src->pts[src->count - 1].y;
	}
	return n;
}
