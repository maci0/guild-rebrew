/* clang-format off */
#include <stdlib.h>
#include "Units/units_storage.h"
#include "Develop/DieGildeAddOn/game/ch_walk_path.h"
/* clang-format on */

/* SIZE 0x1c */
struct PATH_CELL_REF {
	char pad0[0x1a];
	unsigned short prev;
};

/* Bidirectional path search: seeds the start and goal nodes, then alternates
   expansion steps (0x421ba0) until one side reaches the other's node. */
/* SIZE 0x1c */
typedef struct PathNode {
	int terrain_type;
	short search_generation;
	short pad06;
	float total_cost;
	float travel_cost;
	float heuristic_cost;
	unsigned char flags;
	unsigned char pad15;
	unsigned short frontier_next;
	unsigned short frontier_prev;
	unsigned short path_parent;
} PathNode;

typedef struct PathGrid {
	char pad00[0x20];
	int width;
	PathNode* nodes;
} PathGrid;

typedef struct PathNode_ExpandPathNode {
	int type;
	short mark;
	short pad06;
	float f;
	float g;
	float h;
	unsigned char flags;
	unsigned char pad15;
	unsigned short f16;
	unsigned short f18;
	unsigned short parent;
} PathNode_ExpandPathNode;

typedef struct PathGrid_ExpandPathNode {
	char pad00[0x24];
	PathNode_ExpandPathNode* nodes;
} PathGrid_ExpandPathNode;

typedef struct {
	char pad16[0x16];
	unsigned short prev;
	unsigned short pad18;
	unsigned short next;
} PATH_LINK_NODE;

typedef struct {
	char pad24[0x24];
	PATH_LINK_NODE* table;
} PATH_LINK_GRID;

extern int ch_PathUseForwardSearch;

extern unsigned short ch_PathGoalNode;
extern unsigned short ch_PathMeetNode;
extern float ch_PathHeuristicScale;
unsigned short ExpandPathNode(PathGrid* grid, unsigned short node);
unsigned short RunBidirectionalPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int terrain_kind);
unsigned short RunForwardPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int terrain_kind);
void ReversePathLinks(PATH_LINK_GRID* grid, unsigned int startIndex);

int ch_PathGridMask = 63;
int ch_PathGridShift = 6;
short ch_PathNeighborColOffsets[8] = {-1, 0, 1, 0, -1, 1, 1, -1};
short ch_PathNeighborRowOffsets[8] = {0, -64, 0, 64, -64, -64, 64, 64};
float ch_PathNeighborStepCosts[8] = {1.0f, 1.0f, 1.0f, 1.0f, 1.41421f, 1.41421f, 1.41421f, 1.41421f};
float ch_PathTerrainCostMatrix[6][15] = {
	{999.0f, 20.0f, 30.0f, 30.0f, 30.0f, 30.0f, 1.0f, 30.0f, 40.0f, 30.0f, -1.0f, 10.0f, 0.5f, -1.0f, 99.0f},
	{99.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.25f, 0.75f, -1.0f, 99.0f},
	{99.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 1.0f, 50.0f, 60.0f, 50.0f, -1.0f, 10.0f, 0.5f, -1.0f, 99.0f},
	{99.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 1.0f, 50.0f, 50.0f, 50.0f, -1.0f, 1.0f, 1.0f, -1.0f, 99.0f},
	{99.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 99.0f, 1.0f, 1.0f, -1.0f, 1.0f},
	{999.0f, 99.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 99.0f, 10.0f, 0.5f, -1.0f, 99.0f}
};
float ch_PathTerrainWeightA[6] = {0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.0f};
float ch_PathTerrainWeightB[6] = {0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.0f};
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
unsigned short FindPath(struct path_421350* path, char* map, int x0, int y0, int x1, int y1, int flags)
{
	unsigned short r;
	unsigned short c;

	if (map == 0 || x1 > *(int*) (map + 0x20) || y1 > *(int*) (map + 0x20) || x1 < 0 || y1 < 0) {
		return 0xffff;
	}
	path->n = 0;
	if (ch_PathUseForwardSearch != 0) {
		r = RunForwardPathSearch(map, x0, y0, x1, y1, flags);
		if (r != 0xffff) {
			for (c = r; path->n < path->max && c != 0xffff; c = (*(struct PATH_CELL_REF**) (map + 0x24))[c].prev) {
				path->cells[path->n * 2] = *(unsigned char*) &ch_PathGridMask & (unsigned char) c;
				path->cells[path->n * 2 + 1] = (c >> *(unsigned short*) &ch_PathGridShift);
				path->n++;
			}
		}
	}
	else {
		r = RunBidirectionalPathSearch(map, x0, y0, x1, y1, flags);
		if (r != 0xffff) {
			for (c = r; path->n < path->max && c != 0xffff; c = (*(struct PATH_CELL_REF**) (map + 0x24))[c].prev) {
				path->cells[path->n * 2] = *(unsigned char*) &ch_PathGridMask & (unsigned char) c;
				path->cells[path->n * 2 + 1] = (c >> *(unsigned short*) &ch_PathGridShift);
				path->n++;
			}
		}
	}
	return r;
}

