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
#define ADDR_675AD8 0x620a50
#else
#define ADDR_675AD8 0x675ad8
#endif
/* ADDRESS: GOLDTL 0x004090d0 */
/* ADDRESS: GOLDDETL 0x004081c0 */
/* ADDRESS: GOLD 0x00408490 */
unsigned int ch_BuildWalkPathBuffer(int walk_action)
{
#if defined(REBREW_GOLD)
#define WALK_PATH_COUNT 0x14696e0
#define WALK_PATH_CAPACITY 0x14696e4
#define WALK_PATH_CELLS_PTR 0x14696e8
#define WALK_PATH_CELLS 0x14686e0
#define WALK_PATH_ALLOC_TAG 0x5f1a60
#define d3sm_3D2SuperMap d3_SampleHeightmap
#elif defined(REBREW_GOLDDETL)
#define WALK_PATH_COUNT 0x1475b20
#define WALK_PATH_CAPACITY 0x1475b24
#define WALK_PATH_CELLS_PTR 0x1475b28
#define WALK_PATH_CELLS 0x1474b20
#define WALK_PATH_ALLOC_TAG ADDR_675AD8
#else
#define WALK_PATH_COUNT 0x14d0c20
#define WALK_PATH_CAPACITY 0x14d0c24
#define WALK_PATH_CELLS_PTR 0x14d0c28
#define WALK_PATH_CELLS 0x14cfc20
#define WALK_PATH_ALLOC_TAG ADDR_675AD8
#endif
	char height_buffer[4];
	register int walking_character;
	int start_column;
	int origin_row;
	int end_x;
	unsigned int end_y;
	int nearest_column_or_walkable_row;
	int nearest_row_or_goal_column;
	register char* supermap;
	int path_buffer_or_destination;
	register int terrain_kind;
	short path_endpoint;

	walking_character = *(int*) (walk_action + 0x14);
	supermap = d3sm_GetObjectSuperMap(walking_character);
	if (!d3sm_3D2SuperMap(
			(float*) supermap,
			(float*) (*(int*) (*(int*) (walk_action + 0x14) + 0x34) + 0x4c),
			&start_column,
			&origin_row,
			(float*) height_buffer
		)) {
		return 0;
	}
	if (!d3sm_3D2SuperMap(
			(float*) supermap,
			(float*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x4c),
			&end_x,
			(int*) &end_y,
			(float*) height_buffer
		)) {
		return 0;
	}
	start_column = 1 > start_column ? 1
									: (start_column > *(int*) (supermap + 0x20) + -2 ? *(int*) (supermap + 0x20) + -2
																					 : start_column);
	origin_row = 1 > origin_row
					 ? 1
					 : (origin_row > *(int*) (supermap + 0x20) + -2 ? *(int*) (supermap + 0x20) + -2 : origin_row);
	d3sm_FindNearestValidCell(
		(int) supermap,
		start_column,
		origin_row,
		&nearest_column_or_walkable_row,
		&nearest_row_or_goal_column
	);
	start_column = nearest_row_or_goal_column;
	origin_row = nearest_column_or_walkable_row;
	ch_FindWalkableCell(
		supermap,
		(float*) (*(int*) (walking_character + 0x34) + 0x4c),
		(float*) (walk_action + 0x144),
		end_x,
		end_y,
		&nearest_row_or_goal_column,
		&nearest_column_or_walkable_row,
		4,
		0
	);
	end_x = nearest_row_or_goal_column;
	terrain_kind = *(unsigned char*) (walking_character + 0x240);
	end_y = nearest_column_or_walkable_row;
	*(int*) WALK_PATH_CELLS_PTR = WALK_PATH_CELLS;
	*(int*) WALK_PATH_CAPACITY = 0x200;
	path_endpoint =
		FindPath((struct path_421350*) WALK_PATH_COUNT, supermap, origin_row, start_column, end_y, end_x, terrain_kind);
	if (path_endpoint == -1) {
		return 0;
	}
	if (*(int*) (walk_action + 0xf4)) {
		m_FreeTracked(*(int*) (walk_action + 0xf4));
		*(int*) (walk_action + 0xf4) = 0;
	}
	path_buffer_or_destination = m_alloc(*(int*) WALK_PATH_COUNT * 2, (char*) WALK_PATH_ALLOC_TAG);
	*(int*) (walk_action + 0xf4) = path_buffer_or_destination;
	if (path_buffer_or_destination == 0) {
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
	*(int*) (walk_action + 0xf0) = ch_DownsamplePath(
		(char*) walking_character,
		(void*) WALK_PATH_COUNT,
		(char*) *(int*) (walk_action + 0xf4),
		supermap
	);
	path_buffer_or_destination = *(int*) (walk_action + 0x110);
	*(int*) (walk_action + 0xf8) = 0;
	*(int*) (walk_action + 0xfc) = 0xffffffff;
	*(int*) (walk_action + 0x134) = *(int*) (*(int*) (path_buffer_or_destination + 0x34) + 0x4c);
	*(int*) (walk_action + 0x138) = *(int*) (*(int*) (path_buffer_or_destination + 0x34) + 0x50);
	*(int*) (walk_action + 0x13c) = *(int*) (*(int*) (path_buffer_or_destination + 0x34) + 0x54);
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
