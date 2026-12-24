#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#if defined(REBREW_GOLD)
#define SCENE_STRIDE 0x3e0
#else
#define SCENE_STRIDE 0x3dc
#endif

#define BLOCKED_CELL 0xd
#define TAIL_POINTS 1024

typedef struct {
	unsigned char x;
	unsigned char y;
} PATH_POINT;

/* Square grid; ch_PathGridMap uses the same head with a cell size of its own. */
typedef struct {
	char pad0[0x10];
	float cell_size;
	char pad14[0xc];
	int size;
	struct {
		int type;
		int pad4[6];
	}* cells;
} GRID;

typedef struct {
	char pad0[0x4c];
	float position[3];
} SCENE_OBJECT;

typedef struct WALKER WALKER;

/* Walk task of a character. */
typedef struct {
	char pad0[9];
	char kind;
	char pada[0xa];
	WALKER* owner;
	char pad18[0xd8];
	int count;
	PATH_POINT* points;
	int position;
	int segment;
	char pad100[0x24];
	float segment_end[3];
	char pad130[0x14];
	float target[3];
	char pad150[4];
	int state;
	char pad158[8];
	int search_flags;
} WALK;

typedef struct {
	WALKER* walker;
	int flags;
} BLOCKER;

struct WALKER {
	char pad0[0x34];
	SCENE_OBJECT* object;
	char pad38[0x50];
	char* universe;
	char pad8c[2];
	char wait_steps;
	char pad8f;
	BLOCKER blockers[16];
	char pad110[0x14];
	SCENE_OBJECT** linked;
	WALK* walk;
	char pad12c[0x78];
	float distance;
	char pad1a8[0x98];
	unsigned char path_flags;
};

typedef struct {
	int x;
	int y;
	int flags;
} OCCUPIED_CELL;

struct path_421350 {
	int n;
	int max;
	unsigned char* cells;
};

extern struct path_421350 ch_WalkPathState;
extern char ch_WalkPathCells[];
extern float ch_WalkPathWorldOffset[3];
extern char d3_Universes[];
extern void* ch_PathGridMap;
extern char* d3_ActiveScene;
extern char* d3_CurrentFloor;

int d3_GetContextIndex(char*);
int d3sm_GetObjectSuperMap();
char d3sm_3D2SuperMap();
char d3_GridPointToWorld();
int ch_CopyMapBounds();
int ch_RestoreGridRegion();
int ch_MarkGridDiamond();
int ch_DownsamplePath();
int ch_CollectCharacterOccupiedCells();
unsigned short FindPath();

#define IS_WALKING(walk) ((walk) && (walk)->kind == '-' && (walk)->state == -1)

/* Sets the walk distance factor from the way between two objects. */
#define SET_DISTANCE(who, from, to)                                                                                    \
	{                                                                                                                  \
		float dx = (from)->position[0] - (to)->position[0];                                                            \
		float dy = (from)->position[1] - (to)->position[1];                                                            \
		float dz = (from)->position[2] - (to)->position[2];                                                            \
		float distance = sqrt(dx * dx + dy * dy + dz * dz);                                                            \
		distance *= 0.01f;                                                                                             \
		distance *= 0.5f;                                                                                              \
		(who)->distance = distance;                                                                                    \
		if (1.0f < distance) {                                                                                         \
			distance = 1.0f;                                                                                           \
		}                                                                                                              \
		(who)->distance = distance;                                                                                    \
	}

/* Checks a walking character against the characters in its way and plans a new
 * path around them when it is blocked. Returns the number of new points, 0
 * without a new path, -1 on failure and -2 when the target is the start. */
