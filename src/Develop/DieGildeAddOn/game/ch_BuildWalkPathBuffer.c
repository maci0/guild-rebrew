/* Project a walk order to screen cells and build the path buffer. */

#include "Develop/DieGildeAddOn/game/ch_walk_path.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

char* d3sm_GetObjectSuperMap(int);
char d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/d3/d3_object.h"
void m_FreeTracked(int);
int m_alloc(int, char*);
typedef struct PairRun PairRun;
typedef struct PathPt PathPt;
int ch_DownsamplePath(char* flags, PairRun* src, PathPt* dst, char* scale);

/* ADDRESS: GOLDTL 0x004090d0 */
/* ADDRESS: GOLDDETL 0x004081c0 */
/* ADDRESS: GOLD 0x00408490 */
/* ADDRESS: GOLDDE 0x00408490 */
unsigned int ch_BuildWalkPathBuffer(int walk_action)
{
	char* obj;
	char* tex;
	int startY;
	int tempX;
	int tempY;
	int destX;
	int destY;
	float floatTemp;
	int startX;

	obj = *(char**) (walk_action + 0x14);
	tex = (char*) d3sm_GetObjectSuperMap((int) obj);
	if (!d3sm_3D2SuperMap(
			(float*) tex,
			(float*) (*(int*) (*(int*) (walk_action + 0x14) + 0x34) + 0x4c),
			&startX,
			&startY,
			&floatTemp
		)) {
		return 0;
	}
	if (!d3sm_3D2SuperMap(
			(float*) tex,
			(float*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x4c),
			&destX,
			&destY,
			&floatTemp
		)) {
		return 0;
	}
	if (startX < 1) {
		startX = 1;
	}
	else if (startX > *(int*) (tex + 0x20) + -2) {
		startX = *(int*) (tex + 0x20) + -2;
	}
	if (startY < 1) {
		startY = 1;
	}
	else if (startY > *(int*) (tex + 0x20) + -2) {
		startY = *(int*) (tex + 0x20) + -2;
	}
	d3sm_FindNearestValidCell((int) tex, startX, startY, &tempX, &tempY);
	startX = tempX;
	startY = tempY;
	ch_FindWalkableCell(
		tex,
		(float*) (*(int*) (obj + 0x34) + 0x4c),
		(float*) (walk_action + 0x144),
		destX,
		destY,
		&tempX,
		&tempY,
		4,
		0
	);
	destX = tempX;
	destY = tempY;
	ch_WalkPathState.cells = (unsigned char*) ch_WalkPathCells;
	ch_WalkPathState.max = 0x200;
	if (FindPath(&ch_WalkPathState, tex, startX, startY, destX, destY, *(unsigned char*) (obj + 0x240)) == 0xffff) {
		return 0;
	}
	if (*(int*) (walk_action + 0xf4)) {
		m_FreeTracked(*(int*) (walk_action + 0xf4));
		*(int*) (walk_action + 0xf4) = 0;
	}
	if ((*(int*) (walk_action + 0xf4) = m_alloc(ch_WalkPathState.n * 2, "ch_t:waypoints")) == 0) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	*(int*) (walk_action + 0xf0) =
		ch_DownsamplePath(obj, (PairRun*) &ch_WalkPathState, (PathPt*) *(int*) (walk_action + 0xf4), tex);
	*(int*) (walk_action + 0xf8) = 0;
	*(int*) (walk_action + 0xfc) = -1;
	*(int*) (walk_action + 0x134) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x4c);
	*(int*) (walk_action + 0x138) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x50);
	*(int*) (walk_action + 0x13c) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x54);
	return 1;
}
