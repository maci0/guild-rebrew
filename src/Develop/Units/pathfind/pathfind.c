/* clang-format off */
#include <stdlib.h>
#include "Units/units_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_walk_path.h"
/* clang-format on */

/* Search fields in a 0x1c-byte supermap entry. */
/* SIZE 0x1c */
typedef struct PF_NODE {
	int terrain_type;
	short search_generation;
	short unbekannt_06;
	float total_cost;
	float travel_cost;
	float heuristic_cost;
	unsigned char flags;
	unsigned char unbekannt_15;
	unsigned short frontier_next;
	unsigned short frontier_prev;
	unsigned short path_parent;
} PF_NODE;

typedef struct PF_GRID {
	char unbekannt_00[0x20];
	int width;
	PF_NODE* nodes;
} PF_GRID;

unsigned short pf_EvalFlds(PF_GRID* grid, unsigned short node);
unsigned short pf_DoFindPath(PF_GRID* grid, int x, int y, int goal_x, int goal_y, int terrain_kind);
unsigned short pf_DoFindPathForward(PF_GRID* grid, int x, int y, int goal_x, int goal_y, int terrain_kind);
/* Search callers pass a 16-bit index. The reversal body masks its stack slot. */
void pf_InvertPath(PF_GRID* grid, unsigned int start_index);

int ch_PathGridMask = 63;
int ch_PathGridShift = 6;
short pf_ChkMapOffX[8] = {-1, 0, 1, 0, -1, 1, 1, -1};
short pf_ChkMapOffY[8] = {0, -64, 0, 64, -64, -64, 64, 64};
float pf_DistCst[8] = {1.0f, 1.0f, 1.0f, 1.0f, 1.41421f, 1.41421f, 1.41421f, 1.41421f};
float pf_TTCstTable[6][15] = {
	{999.0f, 20.0f, 30.0f, 30.0f, 30.0f, 30.0f, 1.0f, 30.0f, 40.0f, 30.0f, -1.0f, 10.0f, 0.5f, -1.0f, 99.0f},
	{99.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.25f, 0.75f, -1.0f, 99.0f},
	{99.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 1.0f, 50.0f, 60.0f, 50.0f, -1.0f, 10.0f, 0.5f, -1.0f, 99.0f},
	{99.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 1.0f, 50.0f, 50.0f, 50.0f, -1.0f, 1.0f, 1.0f, -1.0f, 99.0f},
	{99.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 99.0f, 1.0f, 1.0f, -1.0f, 1.0f},
	{999.0f, 99.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 99.0f, 10.0f, 0.5f, -1.0f, 99.0f}
};
float pf_UpCstTable[6] = {0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.0f};
float pf_DwnCstTable[6] = {0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.0f};
int ch_PathUseForwardSearch = 0;
PATH_WALKSTATE path_WalkState;
unsigned short ch_PathGoalCell;
unsigned short path_OriginNode;
float path_ReverseWeight;
unsigned short ch_PathGoalNode;
unsigned short ch_PathMeetNode;
float ch_PathHeuristicScale;

/* Finds a path on a map and unrolls it into the caller's cell list. */
/* ADDRESS: GOLDTL 0x00421350 */
/* ADDRESS: GOLDDETL 0x0041e220 */
/* ADDRESS: GOLDDE 0x00424f30 */
unsigned short pf_FindPath(struct PF_PATH* path, char* map, int x0, int y0, int x1, int y1, int flags)
{
	PF_GRID* grid = (PF_GRID*) map;
	unsigned short first_cell;
	unsigned short cell;

	if (map == 0 || x1 > grid->width || y1 > grid->width || x1 < 0 || y1 < 0) {
		return 0xffff;
	}
	path->n = 0;
	if (ch_PathUseForwardSearch != 0) {
		first_cell = pf_DoFindPathForward(grid, x0, y0, x1, y1, flags);
		if (first_cell != 0xffff) {
			for (cell = first_cell; path->n < path->max && cell != 0xffff; cell = grid->nodes[cell].path_parent) {
				path->cells[path->n * 2] = *(unsigned char*) &ch_PathGridMask & (unsigned char) cell;
				path->cells[path->n * 2 + 1] = (cell >> *(unsigned short*) &ch_PathGridShift);
				path->n++;
			}
		}
	}
	else {
		first_cell = pf_DoFindPath(grid, x0, y0, x1, y1, flags);
		if (first_cell != 0xffff) {
			for (cell = first_cell; path->n < path->max && cell != 0xffff; cell = grid->nodes[cell].path_parent) {
				path->cells[path->n * 2] = *(unsigned char*) &ch_PathGridMask & (unsigned char) cell;
				path->cells[path->n * 2 + 1] = (cell >> *(unsigned short*) &ch_PathGridShift);
				path->n++;
			}
		}
	}
	return first_cell;
}

