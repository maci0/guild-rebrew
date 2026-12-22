#include "Develop/Units/d3/d3sm_map_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char ch_WalkPathCells[];
extern char str_ch_t_waypoints[];
#include <string.h>

extern int d3_RemoveObjectAnimation();
extern int d3_ReleaseAnim();
extern int d3_FindAnimByName();
extern int d3_RemoveObjectAnim();
extern int d3_GetContextIndex();
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
extern float ch_WalkPathWorldOffset[3];

#ifdef REBREW_GOLD
#define VA_6B5C38 ((int) ch_WalkPathWorldOffset)
#define VA_14D0C20 0x14696e0
#else
#define VA_6B5C38 ((int) ch_WalkPathWorldOffset)
#define VA_14D0C20 0x14d0c20
#endif

extern int ch_FindCharacterByName();
extern char d3sm_3D2SuperMap();
extern short FindPath();
extern int ch_DownsamplePath();
extern int d3_GridPointToWorld();
extern int CompareVector3WithinTolerance();

struct path_421350 {
	int n;
	int max;
	unsigned char* cells;
};
/* Path start offset vector, VA_6B5C38..0x6b5c44. */
float ch_WalkPathWorldOffset[3];
extern char ch_SceneDebugSwitch;
/* Path scratch header at VA_14D0C20..0x14d0c2c. */
struct path_421350 ch_WalkPathState;

typedef struct {
	unsigned int x;
	unsigned int z;
	int flags;
} GRID_CELL;

/* Rebuilds one object's render state from its definition record. Native
 * extent 1056 bytes. */