/* ADDRESS: GOLDTL 0x00408540 */
/* ADDRESS: GOLDDETL 0x004076e0 */
/* ADDRESS: GOLDDE 0x004079b0 */
int ch_ReplanBlockedPath(int character, int blocker_count, int* blockers)
{
	WALKER* self = (WALKER*) character;
	int blocked = 0;
	WALK* walk;
	WALK* other_walk;
	WALKER* other;
	GRID* map;
	void* grid;
	PATH_POINT* point;
	int scene;
	int radius;
	int position;
	int x, y;
	float height;
	int i, j, k;
	int end;
	int reach;
	int last;
	int tail_count;
	int count;
	OCCUPIED_CELL cells[32];
	PATH_POINT tail[TAIL_POINTS];

	walk = self->walk;
	scene = d3_GetContextIndex(self->universe);
	if (walk->kind != '-') {
		return -1;
	}
	map = (GRID*) d3sm_GetObjectSuperMap(self);
	ch_CopyMapBounds(ch_PathGridMap, map);
	radius = 50.0f / map->cell_size + 0.5;
	radius = min(10, radius);
	position = walk->position;
	/* NOLINTNEXTLINE(bugprone-branch-clone): both arms are in the native code. */
	if (*(int*) (d3_ActiveScene + scene * SCENE_STRIDE + 0xac)) {
		((GRID*) ch_PathGridMap)->cell_size = 60.0f;
	}
	else {
		((GRID*) ch_PathGridMap)->cell_size = 60.0f;
	}
	{
		int next_x, next_y;
		int linked_x, linked_y;
		int self_x, self_y;

		point = &walk->points[position];
		ch_ConvertGridPointToCharacterGrid(
			(int) map,
			point->x,
			point->y,
			(int) ch_PathGridMap,
			(int) &next_x,
			(int) &next_y
		);
		grid = ch_PathGridMap;
		if (self->linked) {
			ch_WorldToGridCoordinates(grid, (*self->linked)->position, &linked_x, &linked_y);
		}
		ch_WorldToGridCoordinates(grid, self->object->position, &self_x, &self_y);

		for (i = 0; i < blocker_count; i++) {
			if (blocked & 1) {
				break;
			}
			other = ((WALKER*) blockers[i]);
			other_walk = other->walk;
			for (j = 0; j < 16; j++) {
				if (self->blockers[j].walker == other && (self->blockers[j].flags & 1)) {
					break;
				}
			}
			ch_CollectCharacterOccupiedCells(map, other, cells);
			for (j = 0; j < 32; j++) {
				if (cells[j].flags == 0) {
					break;
				}
				if (cells[j].flags & 2) {
					if (cells[j].x == next_x && cells[j].y == next_y) {
						blocked = 1;
						break;
					}
				}
				else if (cells[j].flags & 1) {
					if (cells[j].x == self_x && cells[j].y == self_y) {
						blocked = 5;
						break;
					}
					if (cells[j].x == next_x && cells[j].y == next_y) {
						if (IS_WALKING(other_walk)) {
							for (k = 0; k < 16; k++) {
								if (self->blockers[k].walker == 0) {
									break;
								}
								if (((WALKER*) blockers[i])->blockers[k].walker == self &&
									(((WALKER*) blockers[i])->blockers[k].flags & 2)) {
									blocked = 1;
									goto next_blocker;
								}
							}
							SET_DISTANCE(self, self->object, ((WALKER*) blockers[i])->object);
							blocked = 2;
						}
						else {
							blocked = 5;
						}
						break;
					}
					if (!IS_WALKING(other_walk)) {
						if (cells[j].x == linked_x && cells[j].y == linked_y) {
							blocked = 1;
							break;
						}
					}
				}
				else if (cells[j].flags & 8) {
					if (cells[j].x == next_x && cells[j].y == next_y) {
						if (IS_WALKING(other_walk)) {
							for (k = 0; k < 16; k++) {
								if (self->blockers[k].walker == 0) {
									break;
								}
								if (((WALKER*) blockers[i])->blockers[k].walker == self &&
									(((WALKER*) blockers[i])->blockers[k].flags & 2)) {
									blocked = 1;
									goto next_cell;
								}
							}
							SET_DISTANCE(self, self->object, *((WALKER*) blockers[i])->linked);
							blocked = 2;
						}
						else {
							blocked = 5;
							break;
						}
					}
					else if (cells[j].x == linked_x && cells[j].y == linked_y) {
						blocked = 1;
						break;
					}
				}
			next_cell:;
			}
		next_blocker:;
		}
	}
	if (blocked) {
		memset(self->blockers, 0, sizeof(self->blockers));
		for (i = 0; i < blocker_count; i++) {
			self->blockers[i].walker = ((WALKER*) blockers[i]);
			self->blockers[i].flags = blocked;
		}
		if (blocked & 1) {
			int goal_x, goal_y;
			int free_x, free_y;
			if (self->distance < 0.5) {
				self->distance = 0.5f;
			}

			/* Block the next steps of the walking characters. */
			for (i = 0; i < blocker_count; i++) {
				other_walk = ((WALKER*) blockers[i])->walk;
				if (other_walk && other_walk->kind == '-' && other_walk->points && other_walk->state == -1) {
					reach = min(3, radius);
					if (((WALKER*) blockers[i])->linked) {
						j = max(1, other_walk->position - 2);
					}
					else {
						j = max(1, other_walk->position);
					}
					for (end = j + 2; j < end && j < other_walk->count; j++) {
						x = other_walk->points[j].x;
						y = other_walk->points[j].y;
						if (j == other_walk->count - 1) {
							ch_MarkGridDiamond(x, y, scene, BLOCKED_CELL, reach);
						}
						else {
							ch_MarkGridDiamond(x, y, scene, 1, reach);
						}
					}
				}
			}
			/* Clear the place of the walking characters, block that of the others. */
			for (i = 0; i < blocker_count; i++) {
				other_walk = ((WALKER*) blockers[i])->walk;
				if (other_walk && other_walk->kind == '-' && other_walk->points && other_walk->state == -1) {
					if (d3sm_3D2SuperMap(map, ((WALKER*) blockers[i])->object->position, &x, &y, &height)) {
						ch_MarkGridDiamond(x, y, scene, 0, radius);
					}
					if (((WALKER*) blockers[i])->linked &&
						d3sm_3D2SuperMap(map, (*((WALKER*) blockers[i])->linked)->position, &x, &y, &height)) {
						ch_MarkGridDiamond(x, y, scene, 0, radius * 2);
					}
				}
				else {
					if (d3sm_3D2SuperMap(map, ((WALKER*) blockers[i])->object->position, &x, &y, &height)) {
						reach = min(9, radius);
						if (other_walk && other_walk->state != -1) {
							ch_MarkGridDiamond(x, y, scene, 0, reach);
						}
						else {
							ch_MarkGridDiamond(x, y, scene, BLOCKED_CELL, reach);
						}
					}
					if (((WALKER*) blockers[i])->linked &&
						d3sm_3D2SuperMap(map, (*((WALKER*) blockers[i])->linked)->position, &x, &y, &height)) {
						ch_MarkGridDiamond(x, y, scene, BLOCKED_CELL, radius * 2);
					}
				}
			}

			walk = self->walk;
			if (d3sm_3D2SuperMap(map, walk->owner->object->position, &goal_x, &goal_y, &height)) {
				last = min(walk->position + 16, walk->count - 1);
				tail_count = 0;
				for (j = last + 1; j < walk->count; j++) {
					tail[j - last - 1].x = walk->points[j].x;
					tail[j - last - 1].y = walk->points[j].y;
					tail_count++;
				}
				x = walk->points[last].x;
				y = walk->points[last].y;
				if (self->universe == d3_Universes || d3_CurrentFloor) {
					blocked = 5;
				}
				else {
					blocked = 2;
				}
				if (!ch_FindWalkableCell(
						(char*) map,
						self->object->position,
						walk->target,
						x,
						y,
						&free_x,
						&free_y,
						radius * blocked,
						walk->search_flags | 1
					)) {
					ch_RestoreGridRegion(map);
					return -1;
				}
				x = free_x;
				y = free_y;
				ch_WalkPathState.cells = (unsigned char*) ch_WalkPathCells;
				ch_WalkPathState.max = 0x200;
				if (map->cells[map->size * goal_y + goal_x].type == BLOCKED_CELL) {
					if (self->universe == d3_Universes || d3_CurrentFloor) {
						blocked = 5;
					}
					else {
						blocked = 2;
					}
					if (ch_FindWalkableCell(
							(char*) map,
							self->object->position,
							walk->target,
							goal_x,
							goal_y,
							&free_x,
							&free_y,
							radius * blocked,
							walk->search_flags | 1
						)) {
						goal_x = free_x;
						goal_y = free_y;
					}
				}
				if (FindPath(&ch_WalkPathState, map, goal_x, goal_y, x, y, self->path_flags) == 0xffff) {
					ch_RestoreGridRegion(map);
					return -1;
				}
				k = ch_WalkPathState.n;
				if (walk->points) {
					m_FreeTracked(walk->points);
					walk->points = 0;
				}
				walk->points = m_alloc((k + tail_count) * sizeof(PATH_POINT), "ch:GetNewPath");
				count = ch_DownsamplePath(self, &ch_WalkPathState, walk->points, map);
				for (j = 0; j < tail_count; j++) {
					walk->points[count + j].x = tail[j].x;
					walk->points[count + j].y = tail[j].y;
				}
				walk->count = count + tail_count;
				walk->position = 0;
				walk->segment = -1;
				x = walk->points[walk->count - 1].x;
				y = walk->points[walk->count - 1].y;
				d3_GridPointToWorld(map, x, y, walk->segment_end);
				walk->segment_end[0] = ch_WalkPathWorldOffset[0] + walk->segment_end[0];
				walk->segment_end[1] = ch_WalkPathWorldOffset[1] + walk->segment_end[1];
				walk->segment_end[2] = ch_WalkPathWorldOffset[2] + walk->segment_end[2];
				if (walk->count >= 2 && walk->points[walk->count - 1].x == walk->points[walk->count - 2].x &&
					walk->points[walk->count - 1].y == walk->points[walk->count - 2].y) {
					walk->count--;
				}
				ch_RestoreGridRegion(map);
				self->wait_steps = 4;
				if (goal_x == x && goal_y == y) {
					return -2;
				}
				return count;
			}
		}
	}
	return 0;
}