/* Expand alternately from the start and goal until the frontiers meet. */
/* ADDRESS: GOLDTL 0x004214c0 */
/* ADDRESS: GOLDDETL 0x0041e390 */
/* ADDRESS: GOLD 0x004250a0 */
/* ADDRESS: GOLDDE 0x004250a0 */
unsigned short pf_DoFindPath(PF_GRID* grid, int x, int y, int goal_x, int goal_y, int terrain_kind)
{
	int terrain_type_index;
	int t;
	unsigned short goal_node;
	unsigned short node;

	ch_PathGridMask = grid->width - 1;
	ch_PathGridShift = 0;
	t = grid->width >> 1;
	while (t != 0) {
		ch_PathGridShift++;
		t >>= 1;
	}
	pf_ChkMapOffY[0] = 0;
	pf_ChkMapOffY[1] = -(short) grid->width;
	pf_ChkMapOffY[2] = 0;
	pf_ChkMapOffY[3] = grid->width;
	pf_ChkMapOffY[4] = -(short) grid->width;
	pf_ChkMapOffY[5] = -(short) grid->width;
	pf_ChkMapOffY[6] = grid->width;
	pf_ChkMapOffY[7] = grid->width;
	path_OriginNode = (y << ch_PathGridShift) + x;
	node = path_OriginNode;
	ch_PathGoalCell = (goal_y << ch_PathGridShift) + goal_x;
	path_WalkState.ch_PathSearchSteps = 0;
	++path_WalkState.ch_PathSearchMark;
	grid->nodes[node].search_generation = path_WalkState.ch_PathSearchMark;
	grid->nodes[node].travel_cost = 0;
	grid->nodes[node].heuristic_cost = 0;
	grid->nodes[node].total_cost = grid->nodes[node].heuristic_cost + grid->nodes[node].travel_cost;
	grid->nodes[node].flags = 5;
	grid->nodes[node].frontier_next = 0xffff;
	grid->nodes[node].frontier_prev = 0xffff;
	grid->nodes[node].path_parent = 0xffff;
	if (path_OriginNode == ch_PathGoalCell) {
		return node;
	}
	goal_node = ch_PathGoalCell;
	grid->nodes[goal_node].search_generation = path_WalkState.ch_PathSearchMark;
	grid->nodes[goal_node].travel_cost = 0;
	grid->nodes[goal_node].heuristic_cost = 0;
	grid->nodes[goal_node].total_cost = grid->nodes[goal_node].heuristic_cost + grid->nodes[goal_node].travel_cost;
	grid->nodes[goal_node].flags = 9;
	grid->nodes[goal_node].frontier_next = 0xffff;
	grid->nodes[goal_node].frontier_prev = 0xffff;
	grid->nodes[goal_node].path_parent = 0xffff;
	path_WalkState.ch_PathCostTable = &pf_TTCstTable[terrain_kind][0];
	path_WalkState.ch_PathCurrentWeightA = pf_UpCstTable[terrain_kind];
	path_ReverseWeight = pf_DwnCstTable[terrain_kind];
	if (path_WalkState.ch_PathCostTable[grid->nodes[node].terrain_type] < 0.0 ||
		path_WalkState.ch_PathCostTable[grid->nodes[goal_node].terrain_type] < 0.0) {
		return 0xffff;
	}
	ch_PathHeuristicScale = 0;
	for (terrain_type_index = 1; terrain_type_index < 15; terrain_type_index++) {
		if (path_WalkState.ch_PathCostTable[terrain_type_index] > 0.0) {
			ch_PathHeuristicScale += path_WalkState.ch_PathCostTable[terrain_type_index];
		}
	}
	ch_PathHeuristicScale = 7.0f;
	ch_PathGoalNode = ch_PathGoalCell;
	path_WalkState.ch_PathForwardFlag = 4;
	path_WalkState.ch_PathReverseFlag = 8;
	node = pf_EvalFlds(grid, node);
	if (node == 0xffff) {
		return 0xffff;
	}
	while (1) {
		if (node == ch_PathGoalCell) {
			((void (*)(PF_GRID*, unsigned short)) pf_InvertPath)(grid, node);
			return path_OriginNode;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			((void (*)(PF_GRID*, unsigned short)) pf_InvertPath)(grid, node);
			grid->nodes[node].path_parent = ch_PathMeetNode;
			return path_OriginNode;
		}
		ch_PathGoalNode = path_OriginNode;
		path_WalkState.ch_PathForwardFlag = 8;
		path_WalkState.ch_PathReverseFlag = 4;
		goal_node = pf_EvalFlds(grid, goal_node);
		if (goal_node == 0xffff) {
			return 0xffff;
		}
		if (goal_node == path_OriginNode) {
			return path_OriginNode;
		}
		if ((grid->nodes[goal_node].flags & 0xc) == 0xc) {
			((void (*)(PF_GRID*, unsigned short)) pf_InvertPath)(grid, ch_PathMeetNode);
			grid->nodes[ch_PathMeetNode].path_parent = goal_node;
			return path_OriginNode;
		}
		++path_WalkState.ch_PathSearchSteps;
		ch_PathGoalNode = ch_PathGoalCell;
		path_WalkState.ch_PathForwardFlag = 4;
		path_WalkState.ch_PathReverseFlag = 8;
		node = pf_EvalFlds(grid, node);
		if (node == 0xffff) {
			return 0xffff;
		}
	}
}

