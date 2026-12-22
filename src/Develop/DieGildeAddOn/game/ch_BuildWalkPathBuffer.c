/* Project a walk order to screen cells and build the path buffer. */

#include "Develop/DieGildeAddOn/game/game_data.h"
struct path_421350 {
	int n;
	int max;
	unsigned char* cells;
};

char* d3sm_GetObjectSuperMap(int);
char d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
#if defined(REBREW_GOLD)
char d3_SampleHeightmap(float*, float*, int*, int*, float*);
#endif
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/d3/d3_object.h"
void m_FreeTracked(int);
int m_alloc(int, char*);
typedef struct PairRun PairRun;
typedef struct PathPt PathPt;
int ch_DownsamplePath(char* flags, PairRun* src, PathPt* dst, char* scale);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4081c0: addresses read from its body (D18) */
#define ADDR_675AD8 ((int) "ch_t:waypoints")
#else
#define ADDR_675AD8 ((int) "ch_t:waypoints")
#endif
#if defined(REBREW_GOLD)
extern unsigned int g_14696e0;
extern unsigned int g_14696e4;
extern int* g_14696e8;
extern int g_14686e0;
#elif defined(REBREW_GOLDDETL)
extern unsigned int g_1475b20;
extern unsigned int g_1475b24;
extern int* g_1475b28;
extern int g_1474b20;
#else
extern unsigned int g_14d0c20;
extern unsigned int g_14d0c24;
extern int* g_14d0c28;
extern int g_14cfc20;
#endif
/* ADDRESS: GOLDTL 0x004090d0 */
/* ADDRESS: GOLDDETL 0x004081c0 */
/* ADDRESS: GOLD 0x00408490 */
/* ADDRESS: GOLDDE 0x00408490 */
unsigned int ch_BuildWalkPathBuffer(int walk_action)
{
#if defined(REBREW_GOLD)
#define WALK_PATH_COUNT g_14696e0
#define WALK_PATH_CAPACITY g_14696e4
#define WALK_PATH_CELLS_PTR g_14696e8
#define WALK_PATH_CELLS g_14686e0
#define WALK_PATH_ALLOC_TAG ((int) "ch_t:waypoints")
#define d3sm_3D2SuperMap d3_SampleHeightmap
#elif defined(REBREW_GOLDDETL)
#define WALK_PATH_COUNT g_1475b20
#define WALK_PATH_CAPACITY g_1475b24
#define WALK_PATH_CELLS_PTR g_1475b28
#define WALK_PATH_CELLS g_1474b20
#define WALK_PATH_ALLOC_TAG ADDR_675AD8
#else
#define WALK_PATH_COUNT g_14d0c20
#define WALK_PATH_CAPACITY g_14d0c24
#define WALK_PATH_CELLS_PTR g_14d0c28
#define WALK_PATH_CELLS g_14cfc20
#define WALK_PATH_ALLOC_TAG ADDR_675AD8
#endif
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
	WALK_PATH_CELLS_PTR = &WALK_PATH_CELLS;
	WALK_PATH_CAPACITY = 0x200;
	if (FindPath(
			(struct path_421350*) &WALK_PATH_COUNT,
			tex,
			startX,
			startY,
			destX,
			destY,
			*(unsigned char*) (obj + 0x240)
		) == 0xffff) {
		return 0;
	}
	if (*(int*) (walk_action + 0xf4)) {
		m_FreeTracked(*(int*) (walk_action + 0xf4));
		*(int*) (walk_action + 0xf4) = 0;
	}
	if ((*(int*) (walk_action + 0xf4) = m_alloc(WALK_PATH_COUNT + WALK_PATH_COUNT, (char*) WALK_PATH_ALLOC_TAG)) == 0) {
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
		ch_DownsamplePath(obj, (PairRun*) &WALK_PATH_COUNT, (PathPt*) *(int*) (walk_action + 0xf4), tex);
	*(int*) (walk_action + 0xf8) = 0;
	*(int*) (walk_action + 0xfc) = -1;
	*(int*) (walk_action + 0x134) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x4c);
	*(int*) (walk_action + 0x138) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x50);
	*(int*) (walk_action + 0x13c) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x54);
	return 1;
#undef WALK_PATH_COUNT
#undef WALK_PATH_CAPACITY
#undef WALK_PATH_CELLS_PTR
#undef WALK_PATH_CELLS
#undef WALK_PATH_ALLOC_TAG
#if defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#endif
}