/* ADDRESS: GOLDTL 0x004214c0 */
/* ADDRESS: GOLDDETL 0x0041e390 */
/* ADDRESS: GOLD 0x004250a0 */
/* ADDRESS: GOLDDE 0x004250a0 */
unsigned short RunBidirectionalPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int terrain_kind)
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
	ch_PathNeighborRowOffsets[0] = 0;
	ch_PathNeighborRowOffsets[1] = -(short) grid->width;
	ch_PathNeighborRowOffsets[2] = 0;
	ch_PathNeighborRowOffsets[3] = grid->width;
	ch_PathNeighborRowOffsets[4] = -(short) grid->width;
	ch_PathNeighborRowOffsets[5] = -(short) grid->width;
	ch_PathNeighborRowOffsets[6] = grid->width;
	ch_PathNeighborRowOffsets[7] = grid->width;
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
	path_WalkState.ch_PathCostTable = &ch_PathTerrainCostMatrix[terrain_kind][0];
	path_WalkState.ch_PathCurrentWeightA = ch_PathTerrainWeightA[terrain_kind];
	path_ReverseWeight = ch_PathTerrainWeightB[terrain_kind];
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
	node = ExpandPathNode(grid, node);
	if (node == 0xffff) {
		return 0xffff;
	}
	while (1) {
		if (node == ch_PathGoalCell) {
			((void (*)(PathGrid*, unsigned short)) ReversePathLinks)(grid, node);
			return path_OriginNode;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			((void (*)(PathGrid*, unsigned short)) ReversePathLinks)(grid, node);
			grid->nodes[node].path_parent = ch_PathMeetNode;
			return path_OriginNode;
		}
		ch_PathGoalNode = path_OriginNode;
		path_WalkState.ch_PathForwardFlag = 8;
		path_WalkState.ch_PathReverseFlag = 4;
		goal_node = ExpandPathNode(grid, goal_node);
		if (goal_node == 0xffff) {
			return 0xffff;
		}
		if (goal_node == path_OriginNode) {
			return path_OriginNode;
		}
		if ((grid->nodes[goal_node].flags & 0xc) == 0xc) {
			((void (*)(PathGrid*, unsigned short)) ReversePathLinks)(grid, ch_PathMeetNode);
			grid->nodes[ch_PathMeetNode].path_parent = goal_node;
			return path_OriginNode;
		}
		++path_WalkState.ch_PathSearchSteps;
		ch_PathGoalNode = ch_PathGoalCell;
		path_WalkState.ch_PathForwardFlag = 4;
		path_WalkState.ch_PathReverseFlag = 8;
		node = ExpandPathNode(grid, node);
		if (node == 0xffff) {
			return 0xffff;
		}
	}
}

/* ADDRESS: GOLDTL 0x00421890 */
/* ADDRESS: GOLDDETL 0x0041e760 */
/* ADDRESS: GOLD 0x00425470 */
/* ADDRESS: GOLDDE 0x00425470 */
unsigned short RunForwardPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int terrain_kind)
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
	ch_PathNeighborRowOffsets[0] = 0;
	ch_PathNeighborRowOffsets[1] = -(short) grid->width;
	ch_PathNeighborRowOffsets[2] = 0;
	ch_PathNeighborRowOffsets[3] = grid->width;
	ch_PathNeighborRowOffsets[4] = -(short) grid->width;
	ch_PathNeighborRowOffsets[5] = -(short) grid->width;
	ch_PathNeighborRowOffsets[6] = grid->width;
	ch_PathNeighborRowOffsets[7] = grid->width;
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
	path_WalkState.ch_PathCurrentWeightA = ch_PathTerrainWeightA[terrain_kind];
	costs = ch_PathTerrainCostMatrix[terrain_kind];
	path_ReverseWeight = ch_PathTerrainWeightB[terrain_kind];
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
	node = ExpandPathNode(grid, node);
	while (node != 0xffff) {
		if (node == ch_PathGoalCell) {
			((void (*)(PathGrid*, unsigned short)) ReversePathLinks)(grid, node);
			return path_OriginNode;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			((void (*)(PathGrid*, unsigned short)) ReversePathLinks)(grid, node);
			grid->nodes[node].path_parent = ch_PathMeetNode;
			return path_OriginNode;
		}
		path_WalkState.ch_PathSearchSteps++;
		ch_PathGoalNode = ch_PathGoalCell;
		path_WalkState.ch_PathForwardFlag = 4;
		path_WalkState.ch_PathReverseFlag = 8;
		node = ExpandPathNode(grid, node);
	}
	return 0xffff;
}