/* ADDRESS: GOLDTL 0x00421890 */
/* ADDRESS: GOLDDETL 0x0041e760 */
/* ADDRESS: GOLD 0x00425470 */
/* ADDRESS: GOLDDE 0x00425470 */
unsigned short pf_DoFindPathForward(PF_GRID* grid, int x, int y, int goal_x, int goal_y, int terrain_kind)
{
	int grid_half_width;
	int terrain_type_index;
	unsigned short goal_node;
	unsigned short node;
	float* costs;

	ch_PathGridMask = grid->width - 1;
	ch_PathGridShift = 0;
	for (grid_half_width = grid->width >> 1; grid_half_width != 0; grid_half_width >>= 1) {
		ch_PathGridShift++;
	}
	pf_ChkMapOffY[0] = 0;
	pf_ChkMapOffY[1] = -(short) grid->width;
	pf_ChkMapOffY[2] = 0;
	pf_ChkMapOffY[3] = grid->width;
	pf_ChkMapOffY[4] = -(short) grid->width;
	pf_ChkMapOffY[5] = -(short) grid->width;
	pf_ChkMapOffY[6] = grid->width;
	pf_ChkMapOffY[7] = grid->width;
	path_WalkState.ch_PathSearchSteps = 0;
	path_OriginNode = (y << ch_PathGridShift) + x;
	ch_PathGoalCell = (goal_y << ch_PathGridShift) + goal_x;
	path_WalkState.ch_PathSearchMark++;
	node = path_OriginNode;
	grid->nodes[node].search_generation = path_WalkState.ch_PathSearchMark;
	grid->nodes[node].travel_cost = 0;
	grid->nodes[node].heuristic_cost = 0;
	grid->nodes[node].total_cost = grid->nodes[node].heuristic_cost + grid->nodes[node].travel_cost;
	grid->nodes[node].flags = 5;
	grid->nodes[node].frontier_next = 0xffff;
	grid->nodes[node].frontier_prev = 0xffff;
	grid->nodes[node].path_parent = 0xffff;
	if (path_OriginNode == ch_PathGoalCell) {
		return node;
	}
	goal_node = ch_PathGoalCell;
	grid->nodes[goal_node].search_generation = path_WalkState.ch_PathSearchMark;
	grid->nodes[goal_node].travel_cost = 0;
	grid->nodes[goal_node].heuristic_cost = 0;
	grid->nodes[goal_node].total_cost = grid->nodes[goal_node].heuristic_cost + grid->nodes[goal_node].travel_cost;
	grid->nodes[goal_node].flags = 9;
	grid->nodes[goal_node].frontier_next = 0xffff;
	grid->nodes[goal_node].frontier_prev = 0xffff;
	grid->nodes[goal_node].path_parent = 0xffff;
	path_WalkState.ch_PathCurrentWeightA = pf_UpCstTable[terrain_kind];
	costs = pf_TTCstTable[terrain_kind];
	path_ReverseWeight = pf_DwnCstTable[terrain_kind];
	path_WalkState.ch_PathCostTable = costs;
	if (costs[grid->nodes[node].terrain_type] < 0.0 || costs[grid->nodes[goal_node].terrain_type] < 0.0) {
		return 0xffff;
	}
	ch_PathHeuristicScale = 0;
	for (terrain_type_index = 1; terrain_type_index < 15; terrain_type_index++) {
		if (costs[terrain_type_index] > 0.0) {
			ch_PathHeuristicScale += costs[terrain_type_index];
		}
	}
	ch_PathHeuristicScale = 7.0f;
	ch_PathGoalNode = ch_PathGoalCell;
	path_WalkState.ch_PathForwardFlag = 4;
	path_WalkState.ch_PathReverseFlag = 8;
	node = pf_EvalFlds(grid, node);
	while (node != 0xffff) {
		if (node == ch_PathGoalCell) {
			((void (*)(PF_GRID*, unsigned short)) pf_InvertPath)(grid, node);
			return path_OriginNode;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			((void (*)(PF_GRID*, unsigned short)) pf_InvertPath)(grid, node);
			grid->nodes[node].path_parent = ch_PathMeetNode;
			return path_OriginNode;
		}
		path_WalkState.ch_PathSearchSteps++;
		ch_PathGoalNode = ch_PathGoalCell;
		path_WalkState.ch_PathForwardFlag = 4;
		path_WalkState.ch_PathReverseFlag = 8;
		node = pf_EvalFlds(grid, node);
	}
	return 0xffff;
}