/* ADDRESS: GOLD 0x00408690 */
/* ADDRESS: GOLDTL 0x004094c0 */
/* ADDRESS: GOLDDETL 0x004083c0 */
/* ADDRESS: GOLDDE 0x00408690 */
unsigned int ch_BuildWalkPath(int rec, int gridContext)
{
	char buf[0x60];
	int start_row;
	int start_column;
	int obj;
	int r;
	void (*fn)(int);

	obj = *(int*) (rec + 0x14);
	if (*(int*) (obj + 0x7c) != 0) {
		sprintf(buf, "morph_%i", obj);
		d3_RemoveObjectAnimation(*(int*) (*(int*) (obj + 0x34) + 0x1ec) + 0xf4, buf);
		r = d3_FindAnimByName(buf);
		d3_ReleaseAnim(r, 1);
		*(int*) (obj + 0x7c) = 0;
	}
	d3_RemoveObjectAnim(*(int*) (obj + 0x34));
	*(int*) (obj + 0x80) = 0;
	*(int*) (obj + 0x7c) = 0;
	*(int*) (obj + 0x70) = 0;
	*(float*) (obj + 0x1a4) = 1.0f;
	*(unsigned short*) (*(int*) (rec + 0x14) + 0x8c) &= 0xfff7;
	*(int*) (rec + 0xf4) = 0;
	*(int*) (rec + 0x104) = 0;
	*(int*) (rec + 0x154) = -1;
	memset((void*) (obj + 0x90), 0, 0x80);
	{
		GRID_CELL cell;
		cell.x = *(unsigned int*) (rec + 0x30);
		cell.z = *(unsigned int*) (rec + 0x34);
		if (d3_GetContextIndex(*(int*) (obj + 0x88)) != *(int*) (rec + 0x38)) {
			ch_RemoveQueueEntry((char*) rec);
			return 0;
		}
		if (*(unsigned char*) (rec + 0x160) & 8) {
			*(int*) (rec + 0x110) = ch_FindCharacterByName(rec + 0x114);
		}
		r = d3sm_3D2SuperMap(
			gridContext,
			*(int*) (*(int*) (rec + 0x14) + 0x34) + 0x4c,
			&start_column,
			&start_row,
			&cell.flags
		);
		if (r == 0) {
			if (ch_SceneDebugSwitch != 0) {
				*(unsigned char*) (*(int*) (rec + 0x14) + 0x8c) |= 8;
			}
			if (*(int*) (rec + 0xf4) != 0) {
				m_FreeTracked((void*) *(int*) (rec + 0xf4));
				*(int*) (rec + 0xf4) = 0;
			}
			ch_RemoveQueueEntry((char*) rec);
			return 0;
		}
		if (start_column < 1) {
			start_column = 1;
		}
		else {
			if (start_column > ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2) {
				start_column = ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2;
			}
		}
		if (start_row < 1) {
			start_row = 1;
		}
		else {
			if (start_row > ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2) {
				start_row = ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2;
			}
		}
		if (*(unsigned char*) (obj + 4) & 4) {
			*(unsigned int*) (rec + 0x160) &= 0xffffffef;
		}
		if (*(unsigned int*) (rec + 0x160) & 0x10) {
			ch_FindWalkableCell(
				(char*) gridContext,
				(float*) (*(int*) (obj + 0x34) + 0x4c),
				(float*) (rec + 0x144),
				cell.x,
				cell.z,
				&cell.z,
				&cell.x,
				8,
				*(unsigned int*) (rec + 0x160)
			);
		}
		else {
			ch_FindWalkableCell(
				(char*) gridContext,
				(float*) (*(int*) (obj + 0x34) + 0x4c),
				(float*) (*(int*) (obj + 0x34) + 0x4c),
				cell.x,
				cell.z,
				&cell.z,
				&cell.x,
				8,
				*(unsigned int*) (rec + 0x160)
			);
		}
		ch_WalkPathState.cells = (unsigned char*) &ch_WalkPathCells;
		ch_WalkPathState.max = 0x200;
		if (FindPath(
				(void*) &ch_WalkPathState,
				gridContext,
				start_column,
				start_row,
				cell.z,
				cell.x,
				*(unsigned char*) (obj + 0x240)
			) == -1) {
			*(char*) (*(int*) (rec + 0x14) + 0x110) = 0;
			if (ch_SceneDebugSwitch != 0) {
				*(unsigned char*) (*(int*) (rec + 0x14) + 0x8c) |= 8;
			}
			if (*(int*) (rec + 0xf4) != 0) {
				m_FreeTracked((void*) *(int*) (rec + 0xf4));
				*(int*) (rec + 0xf4) = 0;
			}
			fn = (void (*)(int)) * (int*) (rec + 0x15c);
			if (fn != 0) {
				fn(rec);
			}
			ch_RemoveQueueEntry((char*) rec);
			return 0;
		}
		*(int*) (rec + 0xf4) = (int) m_alloc(ch_WalkPathState.n * 2, (char*) &str_ch_t_waypoints);
		*(int*) (rec + 0xf0) =
			ch_DownsamplePath(obj, (void*) &ch_WalkPathState, (void*) *(int*) (rec + 0xf4), gridContext);
		*(int*) (rec + 0xf8) = 0;
		*(int*) (rec + 0xfc) = -1;
		d3_GridPointToWorld(
			gridContext,
			*(unsigned char*) *(int*) (rec + 0xf4),
			((unsigned char*) *(int*) (rec + 0xf4))[1],
			(float*) (rec + 0x124)
		);
		*(float*) (rec + 0x124) = ch_WalkPathWorldOffset[0] + *(float*) (rec + 0x124);
		*(float*) (rec + 0x128) = ch_WalkPathWorldOffset[1] + *(float*) (rec + 0x128);
		*(float*) (rec + 0x12c) = ch_WalkPathWorldOffset[2] + *(float*) (rec + 0x12c);
		if (*(unsigned char*) (rec + 0x160) & 8) {
			obj = *(int*) (rec + 0x110);
			*(int*) (rec + 0x134) = *(int*) (obj + 0x38);
			*(int*) (rec + 0x138) = *(int*) (obj + 0x3c);
			*(int*) (rec + 0x13c) = *(int*) (obj + 0x40);
		}
		else {
			d3_GridPointToWorld(gridContext, cell.z, cell.x, (float*) (rec + 0x134));
			*(float*) (rec + 0x124) = ch_WalkPathWorldOffset[0] + *(float*) (rec + 0x124);
			*(float*) (rec + 0x128) = ch_WalkPathWorldOffset[1] + *(float*) (rec + 0x128);
			*(float*) (rec + 0x12c) = ch_WalkPathWorldOffset[2] + *(float*) (rec + 0x12c);
			if (*(unsigned char*) (rec + 0x160) & 0x10) {
				if (CompareVector3WithinTolerance((void*) (rec + 0x134), (void*) (rec + 0x144), 0x41f00000) == 0) {
					*(int*) (rec + 0x144) = *(int*) (rec + 0x134);
					*(int*) (rec + 0x148) = *(int*) (rec + 0x138);
					*(int*) (rec + 0x14c) = *(int*) (rec + 0x13c);
				}
			}
		}
		*(int*) (rec + 0x104) = 0;
		return 1;
	}
}