/* ADDRESS: GOLDTL 0x00421ba0 */
/* ADDRESS: GOLDDETL 0x0041ea70 */
/* ADDRESS: GOLDDE 0x00425780 */
unsigned short ExpandPathNode(PathGrid_ExpandPathNode* grid, unsigned short node)
{
	PathNode_ExpandPathNode* p;
	PathNode_ExpandPathNode* q;
	PathNode_ExpandPathNode* r;
	unsigned short idx;
	unsigned short start;
	unsigned short cursor;
	float score;
	float x;
	float ng;
	float* cost;
	int i;
	int shift;

	start = node;
	p = &grid->nodes[node];
	node = p->f16;
	p->flags = (p->flags & 0xfe) | 2;
	if (node != 0xffff) {
		grid->nodes[node].f18 = p->f18;
	}
	for (i = 0; i < 8; i++) {
		idx = start + ch_PathNeighborColOffsets[i & 7] + ch_PathNeighborRowOffsets[i & 7];
		q = &grid->nodes[idx];
		if (q->mark == path_WalkState.ch_PathSearchMark && (q->flags & path_WalkState.ch_PathReverseFlag) != 0) {
			q->flags |= path_WalkState.ch_PathForwardFlag;
			p->flags |= path_WalkState.ch_PathReverseFlag;
			ch_PathMeetNode = idx;
			return start;
		}
		cost = &path_WalkState.ch_PathCostTable[q->type];
		ng = ch_PathNeighborStepCosts[i] * *cost + p->g;
		if (*cost >= 0.0) {
			if (q->mark == path_WalkState.ch_PathSearchMark && !(ng < q->g)) {
				continue;
			}
			if (q->mark == path_WalkState.ch_PathSearchMark && (q->flags & 1) != 0) {
				x = q->h;
				if (q->f18 != 0xffff) {
					grid->nodes[q->f18].f16 = q->f16;
				}
				else {
					node = q->f16;
				}
				if (q->f16 != 0xffff) {
					grid->nodes[q->f16].f18 = q->f18;
				}
			}
			else {
				shift = ch_PathGridShift & 0xffff;
				x = (float) (abs((ch_PathGoalNode >> shift) - (idx >> shift)) +
							 abs((ch_PathGoalNode & ch_PathGridMask) - (idx & ch_PathGridMask))) *
					ch_PathHeuristicScale;
			}
			score = x + ng;
			q->f = score;
			q->g = ng;
			q->h = x;
			q->parent = start;
			if (q->mark != path_WalkState.ch_PathSearchMark || (q->flags & 2) == 0) {
				q->mark = path_WalkState.ch_PathSearchMark;
				q->flags = (q->flags & 0xfd);
				q->flags = ((q->flags & ~path_WalkState.ch_PathReverseFlag) | 1);
				q->flags = (q->flags | path_WalkState.ch_PathForwardFlag);
				if (node == 0xffff) {
					q->f18 = 0xffff;
					q->f16 = 0xffff;
					node = idx;
				}
				else {
					cursor = node;
					while (grid->nodes[cursor].f16 != 0xffff) {
						r = &grid->nodes[cursor];
						if (score < r->f) {
							q->f18 = r->f18;
							q->f16 = cursor;
							if (r->f18 != 0xffff) {
								grid->nodes[r->f18].f16 = idx;
							}
							else {
								node = idx;
							}
							r->f18 = idx;
							break;
						}
						cursor = grid->nodes[cursor].f16;
					}
					if (((PathNode_ExpandPathNode*) (cursor * sizeof(PathNode_ExpandPathNode) + (int) grid->nodes))
							->f16 == 0xffff) {
						q->f18 = cursor;
						q->f16 = 0xffff;
						((PathNode_ExpandPathNode*) (cursor * sizeof(PathNode_ExpandPathNode) + (int) grid->nodes))
							->f16 = idx;
					}
				}
			}
			if (idx == ch_PathGoalNode) {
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
void ReversePathLinks(PATH_LINK_GRID* grid, unsigned int startIndex)
{
	int v;
	int tail;
	int i;

	if (grid->table[startIndex & 0xffff].next == 0xffff) {
		return;
	}
	v = startIndex & 0xffff;
	grid->table[startIndex & 0xffff].prev = 0xffff;
	if (v != 0xffff) {
		do {
			if (grid->table[v].next != 0xffff) {
				grid->table[grid->table[v].next].prev = v;
				tail = grid->table[v].next;
			}
			v = grid->table[v].next;
		} while (v != 0xffff);
	}
	for (i = tail; i != 0xffff; i = grid->table[i].prev) {
		grid->table[i].next = grid->table[i].prev;
	}
}