/* ADDRESS: GOLDTL 0x00421ba0 */
/* ADDRESS: GOLDDETL 0x0041ea70 */
/* ADDRESS: GOLDDE 0x00425780 */
unsigned short pf_EvalFlds(PF_GRID* grid, unsigned short node)
{
	PF_NODE* current;
	PF_NODE* neighbor;
	PF_NODE* frontier;
	unsigned short neighbor_index;
	unsigned short start;
	unsigned short cursor;
	float total_cost;
	float heuristic_cost;
	float travel_cost;
	float* terrain_cost;
	int direction;
	int shift;

	start = node;
	current = &grid->nodes[node];
	node = current->frontier_next;
	current->flags = (current->flags & 0xfe) | 2;
	if (node != 0xffff) {
		grid->nodes[node].frontier_prev = current->frontier_prev;
	}
	for (direction = 0; direction < 8; direction++) {
		neighbor_index = start + pf_ChkMapOffX[direction & 7] + pf_ChkMapOffY[direction & 7];
		neighbor = &grid->nodes[neighbor_index];
		if (neighbor->search_generation == path_WalkState.ch_PathSearchMark &&
			(neighbor->flags & path_WalkState.ch_PathReverseFlag) != 0) {
			neighbor->flags |= path_WalkState.ch_PathForwardFlag;
			current->flags |= path_WalkState.ch_PathReverseFlag;
			ch_PathMeetNode = neighbor_index;
			return start;
		}
		terrain_cost = &path_WalkState.ch_PathCostTable[neighbor->terrain_type];
		travel_cost = pf_DistCst[direction] * *terrain_cost + current->travel_cost;
		if (*terrain_cost >= 0.0) {
			if (neighbor->search_generation == path_WalkState.ch_PathSearchMark &&
				!(travel_cost < neighbor->travel_cost)) {
				continue;
			}
			if (neighbor->search_generation == path_WalkState.ch_PathSearchMark && (neighbor->flags & 1) != 0) {
				heuristic_cost = neighbor->heuristic_cost;
				if (neighbor->frontier_prev != 0xffff) {
					grid->nodes[neighbor->frontier_prev].frontier_next = neighbor->frontier_next;
				}
				else {
					node = neighbor->frontier_next;
				}
				if (neighbor->frontier_next != 0xffff) {
					grid->nodes[neighbor->frontier_next].frontier_prev = neighbor->frontier_prev;
				}
			}
			else {
				shift = ch_PathGridShift & 0xffff;
				heuristic_cost =
					(float) (abs((ch_PathGoalNode >> shift) - (neighbor_index >> shift)) +
							 abs((ch_PathGoalNode & ch_PathGridMask) - (neighbor_index & ch_PathGridMask))) *
					ch_PathHeuristicScale;
			}
			total_cost = heuristic_cost + travel_cost;
			neighbor->total_cost = total_cost;
			neighbor->travel_cost = travel_cost;
			neighbor->heuristic_cost = heuristic_cost;
			neighbor->path_parent = start;
			if (neighbor->search_generation != path_WalkState.ch_PathSearchMark || (neighbor->flags & 2) == 0) {
				neighbor->search_generation = path_WalkState.ch_PathSearchMark;
				neighbor->flags = (neighbor->flags & 0xfd);
				neighbor->flags = ((neighbor->flags & ~path_WalkState.ch_PathReverseFlag) | 1);
				neighbor->flags = (neighbor->flags | path_WalkState.ch_PathForwardFlag);
				if (node == 0xffff) {
					neighbor->frontier_prev = 0xffff;
					neighbor->frontier_next = 0xffff;
					node = neighbor_index;
				}
				else {
					cursor = node;
					while (grid->nodes[cursor].frontier_next != 0xffff) {
						frontier = &grid->nodes[cursor];
						if (total_cost < frontier->total_cost) {
							neighbor->frontier_prev = frontier->frontier_prev;
							neighbor->frontier_next = cursor;
							if (frontier->frontier_prev != 0xffff) {
								grid->nodes[frontier->frontier_prev].frontier_next = neighbor_index;
							}
							else {
								node = neighbor_index;
							}
							frontier->frontier_prev = neighbor_index;
							break;
						}
						cursor = grid->nodes[cursor].frontier_next;
					}
					if (((PF_NODE*) (cursor * sizeof(PF_NODE) + (int) grid->nodes))->frontier_next == 0xffff) {
						neighbor->frontier_prev = cursor;
						neighbor->frontier_next = 0xffff;
						((PF_NODE*) (cursor * sizeof(PF_NODE) + (int) grid->nodes))->frontier_next = neighbor_index;
					}
				}
			}
			if (neighbor_index == ch_PathGoalNode) {
				return node;
			}
		}
	}
	return node;
}

/* ADDRESS: GOLDTL 0x00421f10 */
/* ADDRESS: GOLDDETL 0x0041ede0 */
/* ADDRESS: GOLDDE 0x00425af0 */
/* ADDRESS: GOLD 0x00425af0 */
void pf_InvertPath(PF_GRID* grid, unsigned int start_index)
{
	int v;
	int tail;
	int i;

	if (grid->nodes[start_index & 0xffff].path_parent == 0xffff) {
		return;
	}
	v = start_index & 0xffff;
	grid->nodes[start_index & 0xffff].frontier_next = 0xffff;
	if (v != 0xffff) {
		do {
			if (grid->nodes[v].path_parent != 0xffff) {
				grid->nodes[grid->nodes[v].path_parent].frontier_next = v;
				tail = grid->nodes[v].path_parent;
			}
			v = grid->nodes[v].path_parent;
		} while (v != 0xffff);
	}
	for (i = tail; i != 0xffff; i = grid->nodes[i].frontier_next) {
		grid->nodes[i].path_parent = grid->nodes[i].frontier_next;
	}
}
